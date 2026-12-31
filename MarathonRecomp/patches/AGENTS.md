# patches

Host-side fixes, quality-of-life features and hooks into original game functions. Patches are either `PPC_FUNC` replacements (whole-function override), mid-asm hooks configured as `[[midasm_hook]]` entries in `MarathonRecompLib/config/Marathon.toml.in`, or listener/event objects used by overridden tasks.

## Files

- `patches.h` — `InitPatches()`; calls `AspectRatioPatches::Init()`, `CameraPatches::Init()` and `KhronosLua::Init()`.
- `aspect_ratio_patches.{h,cpp}` — dynamic aspect ratio, widescreen offsets, CSD (UI) node stretching; loads `res/csd_modifiers.json` via `CsdModifierManager`, then a `csd_modifiers.json` (same format) from each mod include directory, lowest priority first, so a later mod wins on a shared path. Mods that add CSD scenes need this: an unlisted scene is centred, so on a non-16:9 window LoS' `sprite/maindisplay/gem_swapper`/`gem_selector_bg` stayed put while the edge-aligned `power` bar moved over them. Overrides many `sub_...` functions.
- `csd_modifier.{h,cpp}`, `csd_modifier_manager.{h,cpp}` — JSON-described per-node UI modifiers (alignment, stretch, scale) for CSD elements; `DrawDebug` overlay.
- `camera_patches.{h,cpp}` — camera behaviour fixes (FOV, mouse look, inversion, orbit, collision fallback), `SonicCameraEx` extension.
- `audio_patches.{h,cpp}` — audio attenuation/volume updates, power-up jingle duration, language selection hooks.
- `text_patches.{h,cpp}` — redirects/replaces game messages and text strings (including achievement descriptions).
- `input_patches.cpp`, `player_patches.cpp`, `camera_patches.cpp` — player/control fixes. `player_patches.cpp` overrides the gem can-use check `sub_82217FC0` and the gem drain `sub_82218068` for `Config::RestoreSonicActionGauge`; with the option off each must fall through to its own `__imp__`. The drain used to call `__imp__sub_82217FC0` (the can-use check), so gems never drained (infinite gems under LoS). With the option on, the C++ drain replaces whatever a mod patched into the original. It also hooks the `Sonicteam::Player::Object` constructor `sub_82194D88` to zero the flag word at `+0x214`: the original ctor leaves it uninitialised and loads the first package with it (only the restart, vtable slot 2 `sub_82195500`, clears it). Heap garbage with bit 0x8 made the Super package's `AmigoChange` (flag handler `sub_8223A3B0`) push FixCamera 0x14005, which its dtor `sub_8223A5D0` never pops, so the camera stayed detached until death.
- `loading_patches.{h,cpp}`, `pause_patches.cpp`, `pause_listener.{h,cpp}` — loading-screen and pause hooks/events.
- `MainMenuTask_patches.{h,cpp}`, `TitleTask_patches.cpp`, `SaveDataTask_patches.cpp` — menu/title/save task overrides.
- `movie_patches.{h,cpp}`, `video_patches.cpp` — movie/cutscene and video settings.
- `lua_patches.cpp` — Lua scripting hooks (`luaG_errormsg` logging, `LuaSystem::Callback`).
- `lua_flag_patches.{h,cpp}` — `MissionFlagAccess`: the mission temporary/global flag access shared by the Lua flag API overrides and `khronos_lua.cpp`. Temporary flags are inline (`VirtualMachine::m_TemporaryFlags` at +0x1C4, 32 big-endian words); global flags are message based (`[vm + 4]` is the mission's `SoX::MessageReceiver`, `MsgGetGlobalFlag` 0x1E004 / `MsgSetGlobalFlag` 0x1E005). Overrides the game's four flag Lua C functions (`sub_82515570` GetTemporaryFlag, `sub_825154E8` SetTemporaryFlag, `sub_825156B0` GetGlobalFlag, `sub_82515600` SetGlobalFlag) so they accept **both** conventions: a userdata argument runs the untouched original (the game's own scripts), a number is the mission VM pointer itself (Khronos' scripts, which pass `khronos.pointers.GetMissionPointer()` results). Before this, `GetGlobalFlag(mission, id)` from a Khronos script in the mission state ran the game's function on a null userdata and faulted at guest address 4 (`lwz r11,4(r31)`); a receiver whose vtable is outside the image or whose ProcessMessage slot (vtable +4) is outside the recompiled code (garbage from a broken pointer chain) is rejected and logged rather than called. MSVC vtables live in `.rdata` (`0x82000000`–`0x82160000`, below `PPC_CODE_BASE`; e.g. `TextBook` 0x8204AF48), so requiring the vtable itself to be in the code range rejected every real receiver and silently dropped all Khronos-convention global flag accesses.
- `khronos_lua.{h,cpp}` — native implementation of the Khronos mod's Lua API (normally a PowerPC DLL
  loaded with `XexLoadImage`): host functions (the `__khronos_native` primitives in
  `g_nativeEntries` plus the chunk reader; list and count in `docs/khronos_lua.md`) registered once
  as guest function pointers at `0x82B0A000` (trampolines through
  `g_memory.InsertFunction`), and a Lua-5.0 bootstrap chunk
  (Memory/Vector/Player/CsdObject/Buffer/DebugLabel/GetDirectoryARC/string) loaded in every
  `lua_open` override (`sub_825DAAA0`). `InstallState` also opens the game's standard libraries
  (base, coroutine, table, math via `sub_825D9660`/`sub_825D7D18`/`sub_825DB498`) because the
  `LuaSystem` states (`sub_825ED208`, install log `return 0x825ED274`; Khronos' loading-screen
  scripts) get none from the game. The stage scripts (loaders, `Custom.Step` managers) run in the
  mission VM state (`sub_8249FB78`, `return 0x8249FBC4`), which opens them itself after
  `lua_open`. It also supplies the **string library** the game does not have at all (`format`,
  `find` with Lua 5.0 patterns, `sub`, `len`, `rep`, `byte`, `char`, `lower`, `upper` as primitives; `gfind` as a
  bootstrap closure over `find`). Every string handed to the guest Lua API (`lua_pushstring`,
  `lua_pushlstring`, chunk names, C literals) must be a *guest* pointer: use `PushString`,
  `PushHostString` or `GuestString`. A host pointer silently gives the script a wrong string
  (`string.format` returned garbage until the self-test caught it; `NativeBuffer`'s `"n"` key had
  the same bug, d52ba54). `GuestString` returns one shared 0x400-byte buffer, so two results in
  one call alias: `RunChunk`'s `lua_load` gets `GuestString("")` and `GuestString(in_name)`, and
  which survives depends on argument evaluation order. `print()` reaches the host log through an
  override of `luaB_print` (`sub_825D7D50`, `LogPrintArguments`); a bootstrap-level wrapper does
  not survive because the mission VM calls `luaL_openlibs` after `lua_open`. The bootstrap also
  supplies the Khronos DLL globals the scripts assume: the `bit` table
  (`AND`/`OR`/`XOR`/`NOT`, 32-bit unsigned), `GetTemporaryFlag`/`SetTemporaryFlag` (the mission
  VM's flag array, `VirtualMachine::m_TemporaryFlags` at +0x1C4) and
  `GetGlobalFlag`/`SetGlobalFlag` (primitives `getglobalflag`/`setglobalflag` over
  `MissionFlagAccess`) for the states that never get the game's mission API, and the `player`
  input table (`GetPlayerInput` = virtual `+0x14` of the first player plug-in that the game's
  `__RTDynamicCast` (0x826DF418) makes an `Input::IListener`, as the DLL does; on foot
  `ListenerNormal::m_State`), `GetPlayerRawInput` = the input manager's `PadState`
  fields, `player.print` -> `N.log`; primitives `playerinput`/`playerrawinput`; read by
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
  `Codes.BootDirectlyToDevTitle` overrides `DocMarathonState::StartMainMode` (`sub_82161AB8`, `debug_patches.cpp`). `Codes.BootDirectlyToTitle` is not a patch: it only sets `App::m_IsReturningToTitle` (`app.cpp:161`, same as `--skip-logos`), which skips the logos.
  `SetLifeBarAnimation` (mid-asm at `0x824D804C`/`80A8`/`8F34`) handles `Config::RestoreContextualHUDColors` through the per-character HUD colour table `Globals::ms_pMainDisplayColors` (`0x82036BE4`, 9 floats indexed by `Character`, all 0 in retail). With the option off it restores a copy of the table taken on the first call. It used to write zeros, which erased mods that patch the table: LoS' `patch.mlua` sets the same values the option uses (Shadow/Omega/Rouge 1, Silver/Amy/Blaze 2) and adds the matching code patches at `0x824D8040`/`809C`/`8F28`/`0x824DEB34`. As a result, Omega's power/score/time/ring HUD stayed blue.
  The HUD message handler `sub_824DEE68` switches on the message kind `[msg+8]` (0..23): kinds 0-3 call the setters `sub_824D8898`/`sub_824D8B10`/`sub_824DE720`/`sub_824DEAC8`, which OR 1/2/4/256 into the visible-element mask at `HUDMainDisplay+0x74`; kind 4 calls `sub_824D7FA8` (holds the `0x824D804C`/`80A8` hooks) and kind 5 `sub_824D8D58` (holds `0x824D8F34`). Which element each mask bit is has not been checked.
- `hook_event.h` — `IHookEvent` / `IContextHookEvent<T>` interfaces for patch events.

## Conventions

- Whole-function overrides declare `PPC_FUNC_IMPL(__imp__sub_XXXXXXXX);` and call it to run the original where needed.
- Mid-asm hook function names must match the `[[midasm_hook]]` `name`s in `MarathonRecompLib/config/Marathon.toml.in` (`switch_table.toml` holds only jump tables); parameters are `PPCRegister&` or plain values matching the configured registers.
- Most behaviour is gated by `Config::...` options from `user/config.cpp`; add a config option instead of hardcoding when it is user-facing.
- Keep patches small and isolated; prefer listener/hook-event classes over editing unrelated overrides.
