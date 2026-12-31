# MarathonRecomp (host application)

The main executable. It initialises the host, boots the recompiled game and replaces Xbox 360 system functionality with native implementations.

## Entry points

- `main.cpp` — `main()`: parses CLI flags (`--install`, `--install-dlc`, `--use-cwd`, `--install-check`, `--skip-logos`, `--graphics-api-retry`, `--sdl-video-driver`), initialises logging/registry, loads config, kicks off the periodic update check, runs `InstallerWizard` when the game is not installed, calls `KiSystemStartup()` (mounts content, starts XAudio), loads the XEX/module (`LdrLoadModule`), creates the GPU device, then starts the guest at the executable entry point via `GuestThread::Start`.
- `app.h` / `app.cpp` — `AppMarathonRecomp : Sonicteam::AppMarathon`. Extends the game's app object, hooks its constructor and `Run` (pre/post update) via PPC function overrides, drives `Video::BeginCpuFrame`/`EndCpuFrame`, pause-task updates, mouse capture, integrity checks, and `InitPatches()`.
- `preload_executable.cpp/.h` — Windows-only preloading of the executable file for faster startup.
- `exports.cpp/.h` — small host→guest sound helpers.

## Directory map

| Dir | Role |
| --- | --- |
| `api/` | Reverse-engineered game class/struct layouts and function-pointer tables (`Marathon.h` umbrella, namespaces `Sonicteam`, `Acroarts`, `Kaim`, `Chao`, `hk330`, `Cal`, `stdx`, `boost`, `XAudio`, `lua50`, `Common`). |
| `apu/` | XAudio/XMA audio emulation and host audio drivers. |
| `cpu/` | Guest thread management, `PPCContext` TLS access, guest stack allocation. |
| `gpu/` | Xenos/D3D9 guest device emulation on top of `plume`; shaders, pipelines, textures, MSAA, ImGui rendering. |
| `hid/` | Input subsystem: peripheral manager, messages, SDL3 driver, keyboard/mouse/gamepad mapping. |
| `install/` | Game/DLC installer, virtual filesystems (directory, ISO, XContent), file hashes for validation. |
| `kernel/` | Xbox 360 kernel (`xboxkrnl.exe`), XAM (`xam.xex`), XDM, memory manager, guest filesystem. |
| `locale/` | Strings for custom UI and achievements; per-language config strings. |
| `mod/` | Mod loader/path resolution, executable byte patches and INI parser (`ModLoader::Init()` runs in `main.cpp` before `KiSystemStartup()`). |
| `os/` | Cross-platform OS abstractions (logger, registry, process, version, locale, media, dark theme) with per-OS implementations. |
| `patches/` | Host C++ hooks into original game functions (aspect ratio, camera, audio, text, save/menu/title tasks, pause, input, Lua, etc.). |
| `res/` | Embedded resources and templates (credits, CSD modifier JSON, version, icons, rc). |
| `ui/` | SDL window management and ImGui menus (options, achievements, installer wizard, message boxes, faders). |
| `user/` | Config definitions/loading (`config.toml`), paths, registry store, achievement data/manager. |
| `utils/` | Small helpers: host threads, ring buffer, bit stream, strings, message box, serialization interfaces. |

## Top-level headers

`stdafx.h` is the precompiled header (pulls in SDL3, imgui, toml++, json, zstd, plume types via `video.h`, generated `ppc_recomp_shared.h`). `framework.h` has string/rounding helpers and `PROC_ADDRESS`/`LIB_FUNCTION`. `message.h` / `message_receiver.h` implement the lightweight typed message bus used by HID and game listeners. `xxHashMap.h` wraps `ankerl::unordered_dense` keyed by XXH3 hashes (`HashStr`). `mutex.h` aliases Win32 critical sections or `std::mutex`. `sdl_listener.h`/`sdl_events.h` provide an SDL event listener registry.

## Host/guest boundary

- Guest code is generated into `MarathonRecompLib` (build output `generated/ppc/ppc_recomp.*.cpp`). Host code can override a guest function by defining `PPC_FUNC(sub_XXXXXXXX)` and declaring `PPC_FUNC_IMPL(__imp__sub_XXXXXXXX);` to call the original implementation.
- `GUEST_FUNCTION_HOOK(sub_..., HostFunction)` in `kernel/function.h` wraps a native function as a guest callable, translating PPC register arguments.
- Mid-asm hooks are configured as `[[midasm_hook]]` entries in `MarathonRecompLib/config/Marathon.toml.in` (`switch_table.toml` holds only jump tables); their C++ implementations live mostly under `patches/` and are called with `PPCRegister` references.
- Indirect calls and jumps (`bctrl`, `bctr`) go through `PPC_CALL_INDIRECT_FUNC` → `PPC_LOOKUP_FUNC` (`tools/XenonRecomp/XenonUtils/ppc_context.h:111`), a host-pointer table at `base + PPC_IMAGE_BASE + PPC_IMAGE_SIZE + (addr - PPC_CODE_BASE) * 2` covering the code range in generated `ppc_config.h`. A target XenonRecomp never made a function for has a null entry, so the call jumps to host address 0 (gdb shows `#0 0x0`).
- Pointers into guest memory are 32-bit offsets; use `g_memory.Translate()` / `g_memory.MapVirtual()`. Mapped game objects use `be<T>` and `xpointer<T>` from the generated PPC headers.

## Build notes

- Sources are listed explicitly in `CMakeLists.txt` as `MARATHON_RECOMP_*_CXX_SOURCES`; new `.cpp` files must be added there, in alphabetical order. This `CMakeLists.txt` has CRLF line endings (the top-level one is LF); keep them when editing.
- Windows defines `MARATHON_RECOMP_D3D12`; macOS defines `MARATHON_RECOMP_METAL`; Linux can define `MARATHON_RECOMP_FLATPAK`.
- Platform files are selected in `CMakeLists.txt` by `WIN32` / Linux / `APPLE`.
- `res/` files are embedded with `file_to_c` (see `BIN2C` function in `CMakeLists.txt`).
