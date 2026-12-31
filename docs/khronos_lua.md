# Khronos Lua API (native substitute)

Legacy of Solaris ships a mod, *Khronos*, that in the original game loads a PowerPC DLL
(`Core.xex`) with `XexLoadImage` and installs a Lua API into every Lua state the game creates.
This host cannot load a second guest image, so `MarathonRecomp/patches/khronos_lua.cpp` implements
the subset of that API the mod's scripts call, in two layers.

## Host primitives

`RegisterHostFunction` publishes a host function as a guest-visible function pointer starting at
`0x82B0A000`, stride 4, through `g_memory.InsertFunction`, so the guest Lua VM can call it via the
recompiler's indirect call table. Each slot is a `PPCFunc` trampoline that reads `ctx.r3` as a
`lua_State*` and calls the `int(lua_State*)` host function, storing its return value in `r3`.

The slots sit inside the code range, in the body of the last recompiled function (`sub_82B08A00`;
nothing maps an entry at a slot address). `InsertFunction`/`FindFunction` index the lookup table
with no range check, and `callfunc` (and the natives that call guest virtuals) only call an
address below `PPC_CODE_BASE + PPC_CODE_SIZE` (`0x82B0ABB8` in the generated `ppc_config.h`), so
every slot must stay below that (750 slots from `0x82B0A000`; `kMaxHostFunctions` is 128). Each slot needs its own trampoline
(`HostFunctionTrampoline<I>`): a shared one could not tell which address was called, since
`GuestToHostFunction` leaves `ctr` uninitialised in its fresh `PPCContext` (`kernel/function.h`).

There are 49 slots (48 `__khronos_native` primitives plus the chunk reader), registered **once**
(`EnsureInitialized`, called lazily from `Init()` and from `InstallState` because the game creates
its first Lua state before `InitPatches()` runs) and shared by every Lua state. Registering per
state once exhausted the 128-entry `g_hostFunctions` array and overwrote the static data after it
(`g_moviePlayers` and `g_moviePlayersMutex`, which made `pthread_mutex_lock` abort);
`RegisterHostFunction` now logs `no free host function slots` and returns 0 instead.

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
| `where()` | `"short_src:line"` of the innermost script frame outside the bootstrap (`=khronos`) and C frames, via the game's `lua_getstack`/`lua_getinfo`. The guest `lua_Debug` is read by offset (`source` +0x10, `currentline` +0x14, `short_src` +0x20, 0x60 bytes) because the host struct's `be<const char*>` fields are not 4 bytes wide. |
| `csdproject(csdObject)` | `Chao::CSD::CProject*` at `[csdObject + 0x24]`. |
| `csdscene(project, name)` | `Chao::CSD::CScene*`. Like the DLL's `CProjectMeta:GetCScene`, a scene missing from `m_Scenes` is created with `0x825CEB58(holder, project, name, "", 0)` instead of returning nil (HUD projects such as trickpoint start with no scenes; `ui_utilities.lub:144` used to fail on MedalCutIn). |
| `csdnode(scene, name)` | `CNode*` or 0. Calls `0x825CB970(holder, scene, name)` like the DLL's `CSceneMeta:GetCNode`, takes `[holder + 4]` and drops the extra `RCObject` reference again so nodes do not leak one per call. |
| `csdsettext`, `csdsetpatternindex` | `CNode::SetText` / `CNode::SetPatternIndex`. |
| `csdsetmotion(scene, name)`, `csdsetmotionindex(scene, index)` | `CScene::SetMotionByName` / `SetMotionIndex`. By name also sets the "motion requested" flag (0x90) first and resets the frame state and repeat modes afterwards, as the DLL does. |
| `playerptr(id, is_amigo)` | Guest address of the game's `Sonicteam::Player::Object`, or 0. As Core.xex `sub_88091C98`: the actor ID is `m_PlayerData[id].ActorID` for a player and `m_PlayerActorIDs[id]` for an amigo (four slots each; `0xFFFFFFFF` = none), looked up in the actor manager. An earlier version ignored `is_amigo` and returned player `id` for amigo queries. |
| `plugin(playerPtr, name)` | Guest address of the named `IPlugIn` (`Player::Object::FindPlugIn`), or 0. |
| `playername(playerPtr)` | `Player::Object::m_Name` (guest `stdx::string`). |
| `playerstate(playerPtr)` | `Machine2::m_StateID` (0x50), what the DLL's `GetStateID` gets from the `IMachine` virtual `+0x20`. |
| `setplayerstate(playerPtr, id, mode)` | Like the DLL's `SetStateID` (0x88092748): calls the `IMachine` (`[player+0xE4]`) virtual for `mode` (0 -> `+0x0C`, 1 -> `+0x10`, 3 -> `+0x1C`, others nothing). For `Machine2`, `+0x0C` queues `id` as the pending state (+0x54) if a state object is registered for it, and the machine switches on its next step. `MemoryMT:SetStateID` passes a mode only when called with 3+ arguments (the DLL checks `lua_gettop >= 4`). An earlier version wrote `m_StateID` directly, which relabelled the running state without a transition. |
| `swapplayer(playerPtr, name)` | Like the DLL's `SWAP` (0x88092088): calls the game's character package swap `0x82195D20(player, name)`. A nil name is passed as 0, as the DLL does (the game function then takes its no-name path). Used by `khronos.player.Swap` for the Super transformation (`super_manager.lub`) and the custom Mach speed character (`physics_manager.lub`). |
| `playerinput(id)` | The player's input listener state flags, as the DLL's `GetPlayerInput` (0x88079420) gets them: the first of the player's plug-ins (`Object::m_PlugIns`, 0x114) that `__RTDynamicCast`s (the game's, `0x826DF418`, with its type descriptors `IPlugIn@Player` 0x82B175E0 -> `IListener@Input@Player` 0x82B17524) to an `Input::IListener`, then that listener's virtual `+0x14`. On foot that is `ListenerNormal` (vtable 0x8200BD5C, `+0x14` = `m_State` at 0x48; checked equal to the old `CommonContext::m_spInputListenerNormal` read); on vehicles it is that vehicle's listener. Bit layout matches `input_detection.lub`'s `button_to_id`: 1 = a down, 2 = a hold, 4 = a released, 32 = a double press, 256 = x down, 512 = x hold, 1024 = x released, 65536 = rt down, 131072 = rt hold, 262144 = rt released, 524288 = rt double press, 1048576 = dpad right, 2097152 = dpad left. 0 when there is no player or listener (the DLL pushes 0.0 then). |
| `playerrawinput(id, field)` | The player's pad state (`Sonicteam::SoX::Input::Manager::PadState`) as a number: field 0 is `Buttons` (`PadButton`: 2 = b, 16 = y, 64/128/256/512 = dpad up/down/left/right, 1024 = start, 2048 = select, 4096/8192 = lb/rb, 16384 = lt, 32768 = rt, 65536/131072 = l3/r3), fields 1–4 are the `LeftStickX`, `LeftStickY`, `RightStickX`, `RightStickY` floats (-1..1; the scripts compare against 0.1/0.3). Khronos' `GetPlayerRawInput` reads the same fields from the doc virtuals (`mgr + 0x10` Buttons, `+0x20`/`+0x24`/`+0x2C`/`+0x30` the sticks). |
| `callfunc(address, ...)` | Calls the recompiled guest function at `address` with up to 8 integer arguments (`r3`–`r10`, a fresh `PPCContext` keeping `r1/r13/fpscr`), returns its `r3`. |
| `buffer(VectorMeta, args)` | Core.xex `Buffer` (0x8807E960) packing over `args[1..args.n]`: a value `lua_isnumber` accepts (numeric strings too) is one big-endian word truncated like `fctiwz`; a table whose metatable is `VectorMeta` adds its numeric components 1–4 as floats; a userdata adds its address; anything else is skipped. The block is exactly as large as what was written (`Guest_New`; one word for an empty call, where Xbox traps) and its address is returned. |
| `directoryarc(path, ext)` | Lists a U8 archive directory: resolves `scripts.arc` for the path's root through `FileSystem::ResolvePath` (the mod overlay means the highest-priority mod's archive is listed), parses the U8 tree, and returns a Lua table of file basenames whose full path starts with the directory prefix and ends with the extension. The root is the text before `:\`; a path without one uses `game` and is taken whole as the prefix. |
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
The same holds for every `const char*` the guest Lua API takes, `lua_pushstring` and C string
literals included: push with `PushString` (`NativeBuffer`'s `lua_pushstring(L, "n")` read a wrong
key until d52ba54). `GuestString` always returns the same buffer, so two calls feeding one API
call alias each other. `RunChunk` used to pass `GuestString("")` and `GuestString(in_name)` to
`lua_load`; it now calls it once and passes the name as both `data` and chunk name.

### Standard libraries

The game creates Lua states through `lua_open` in two places:

- the mission VM (`sub_8249FB78`, call at `0x8249FBC0`, so the install log says
  `return 0x8249FBC4`), which then opens the standard libraries itself — `luaL_openlibs`
  (`sub_825D9660`: base + coroutine + `_LOADED`), `luaopen_table` (`sub_825D7D18`) and `luaopen_math`
  (`sub_825DB498`) — then opens two game libraries with `luaI_openlib` (`sub_825D6700`): `quat`
  (call at `0x8249FC14`, `luaL_reg` `0x8202AF78`: `rotaxis`, `xrot`, `yrot`, `zrot`) and `Game`
  (call at `0x8249FC3C`, `luaL_reg` `0x8202AFA0`, one upvalue: the VM object; `Sleep`, `Log`,
  `Debug`, `ExecScript`, `ProcessMessage`, `CreateObject`, `GetPlatform`, `LoadArc`, `AttachArc`,
  `DetachArc`, `StateChangeCallback`; `Log`, `Debug` and the three `*Arc` entries all point to the
  same no-op `0x82AD0700`, `li r3,0; blr`, so they are compiled out in retail). Khronos' stage scripts (the `loaders/` and the `Custom.Step` managers)
  run here;
- `LuaSystem` (`sub_825ED208`, call at `0x825ED270`, `return 0x825ED274`), which only calls
  `lua_open`, `lua_atpanic` and `lua_settop` and opens **no** library at all. Khronos'
  loading-screen scripts run in those states (`state_enums.lub` failed with
  `attempt to call global 'setmetatable' (a nil value)`; earlier the bootstrap itself failed with
  `attempt to call global 'type'`).

Coroutines (`lua_newthread`) share their parent's globals and never pass through `lua_open`, so
they need no install of their own.

`print()` writes to the guest stdout, which the host never sees, so `luaB_print` (`sub_825D7D50`)
is overridden to log its arguments first (`LogPrintArguments`: read by type, numbers with
`%.14g`, never `lua_tostring` on a number, which converts the slot in place). Khronos reports
every error its per-manager pcalls catch through `print()` (`Custom.Step Error: ...`). A
bootstrap-level `print` wrapper does not work: the mission VM's `luaL_openlibs` after `lua_open`
puts the original back.

Khronos' `Core.xex` shipped a complete Lua runtime, so `OpenStandardLibraries` now calls the game's
own `sub_825D9660`, `sub_825D7D18` and `sub_825DB498` for every state from `InstallState` (before the
bootstrap) and clears the library tables those leave on the stack. `luaI_openlib` (`sub_825D6700`)
looks the library table up in the globals and reuses it, so the mission VM's own calls afterwards
simply re-register the same functions. The game has **no string library**; the bootstrap
supplies one (see "String library" above).

After a successful bootstrap `RunSelfTest` checks that the base library is present
(`setmetatable` is a function), fetches `__khronos_native.read32` from the globals table and calls
it through `lua_pcall` on a known guest word (exercising the guest closure -> indirect call -> host
trampoline chain), then calls the bootstrap's `Memory(4660)` and checks `.ptr`, and finally runs
`kStringSelfTestSource` (`=stringtest`), a chunk that returns a string listing the checks that
failed (string library: `format` variants, anchored `find` with a capture, `find` miss, `sub`/`len`/`lower`/
`upper`/`rep`/`byte`/`char` and the `gfind` iterator; also Memory, Csd, position and `SWAP`
behaviour); an empty string means all passed. The
self-test runs on every install (about a hundred per session), including a
`Memory(0):SWAP("sonic_new")` call, so a breakpoint or trace on a native fires from `=stringtest`
long before any mod script runs. Because `InstallState`
opens the standard libraries before `RunChunk`, the bootstrap may use them, and some of its
functions do (`type`, `tostring`); its helpers still use `N.parse` and explicit argument dispatch
instead of `tonumber`/`unpack`.

## Lua object model

A bootstrap chunk (`kBootstrapSource` in `khronos_lua.cpp`) is loaded with `lua_load` + `lua_pcall`
inside the `lua_open` override (`sub_825DAAA0`) for every state the game creates. It must stay
**Lua 5.0 compatible** (the guest VM is 5.0): no `...` in expressions or argument lists, no hex
literals, no `#`, no `select`/`goto`; vararg functions use the implicit `arg` table, and `...` is
only accepted after a named parameter. A LuaJIT or Lua 5.1 parse accepts all of these, so it does
not prove a change is 5.0-clean. It defines:

- `Memory(pointer)` — pointer wrapper (`GetPTR`, `IsValidPTR`, `Move`/`FMove`/`ADD`,
  `GetPointer`/`SetPointer`/`SetPointerValue`, `GetBYTE`/`GetDWORD`/`GetFLOAT`/`SetBYTE`/`SetDWORD`/
  `SetFLOAT`, `GetVector`/`SetVector`, `CallFunc`, `GetActorID` at 0x54, `GetIPluginByName`,
  `GetName`, `GetStateID`, `SetStateID`, `GetPosition`/`SetPosition`, `__eq`, `__tostring`).
  `GetPosition`/`SetPosition` use the vector at `[ptr + 0xDC] + 0xB0` (posture control
  position); with no posture control they return a zero Vector / do nothing. Like the DLL's object (push helper
  0x880858F8) it is a table `{ptr, move}`: `Move(n)` adds to `move` and keeps `ptr`, `FMove(n)`
  returns `{ptr + move + n, 0}`, getters (optional offset) and setters (`(value)` or
  `(offset, value)`) and `CallFunc` use `ptr + move`, `__eq` and `GetPTR` use `ptr`, `IsValidPTR` is
  `ptr > 0x40000000` (0x88086C70; recomp keeps the console's small/large page split), and
  `GetPointer` returns `Memory(value)` even when the word is 0. Scripts compare chains with
  `== Memory(0)`, so returning nil (an earlier version did) made `khronos.collision.IsOnGuideSpline`
  always true. Garbage mission pointers from a partly null chain are rejected by `MissionFlagAccess`.
- `CsdObject(p)` / `GetCProject` / `GetCScene` / `GetCNode` — Memory objects with Csd metatables,
  never nil (the DLL wraps them with `Memory(ptr)`); the natives ignore pointers below 0x20000.
- `Vector(x, y, z, w)` — table `{x, y, z, w}` with `__add`/`__sub`/`__tostring`; missing
  components default to 0, `w` to 1.
- `CNodeMT.GetCString` is an alias of `GetText`: Core.xex has no `GetCString`, but
  `ui_utilities.lub:168` calls it.
- `Player(id, is_amigo)` — as Core.xex: a Memory object with `PlayerMeta` (defaults `ID = 0`,
  `ActorPTR = 0`, `AI = false`, falling back to the Memory methods) holding `ID`, `Flags = 0` and
  `AI`. `Player:Reload()` re-resolves `ptr` from `ID`/`AI` and returns self; `super_manager.lub`
  calls it before the Super transformation.
- `player` — the input helper table Khronos' DLL installed (not defined by any `.lub`):
  `GetPlayerInput(id)` (the listener state flags, `N.playerinput`), `GetPlayerRawInput(id)`
  (`{Buttons, LStickX, LStickY, RStickX, RStickY}` from `N.playerrawinput`; numbers, never nil, so
  `khronos.input`'s `bit.AND` works with no player present) and `print(text)` (`N.log`), which
  `flag_manager.lub` / `player_utilites.lub` call.
- `Buffer(...)` — as Core.xex: always packs its arguments with `buffer` (even one: `Buffer(ptr)` is
  a block holding `ptr`) and returns `Memory(block)` with `BufferMeta` (`count` = `arg.n`, `Free()`
  frees `ptr`; other keys fall back to the Memory methods). An earlier version had no `Free` on its
  packed objects, so `khronos.camera.ReleaseFixCamera` (`camera_utilities.lub:82`,
  `message_set:Free()`) killed the calling coroutine. In `SwapToSuper` that skipped the closing
  `SetCutsceneEnabled(false)`, which left pause disabled (`ControlPause`) and `IsCutsceneOn()` true
  for the rest of the session, so later Super transformations played the animation without
  swapping.
- `DebugLabel(text, x, y)` — text holder with `SetText`/`GetText`.
- `GetDirectoryARC(path, extension)` — calls the primitive.
- `bit` — `AND`/`OR`/`XOR`/`NOT` over the primitives (Khronos' DLL provided this table; its
  scripts use `bit.AND`/`bit.OR` on the mission flags, which go up to 2^32).
- `GetTemporaryFlag(mission_ptr, handle)` / `SetTemporaryFlag(mission_ptr, handle, value)` —
  Khronos' DLL helpers over the mission VM's flag array
  (`Sonicteam::Mission::VirtualMachine::m_TemporaryFlags`, 32 big-endian ints at +0x1C4);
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

## Missing-binding reporting

`DLL_BINDINGS` in the bootstrap lists every name `Core.xex` registers (metamethods left out).
Each of the 194 registrations (metamethods included) is `lua_pushstring(name)` (0x88103800), `li r5,0`,
`lua_pushcclosure(fn, 0)` (0x88103970), then `lua_settable` (0x88103D18); the name and `fn` are
built with `lis`/`addi`, so scan for the `bl`s and resolve the pairs (a pointer-table scan finds
nothing). Some names are registered on several metatables with different functions (`Reload`
0x8807F1A8 / 0x88091FA0, `GetName` 0x880813B8 / 0x88093320, `SetStateID` 0x88092748 / 0x88098D08,
`SetPosition` 0x88077998 / 0x880922F8, 11 names in all), and `DLL_BINDINGS` is keyed by name only,
so check which metatable a script uses before assuming the port has a binding.
When a script looks one up and the port does not have it, `reportMissing` logs
`KhronosLua: unimplemented Khronos binding <kind>.<name> at <src:line>` once per state and the
lookup still returns nil, so behaviour is unchanged. The hooks are:

- `MemoryMT`, `DebugLabelMT`: an `__index` fallback on the method table (`trapMissing`).
- `VectorMT.__index`: a vector's fields are raw, so any other key is reported.
- The Csd metatables (`deriveMemoryMeta`): own methods, then `rawget(MemoryMT, key)` (Csd objects
  are Memory objects in the DLL), then report.
- `_G`: a metatable `__index` that wraps any earlier one and reports `global.<name>`.

Names outside the list (game globals, script typos) are not reported. To find the gaps, play and
`grep "unimplemented Khronos binding"` the log. A flood of `cannot resume dead coroutine` is a
consequence, not a cause: look for the first error that coroutine logged.

## Still missing

- The string library is provided, but not `string.gsub`/`string.gmatch` (Lua 5.1 names) — no mod
  script uses them — and there is no string metatable, so method syntax (`("x"):upper()`) is not
  available either (also unused). `math.lerp`/`math.slerp` are *not* missing:
  `scripts/stage/khronos/math_utilities.lub` defines them on top of the math library.
- DLL bindings the scripts name but never reach, so they are not implemented (reaching one is
  logged as above): the scene lights (`GetSceneParamManager`, `GetSceneParam`, `GetAmbientLight`,
  `GetDirectionalLightMain/Sub`) are only used by `player_states.lub`'s `AdjustLightOverTime`,
  defined as process `"AL"` but never started; `OpenPackage`, `RemovePlugin`, `OpenModel`,
  `OpenEffect`, `OpenOther`, `IDynamicLink`, `IVariable` only by `player_utilites.lub`'s
  `HalfSwapSonic`/`HalfSwapSuper`, which nothing calls. `GetActorPTR`/`SetActorPTR` have no
  callers. The Csd scene's `StopMotion` (0x8807F210) and `Render` (0x8807F140) are not implemented
and no script calls them. `SetMode`/`OpenEffect` in object and player scripts are the game's own Lua API, not
  the DLL's.
