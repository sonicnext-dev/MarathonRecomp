# Khronos Lua API (native substitute)

Legacy of Solaris ships a mod, *Khronos*, that in the original game loads a PowerPC DLL
(`Core.xex`) with `XexLoadImage` and installs a Lua API into every Lua state the game creates.
This host cannot load a second guest image, so `MarathonRecomp/patches/khronos_lua.cpp` implements
the subset of that API the mod's scripts call, in two layers.

## Host primitives

`RegisterHostFunction` publishes a host function as a guest-visible function pointer starting at
`0x82B0A000` (just past XenonRecomp's `PPCFunc` mapping table, which ends at `0x82B07A00`), stride
4, through `g_memory.InsertFunction`, so the guest Lua VM can call it via the recompiler's indirect
call table. Each slot is a `PPCFunc` trampoline that reads `ctx.r3` as a `lua_State*` and calls the
`int(lua_State*)` host function, storing its return value in `r3`.

There are 40 slots (39 `__khronos_native` primitives plus the chunk reader), registered **once**
(`EnsureInitialized`, called lazily from `Init()` and from `InstallState` because the game creates
its first Lua state before `InitPatches()` runs) and shared by every Lua state. Registering per state would exhaust the 128-entry `g_hostFunctions` array and
(Release builds compile the `assert` out) overwrite the static data after it — `g_moviePlayers` and
`g_moviePlayersMutex`, which made `pthread_mutex_lock` abort.

The primitives form the `__khronos_native` table installed in every state:

| Primitive | Behaviour |
| --- | --- |
| `read8/16/32`, `readfloat` | Read big-endian guest memory at the address (numbers and `"0x.."` strings are accepted). |
| `write8/16/32`, `writefloat` | Write guest memory. |
| `setmeta(object, metatable)` | `setmetatable`, returns `object`. |
| `parse(value)` | Number/hex-string conversion (`"0x1C8"`, `"-0x10"`, decimal). |
| `readstring(address)` | NUL-terminated guest string. |
| `alloc(size)`, `free(address)` | Guest allocation (`Guest_New` / `Guest_Delete`). |
| `log(text)` | Logs with the `KhronosLua:` prefix. |
| `playerptr(id, is_amigo)` | Guest address of the game's `Sonicteam::Player::Object` (`AppMarathonRecomp::GetGame()->GetPlayer(id)`), or 0. |
| `plugin(playerPtr, name)` | Guest address of the named `IPlugIn` (`Player::Object::FindPlugIn`), or 0. |
| `playername(playerPtr)` | `Player::Object::m_Name` (guest `stdx::string`). |
| `playerstate(playerPtr)` / `setplayerstate(playerPtr, id)` | Reads/writes `Machine2::m_StateID` (0x50) of the player's state machine. |
| `playerinput(id)` | The player's input listener state flags: `Machine2::GetContext<CommonContext>()->m_spInputListenerNormal->m_State` (`ListenerNormal::m_State`, 0x48). Bit layout matches `input_detection.lub`'s `button_to_id`: 1 = a down, 2 = a hold, 4 = a released, 32 = a double press, 256 = x down, 512 = x hold, 1024 = x released, 65536 = rt down, 131072 = rt hold, 262144 = rt released, 524288 = rt double press, 1048576 = dpad right, 2097152 = dpad left. Khronos' `GetPlayerInput` walks `[app+0x180]->m_pDocMode->+0x6C` and the player's plug-ins for an `Input::IListener`; the on-foot listener is that state context's `ListenerNormal`. 0 when there is no player or context. |
| `playerrawinput(id, field)` | The player's pad state (`Sonicteam::SoX::Input::Manager::PadState`) as a number: field 0 is `Buttons` (`PadButton`: 2 = b, 16 = y, 64/128/256/512 = dpad up/down/left/right, 1024 = start, 2048 = select, 4096/8192 = lb/rb, 16384 = lt, 32768 = rt, 65536/131072 = l3/r3), fields 1–4 are the `LeftStickX`, `LeftStickY`, `RightStickX`, `RightStickY` floats (-1..1; the scripts compare against 0.1/0.3). Khronos' `GetPlayerRawInput` reads the same fields from the doc virtuals (`mgr + 0x10` Buttons, `+0x20`/`+0x24`/`+0x2C`/`+0x30` the sticks). |
| `callfunc(address, ...)` | Calls the recompiled guest function at `address` with up to 8 integer arguments (`r3`–`r10`, a fresh `PPCContext` keeping `r1/r13/fpscr`), returns its `r3`. |
| `message(id, ...)` | Packs the arguments into a 0x200-byte guest buffer: numbers as 32-bit big-endian words, tables (`Vector`) as four floats at +0,+4,+8,+12, in order; returns the buffer address. |
| `directoryarc(path, ext)` | Lists a U8 archive directory: resolves `scripts.arc` for the path's root through `FileSystem::ResolvePath` (the mod overlay means the highest-priority mod's archive is listed), parses the U8 tree, and returns a Lua table of file basenames whose full path starts with the directory prefix and ends with the extension. |
| `strformat(fmt, ...)` | `string.format` as Lua 5.0's `str_format`: flags/width/precision passed to `snprintf`, `%c %d %i %o %u %x %X %e %E %f %g %G %s %%`; an unknown option is kept as text instead of raising. |
| `strfind(s, pattern [, init [, plain]])` | `string.find` as Lua 5.0's `str_find_aux`: plain search when `plain` is true or the pattern has no specials, otherwise the Lua 5.0 pattern matcher (`^ $ . %classes [...] * + - ?`, captures incl. position captures, `%1`-`%9` backrefs, `%b`); returns start, end and the captures, or `nil`. |
| `strsub(s, i [, j])`, `strlen(s)`, `strrep(s, n)`, `strbyte(s [, i [, j]])`, `strchar(...)` | The rest of the Lua 5.0 string surface the scripts touch; negative indices count from the end. |
| `strlower(s)`, `strupper(s)` | ASCII case conversion. |
| `bitand`, `bitor`, `bitxor`, `bitnot` | The `bit` table Khronos' DLL installed (`bit.AND`/`bit.OR` on the mission's flag words); 32-bit unsigned ops on Lua numbers, results returned unsigned. |
| `getglobalflag(mission, flagId)`, `setglobalflag(mission, flagId, value)` | Mission global flags by message: `MissionFlagAccess::Get/SetGlobalFlag` (`patches/lua_flag_patches.cpp`) validates the mission pointer, sends `MsgGetGlobalFlag` / `MsgSetGlobalFlag` through the receiver at `[mission + 4]` and returns 0 / stops silently when the receiver is missing or invalid. Khronos' scripts pass the mission pointer as a number, where the game's own Lua C functions (registered only in the mission VM's state) expect a userdata; `lua_flag_patches.cpp` overrides those four functions to accept both. |

## Installation and self-test

`InstallState` runs from the `lua_open` override (`sub_825DAAA0`). It opens the standard Lua
libraries, builds `__khronos_native` (one closure per primitive) and then runs the bootstrap chunk
through `lua_load` + `lua_pcall` (`RunChunk`). Errors are logged and swallowed here (the chunk is
protected). `__khronos_native` is published with `SetGlobal`, which resolves a relative stack index
to an absolute one *before* pushing the name — pushing the name first shifts the stack, and a `-1`
then means the name string, so the global became `"__khronos_native"` (a string) instead of the
table; the bootstrap still installed, but the first `Memory(...)` call at runtime failed with
`attempt to index a string value`.

### String library

The game's Lua runtime has **no string library at all**: the image holds the base, coroutine, table
and math `luaL_reg` tables and no format or pattern code (not even the `"invalid option ... to
'format'"` / `"malformed pattern"` error strings). Khronos' `Core.xex` shipped a complete Lua 5.0,
so its scripts call `string.format` (265 uses across the mods), `string.find` (23), `string.lower`
(15), `string.upper` (10), `string.gfind` (8) and `string.sub` (6), e.g. `string.find(k, "^Get%u")`
and `string.find(v, "^(.*)%.")`.

`khronos_lua.cpp` therefore implements the string primitives (see the table above, ported from
Lua 5.0's `lstrlib.c`) and the bootstrap adds them to the global `string` table (creating it if
absent, so a state that someday does have one keeps it) plus `string.gfind`, a Lua 5.0 iterator
over `string.find` that returns each capture (or the whole match). Without it the scripts died on
`attempt to index global 'string' (a nil value)` in a `LuaSystem` state during the loading screen,
which reached the game's panic/exit path and took the CSD manager down with it (`sub_825C8BE8`
with a null node list).

`lua_pushlstring` takes a pointer into **guest** memory (`GuestToHostFunction` passes it as a
32-bit guest address); pushing `std::string::data()` handed the VM a host pointer and the script
got a wrong string. `PushHostString` copies the bytes to `GuestString`'s guest scratch buffer (or
a temporary `Guest_New` allocation for anything over 0x3FF bytes) first. The self-test caught
this: `string.format`/`lower`/`upper`/`rep`/`char` failed while `find`/`sub`/`len`/`gfind` passed.

### Standard libraries

The game creates Lua states through `lua_open` in two places:

- the mission VM (`sub_8249FB78`), which then opens the standard libraries itself — `luaL_openlibs`
  (`sub_825D9660`: base + coroutine + `_LOADED`), `luaopen_table` (`sub_825D7D18`) and `luaopen_math`
  (`sub_825DB498`) — before loading its libs;
- `LuaSystem` (`sub_825ED208`), which only calls `lua_open`, `lua_atpanic` and `lua_settop` and opens
  **no** library at all. Khronos' scripts run in those states (`state_enums.lub` failed with
  `attempt to call global 'setmetatable' (a nil value)`; earlier the bootstrap itself failed with
  `attempt to call global 'type'`).

Khronos' `Core.xex` shipped a complete Lua runtime, so `OpenStandardLibraries` now calls the game's
own `sub_825D9660`, `sub_825D7D18` and `sub_825DB498` for every state from `InstallState` (before the
bootstrap) and clears the library tables those leave on the stack. `luaI_openlib` (`sub_825D6700`)
looks the library table up in the globals and reuses it, so the mission VM's own calls afterwards
simply re-register the same functions. The game has **no string library**; the bootstrap
supplies one (see "String library" below).

After a successful bootstrap `RunSelfTest` checks that the base library is present
(`setmetatable` is a function), fetches `__khronos_native.read32` from the globals table and calls
it through `lua_pcall` on a known guest word (exercising the guest closure -> indirect call -> host
trampoline chain), then calls the bootstrap's `Memory(4660)` and checks `.ptr`, and finally runs
`kStringSelfTestSource`, a chunk that returns a string listing the string-library checks that
failed (`format` variants, anchored `find` with a capture, `find` miss, `sub`/`len`/`lower`/
`upper`/`rep`/`byte`/`char` and the `gfind` iterator); an empty string means all passed. The bootstrap chunk
itself never relies on the base library (`N.parse`, explicit argument dispatch, no `unpack`/`type`),
because the original game can run it in a state that has no libraries.

## Lua object model

A bootstrap chunk (`kBootstrapSource` in `khronos_lua.cpp`) is loaded with `lua_load` + `lua_pcall`
inside the `lua_open` override (`sub_825DAAA0`) for every state the game creates. It must stay
**Lua 5.0 compatible** (the guest VM is 5.0): no `...` in expressions or argument lists, no hex
literals, no `#`, no `select`/`goto`; vararg functions use the implicit `arg` table, and `...` is
only accepted after a named parameter. It defines:

- `Memory(pointer)` — pointer wrapper (`GetPTR`, `IsValidPTR`, `Move`/`FMove`/`ADD`,
  `GetPointer`/`SetPointer`/`SetPointerValue`, `GetBYTE`/`GetDWORD`/`GetFLOAT`/`SetBYTE`/`SetDWORD`/
  `SetFLOAT`, `GetVector`/`SetVector`, `CallFunc`, `GetActorID` at 0x54, `GetIPluginByName`,
  `GetName`, `GetStateID`, `SetStateID`, `__eq`, `__tostring`). `GetPointer` returns **nil** for a
  null word, not `Memory(0)`: the Khronos scripts guard their pointer chains with
  `if not x then return end`, and with a zero object the chain carried `0` through `:Move()` /
  `:GetPointer()` and produced a garbage mission pointer while no mission was loaded
  (`khronos.pointers.GetMissionPointer()` handed 0x41308B70 to `GetGlobalFlag`, which faulted).
- `Vector(x, y, z, w)` — table `{x, y, z, w}` with `__add`/`__sub`/`__tostring`.
- `Player(id, is_amigo)` — `Memory(playerptr(id, is_amigo))`.
- `player` — the input helper table Khronos' DLL installed (not defined by any `.lub`):
  `GetPlayerInput(id)` (the listener state flags, `N.playerinput`), `GetPlayerRawInput(id)`
  (`{Buttons, LStickX, LStickY, RStickX, RStickY}` from `N.playerrawinput`; numbers, never nil, so
  `khronos.input`'s `bit.AND` works with no player present) and `print(text)` (`N.log`), which
  `flag_manager.lub` / `player_utilites.lub` call.
- `CsdObject(pointer)` — currently a `Memory` wrapper.
- `Buffer(...)` — one argument: a owned-by-others wrapper around that pointer; more arguments: a
  packed `message(...)` buffer with `Free()`, `GetSize()` (at +4), `GetErrorCode()` (0).
- `DebugLabel(text, x, y)` — text holder with `SetText`/`GetText`.
- `GetDirectoryARC(path, extension)` — calls the primitive.
- `bit` — `AND`/`OR`/`XOR`/`NOT` over the primitives (Khronos' DLL provided this table; its
  scripts use `bit.AND`/`bit.OR` on the mission flags, which go up to 2^32).
- `GetTemporaryFlag(mission_ptr, handle)` / `SetTemporaryFlag(mission_ptr, handle, value)` —
  Khronos' DLL helpers over the mission VM's flag array
  (`Sonicteam::Mission::VirtualMachine::m_TemporaryFlags`, 64 big-endian ints at +0x1C4);
  `flag_manager.lub` reserves handles 21 and 22.
- `GetGlobalFlag(mission_ptr, flagId)` / `SetGlobalFlag(mission_ptr, flagId, value)` — the global
  flag counterparts, for the states that never get the game's mission API (the mission VM
  registers its own C functions under these names later, and `lua_flag_patches.cpp` makes those
  accept a numeric mission pointer as well). Both go through `MissionFlagAccess`; a null or
  receiver-less mission is a no-op returning 0.

## DLL-provided globals the scripts rely on

The Khronos scripts are written against globals their `Core.xex` DLL installed; those are not
defined by any `.lub` in `scripts.arc`, so each one is a crash when first reached (every one so
far aborted `ActionStage.constructor` before it reached `Game.ExecScript("…/debug_suite.lua")`,
which left `InitText` nil and made `ActionStage.Setup` hit the panic path):

- `bit` (fixed — see above): without it `flag_manager.lub:75` failed on `bit.AND`.
- `GetTemporaryFlag` / `SetTemporaryFlag` (fixed — see above): without them the same line failed
  on `GetTemporaryFlag` right after `bit` was added.
- `GetGlobalFlag` / `SetGlobalFlag` (fixed — see above): `medal_data.lub:397` and `gem_quest.lub`
  call them with the mission pointer as a number. In the mission VM's state the game's own C
  functions (`sub_825156B0` / `sub_82515600`) were registered under those names and read the
  argument as a userdata, so the call faulted (`lwz r11,4(r31)` with `r31 = 0`) while using the
  shop in the Town hub; states without the mission API had neither global at all.
- `player.GetPlayerInput` / `player.GetPlayerRawInput` / `player.print` (fixed — see above):
  `input_detection.lub` (every stage's input polling, and the drop dash trigger in
  `sonic_physics_states.lub`) called them on every frame, and the log filled with `attempt to
  call method 'GetPlayerRawInput' (a nil value)`. `player.print` is a global Khronos DLL function
  the scripts call unbound (`player.print("…")`); bootstrap maps it to `N.log`.

## Still missing

- The string library is provided, but not `string.gsub`/`string.gmatch` (Lua 5.1 names) — no mod
  script uses them — and there is no string metatable, so method syntax (`("x"):upper()`) is not
  available either (also unused). `math.lerp`/`math.slerp` are *not* missing:
  `scripts/stage/khronos/math_utilities.lub` defines them on top of the math library.
- The gameplay-stage Csd API (`CsdObject:GetCProject`, `CProject:GetCScene`, `CScene:GetCNode`,
`CNode:SetText`/`GetCString`, `OpenEffect`/`OpenPackage`/`OpenModel`) and the remaining `Player`
helpers (`GetPosition`, `SetPosition`, `SWAP`, `GetActorPTR`, `SetActorPTR`) are not implemented
yet; scripts that reach for them fail with a Lua "attempt to call method" error, logged by
`lua_patches.cpp`'s `luaG_errormsg` override. The engine layouts they need are in
`MarathonRecomp/api/Sonicteam/CsdObject.h` (`m_pCsdProject` at 0x24) and
`MarathonRecomp/api/Chao/CSD/Manager/csdm{Project,Scene,Node}.h`.
