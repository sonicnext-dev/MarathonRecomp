# Marathon Recomp — repository guide

Unofficial PC port of the Xbox 360 game *Sonic the Hedgehog (2006)*, built by **static recompilation** of the PowerPC executable and Xenos shaders into host C++ and shader source. Targets Windows, Linux and macOS.

No game assets are stored here. Building or running requires the user's own game files.

## Layout

| Path | Purpose |
| --- | --- |
| `MarathonRecomp/` | Host application: runtime, kernel/OS emulation, GPU backend, audio, input, UI, patches. See `MarathonRecomp/AGENTS.md`. |
| `MarathonRecompLib/` | CMake library that runs XenonRecomp/XenosRecomp at build time to generate the recompiled PPC code and shader cache. See `MarathonRecompLib/AGENTS.md`. |
| `MarathonRecompResources/` | Git submodule holding embedded resources (fonts, images, `bc_diff` patches) referenced by `RESOURCES_SOURCE_PATH` in `MarathonRecomp/CMakeLists.txt`; required at build time. |
| `thirdparty/` | Git submodules and vendored libraries (SDL3, SDL_mixer, plume, imgui, implot, json, magic_enum, msdf-atlas-gen, nativefiledialog-extended, o1heap, stb, zlib, etc.; fmt/zstd/toml++/xxHash come via the vcpkg toolchain). |
| `tools/` | Build-time helper executables and the XenonRecomp/XenosRecomp submodules. See `tools/AGENTS.md`. |
| `docs/` | Building and disc-dumping guides. |
| `flatpak/` | Flatpak manifest and metadata. |
| `.github/` | CI workflows (`validate.yml` builds all presets on Linux/macOS/Windows). |
| `toolchains/` | CMake toolchain file for Linux Clang. |

## How it works

- **XenonRecomp** (submodule `tools/XenonRecomp`) turns `MarathonRecompLib/private/default.xex` into `generated/ppc/ppc_recomp.*.cpp` plus `ppc_context.h` / `ppc_func_mapping.cpp`, using `MarathonRecompLib/config/Marathon.toml.in` (function allowlist, mid-asm hooks) and `switch_table.toml`. `config/generate_recompiler_config.cmake` generates the `Marathon.toml` it reads and, when `private/midasm_hooks.txt` is present, drops the mid-asm hooks that a port's byte patches replace (likewise `private/extra_functions.txt` adds functions and `private/switch_tables.txt` adjusts the switch table; see `MarathonRecompLib/AGENTS.md`). This is a *build-time* dependency; the generated files are not checked in.
- **XenosRecomp** (submodule `tools/XenosRecomp`) converts extracted Xenos shaders (`shader.arc`, `shader_lt.arc`, `default.xex`) into `generated/shader/shader_cache.cpp`.
- The host app (`MarathonRecomp`) supplies replacements for Xbox 360 kernel/OS calls (`PPC_FUNC` overrides, `GUEST_FUNCTION_HOOK`), emulates the guest D3D9/Xenos device on top of `plume` (Vulkan/D3D12/Metal), and hooks original game functions with C++ patches.
- Guest code runs on host threads; guest addresses are 32-bit offsets into a single mapped guest memory block (`g_memory`, `kernel/memory.h`). Guest/host calls cross through `CPU/` (`PPCContext`, `GuestToHostFunction`, `HostToGuestFunction`).

## Mods

`ModLoader` (`MarathonRecomp/mod/mod_loader.{h,cpp}`) is initialised in `main.cpp` before `KiSystemStartup()` and is consulted by `kernel/io/file_system.cpp` for every guest file open and directory listing.

- Two sources: the legacy ModsDb (`cpkredir.ini` + `ModsDbIni`, UMM/HMM mods) and **portable mods** under `<user>/mods` (falling back to `<game>/mods`), ordered by `mods.txt` (later entries take priority). Each portable mod folder carries a `mod.ini` and the game layout (`xenon/archives/…`, `win32/archives/…`).
- `<mods dir>/executable_patches.txt` holds image-relative byte patches (`<offset hex> <bytes hex> [source]`) that `ModLoader::ApplyExecutablePatches` copies into guest memory after the module is loaded. Code patches only take effect when the executable was recompiled from a patched image.
- See `MarathonRecomp/mod/AGENTS.md` for details.

## Building

Prerequisites: CMake ≥ 3.20, Ninja, Clang, `VCPKG_ROOT` set, submodules initialised (`git clone --recurse-submodules`; includes `MarathonRecompResources`, `thirdparty/*`, and the recompilers under `tools/`), and the three game files in `MarathonRecompLib/private/` (`default.xex`, `shader.arc`, `shader_lt.arc`). Full instructions are in `docs/BUILDING.md`.

Linux example:

```bash
cmake . --preset linux-release
cmake --build ./out/build/linux-release --target MarathonRecomp
```

Presets: `linux-{debug,relwithdebinfo,release}`, `macos-{...}`, `x64-Clang-{...}`, `arm64-Clang-{...}`. `VCPKG_ROOT` must be defined or CMake fails in the top-level `CMakeLists.txt`.

## Conventions and constraints

- C++20. Project-wide flags include `-fno-strict-aliasing` and strict FP (`-ffp-model=strict` / `/fp:strict`); guest code relies on exact float behaviour.
- Includes are relative to `MarathonRecomp/` (e.g. `<kernel/memory.h>`, `<api/Marathon.h>`), not relative to the current file.
- Braces on new lines, 4-space indentation, no trailing whitespace (`.editorconfig`).
- Guest-facing mapped structs use big-endian `be<T>`, guest pointers `xpointer<T>`, and must assert layout with `MARATHON_ASSERT_OFFSETOF` / `MARATHON_ASSERT_SIZE` (see `MarathonRecomp/api/README.md`).
- Never commit game assets or files derived from them.
- `CONTRIBUTING.md` states an explicit policy against AI-generated contributions; do not produce PRs/patches for this repo with AI unless the user confirms they want that. Analysis and documentation in this workspace are fine.

## Where to start reading

1. `MarathonRecomp/MarathonRecomp/main.cpp` — startup, installer check, module load, guest thread start.
2. `MarathonRecomp/MarathonRecomp/app.cpp` — `AppMarathonRecomp` subclass and frame update hooks.
3. `MarathonRecomp/MarathonRecomp/kernel/` — Xbox 360 kernel/XAM emulation and guest memory.
4. `MarathonRecomp/MarathonRecomp/gpu/` — Xenos → plume translation and presentation.
5. `MarathonRecomp/MarathonRecomp/patches/` — gameplay/QoL hooks into original game functions.
