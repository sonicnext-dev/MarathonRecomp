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

There are 23 slots, registered **once** (`EnsureInitialized`, called lazily from `Init()` and from
`InstallState` because the game creates its first Lua state before `InitPatches()` runs) and shared
by every Lua state. Registering per state would exhaust the 128-entry `g_hostFunctions` array and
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
| `callfunc(address, ...)` | Calls the recompiled guest function at `address` with up to 8 integer arguments (`r3`–`r10`, a fresh `PPCContext` keeping `r1/r13/fpscr`), returns its `r3`. |
| `message(id, ...)` | Packs the arguments into a 0x200-byte guest buffer: numbers as 32-bit big-endian words, tables (`Vector`) as four floats at +0,+4,+8,+12, in order; returns the buffer address. |
| `directoryarc(path, ext)` | Lists a U8 archive directory: resolves `scripts.arc` for the path's root through `FileSystem::ResolvePath` (the mod overlay means the highest-priority mod's archive is listed), parses the U8 tree, and returns a Lua table of file basenames whose full path starts with the directory prefix and ends with the extension. |

## Installation and self-test

`InstallState` runs from the `lua_open` override: it builds `__khronos_native` (one closure per
primitive) and then runs the bootstrap chunk through `lua_load` + `lua_pcall` (`RunChunk`). Errors
are logged and swallowed here (the chunk is protected). `__khronos_native` is published with
`SetGlobal`, which resolves a relative stack index to an absolute one *before* pushing the name —
pushing the name first shifts the stack, and a `-1` then means the name string, so the global
became `"__khronos_native"` (a string) instead of the table; the bootstrap still installed, but the
first `Memory(...)` call at runtime failed with `attempt to index a string value`.

After a successful bootstrap `RunSelfTest` fetches `__khronos_native.read32` from the globals table
and calls it through `lua_pcall` on a known guest word, which exercises the guest closure -> indirect
call -> host trampoline chain. It only uses the primitives because the game opens the Lua base
library (and installs its own panic handlers) *after* `lua_open` returns, so `type`, `string`, … are
not available to a chunk run at install time.

## Lua object model

A bootstrap chunk (`kBootstrapSource` in `khronos_lua.cpp`) is loaded with `lua_load` + `lua_pcall`
inside the `lua_open` override (`sub_825DAAA0`) for every state the game creates. It must stay
**Lua 5.0 compatible** (the guest VM is 5.0): no `...` in expressions or argument lists, no hex
literals, no `#`, no `select`/`goto`; vararg functions use the implicit `arg` table, and `...` is
only accepted after a named parameter. It defines:

- `Memory(pointer)` — pointer wrapper (`GetPTR`, `IsValidPTR`, `Move`/`FMove`/`ADD`,
  `GetPointer`/`SetPointer`/`SetPointerValue`, `GetBYTE`/`GetDWORD`/`GetFLOAT`/`SetBYTE`/`SetDWORD`/
  `SetFLOAT`, `GetVector`/`SetVector`, `CallFunc`, `GetActorID` at 0x54, `GetIPluginByName`,
  `GetName`, `GetStateID`, `SetStateID`, `__eq`, `__tostring`).
- `Vector(x, y, z, w)` — table `{x, y, z, w}` with `__add`/`__sub`/`__tostring`.
- `Player(id, is_amigo)` — `Memory(playerptr(id, is_amigo))`.
- `CsdObject(pointer)` — currently a `Memory` wrapper.
- `Buffer(...)` — one argument: a owned-by-others wrapper around that pointer; more arguments: a
  packed `message(...)` buffer with `Free()`, `GetSize()` (at +4), `GetErrorCode()` (0).
- `DebugLabel(text, x, y)` — text holder with `SetText`/`GetText`.
- `GetDirectoryARC(path, extension)` — calls the primitive.

## Still missing

The gameplay-stage Csd API (`CsdObject:GetCProject`, `CProject:GetCScene`, `CScene:GetCNode`,
`CNode:SetText`/`GetCString`, `OpenEffect`/`OpenPackage`/`OpenModel`) and the remaining `Player`
helpers (`GetPosition`, `SetPosition`, `SWAP`, `GetActorPTR`, `SetActorPTR`) are not implemented
yet; scripts that reach for them fail with a Lua "attempt to call method" error, logged by
`lua_patches.cpp`'s `luaG_errormsg` override. The engine layouts they need are in
`MarathonRecomp/api/Sonicteam/CsdObject.h` (`m_pCsdProject` at 0x24) and
`MarathonRecomp/api/Chao/CSD/Manager/csdm{Project,Scene,Node}.h`.
