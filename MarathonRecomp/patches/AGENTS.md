# patches

Host-side fixes, quality-of-life features and hooks into original game functions. Patches are either `PPC_FUNC` replacements (whole-function override), mid-asm hooks configured in `MarathonRecompLib/config/switch_table.toml`, or listener/event objects used by overridden tasks.

## Files

- `patches.h` — `InitPatches()`; calls `AspectRatioPatches::Init()`, `CameraPatches::Init()` and `KhronosLua::Init()`.
- `aspect_ratio_patches.{h,cpp}` — dynamic aspect ratio, widescreen offsets, CSD (UI) node stretching; loads `res/csd_modifiers.json` via `CsdModifierManager`; overrides many `sub_...` functions.
- `csd_modifier.{h,cpp}`, `csd_modifier_manager.{h,cpp}` — JSON-described per-node UI modifiers (alignment, stretch, scale) for CSD elements; `DrawDebug` overlay.
- `camera_patches.{h,cpp}` — camera behaviour fixes (FOV, mouse look, inversion, orbit, collision fallback), `SonicCameraEx` extension.
- `audio_patches.{h,cpp}` — audio attenuation/volume updates, power-up jingle duration, language selection hooks.
- `text_patches.{h,cpp}` — redirects/replaces game messages and text strings (including achievement descriptions).
- `input_patches.cpp`, `player_patches.cpp`, `camera_patches.cpp` — player/control fixes.
- `loading_patches.{h,cpp}`, `pause_patches.cpp`, `pause_listener.{h,cpp}` — loading-screen and pause hooks/events.
- `MainMenuTask_patches.{h,cpp}`, `TitleTask_patches.cpp`, `SaveDataTask_patches.cpp` — menu/title/save task overrides.
- `movie_patches.{h,cpp}`, `video_patches.cpp` — movie/cutscene and video settings.
- `lua_patches.cpp` — Lua scripting hooks (`luaG_errormsg` logging, `LuaSystem::Callback`).
- `lua_flag_patches.{h,cpp}` — `MissionFlagAccess`: the mission temporary/global flag access shared by the Lua flag API overrides and `khronos_lua.cpp`. Temporary flags are inline (`VirtualMachine::m_TemporaryFlags` at +0x1C4, 32 big-endian words); global flags are message based (`[vm + 4]` is the mission's `SoX::MessageReceiver`, `MsgGetGlobalFlag` 0x1E004 / `MsgSetGlobalFlag` 0x1E005). Overrides the game's four flag Lua C functions (`sub_82515570` GetTemporaryFlag, `sub_825154E8` SetTemporaryFlag, `sub_825156B0` GetGlobalFlag, `sub_82515600` SetGlobalFlag) so they accept **both** conventions: a userdata argument runs the untouched original (the game's own scripts), a number is the mission VM pointer itself (Khronos' scripts, which pass `khronos.pointers.GetMissionPointer()` results). Before this, `GetGlobalFlag(mission, id)` from a Khronos script in the mission state ran the game's function on a null userdata and faulted at guest address 4 (`lwz r11,4(r31)`); a receiver that is not inside the recompiled code range (garbage from a broken pointer chain) is rejected and logged rather than called.
- `khronos_lua.{h,cpp}` — native implementation of the Khronos mod's Lua API (normally a PowerPC DLL
  loaded with `XexLoadImage`): 40 host functions (39 `__khronos_native` primitives plus the chunk
  reader) registered once as guest function pointers at `0x82B0A000` (trampolines through
  `g_memory.InsertFunction`), and a Lua-5.0 bootstrap chunk
  (Memory/Vector/Player/CsdObject/Buffer/DebugLabel/GetDirectoryARC/string) loaded in every
  `lua_open` override (`sub_825DAAA0`). `InstallState` also opens the game's standard libraries
  (base, coroutine, table, math via `sub_825D9660`/`sub_825D7D18`/`sub_825DB498`) because the
  `LuaSystem` states (`sub_825ED208`) that Khronos' scripts run in get none from the game, and
  supplies the **string library** the game does not have at all (`format`, `find` with Lua 5.0
  patterns, `sub`, `len`, `rep`, `byte`, `char`, `lower`, `upper` as primitives; `gfind` as a
  bootstrap closure over `find`). Host-built strings must be pushed through `PushHostString`:
  `lua_pushlstring` takes a *guest* pointer, and passing a `std::string`'s host pointer silently
  gives the script a wrong string (`string.format` returned garbage until the self-test caught
  it). The bootstrap also supplies the Khronos DLL globals the scripts assume: the `bit` table
  (`AND`/`OR`/`XOR`/`NOT`, 32-bit unsigned), `GetTemporaryFlag`/`SetTemporaryFlag` (the mission
  VM's flag array, `VirtualMachine::m_TemporaryFlags` at +0x1C4) and
  `GetGlobalFlag`/`SetGlobalFlag` (primitives `getglobalflag`/`setglobalflag` over
  `MissionFlagAccess`) for the states that never get the game's mission API, and the `player`
  input table (`GetPlayerInput` = virtual `+0x14` of the first player plug-in that the game's
  `__RTDynamicCast` (0x826DF418) makes an `Input::IListener`, as the DLL does; on foot
  `ListenerNormal::m_State`), `GetPlayerRawInput` = the input manager's `PadState`
  fields, `print` -> `N.log`; primitives `playerinput`/`playerrawinput`; read by
  `input_detection.lub` every frame). Each missing one
  aborted `ActionStage.constructor` before `debug_suite.lua` ran, leaving `InitText` nil and
  crashing the stage load. `Memory` mirrors the DLL's `{ptr, move}` object (verified in
  `Core.xex`): `Move` grows `move`, accessors use `ptr + move`, `__eq`/`GetPTR`/`IsValidPTR`
  (`ptr > 0x40000000`) read `ptr` only, and `GetPointer` returns `Memory(0)` for a null word,
  never nil. An earlier nil return broke every `== Memory(0)` test (`IsOnGuideSpline` was always
  true, so rail data never initialised and grinds never ended). Garbage mission pointers are
  rejected by `MissionFlagAccess` instead. Csd wrappers are never nil either.
  Looking up a `Core.xex` binding name the port lacks (on `_G`, Memory, Csd, Vector, DebugLabel)
  logs `unimplemented Khronos binding <kind>.<name> at <src:line>` once per state and still
  yields nil; `grep` the log after playing to find the gaps.
  `EnsureInitialized()` is lazy because the game creates its first Lua state before `InitPatches()`.
  Documented in `docs/khronos_lua.md`.
- `misc_patches.cpp`, `debug_patches.cpp`, `lib_patches.cpp`, `ui_toggle_listener.cpp` — miscellaneous, debug menu and library overrides.
- `point_light_patches.cpp` — the Legacy of Solaris "Point Light Fixes", as host overrides of the light class' activate (`sub_821A2E88`) and deactivate (`sub_821A2EF0`) vtable methods: on top of the vanilla bodies they raise/lower the object (`0xE5`) and terrain (`0xF0`) point light draw flags together with the active byte (`0x248`) on the light instance `[this+0xC]`, mirroring the sibling light class (`0x821A2930` / `0x821A29A0`). The mod's own `patch.mlua` cannot do this: it writes its replacement code into the light constructor `sub_824F2B10` where `r31` is 0 and clobbers that constructor's join path, so `LoS-Port` drops those three patches and this file replaces them. Both overrides fall through to the original implementation unless `ModLoader::IsModLoaded("Legacy of Solaris - Physics Compatible")`.
- `hook_event.h` — `IHookEvent` / `IContextHookEvent<T>` interfaces for patch events.

## Conventions

- Whole-function overrides declare `PPC_FUNC_IMPL(__imp__sub_XXXXXXXX);` and call it to run the original where needed.
- Mid-asm hook function names must match `switch_table.toml` entries; parameters are `PPCRegister&` or plain values matching the configured registers.
- Most behaviour is gated by `Config::...` options from `user/config.cpp`; add a config option instead of hardcoding when it is user-facing.
- Keep patches small and isolated; prefer listener/hook-event classes over editing unrelated overrides.
