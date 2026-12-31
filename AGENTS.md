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

Presets: `linux-{debug,relwithdebinfo,release}`, `macos-{...}`, `x64-Clang-{...}`, `arm64-Clang-{...}`. `VCPKG_ROOT` must be defined or CMake fails in the top-level `CMakeLists.txt:3`.

Build traps:

- The presets set `VCPKG_ROOT` only for `cmake --preset`. When `cmake --build` re-runs configure on its own (after a CMakeLists or template change) it is not set and configure fails, so `export VCPKG_ROOT=$PWD/thirdparty/vcpkg` first.
- `cmake --build … | tail` returns `tail`'s exit code; use `set -o pipefail` or check the log for the link step.
- Fedora 44 toolbox: on top of the dnf list in `docs/BUILDING.md`, SDL3's configure needs `libXScrnSaver-devel libX11-devel libXext-devel libXcursor-devel libXi-devel libXfixes-devel libXrandr-devel libXrender-devel libXtst-devel libxkbcommon-devel wayland-devel alsa-lib-devel pulseaudio-libs-devel` (fails on XSCRNSAVER without them), and vcpkg needs `ccache zip unzip tar autoconf automake libtool`. Bootstrap with `thirdparty/vcpkg/bootstrap-vcpkg.sh -disableMetrics`.
- Host build without Flatpak (cmake exists only in the toolbox): `cmake -S MarathonRecomp -B <dir outside the repo> -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_INTERPROCEDURAL_OPTIMIZATION=ON -DCMAKE_TOOLCHAIN_FILE=<vcpkg>/scripts/buildsystems/vcpkg.cmake -DVCPKG_CHAINLOAD_TOOLCHAIN_FILE=<repo>/toolchains/linux-clang.cmake -DCMAKE_{C,CXX}_COMPILER_LAUNCHER=ccache -DMARATHON_RECOMP_SAVE_DIRECTORY=save-los -DMARATHON_RECOMP_GAME_DIRECTORY=.var/app/io.github.sonicnext_dev.marathonrecomp/data/MarathonRecomp`. Keep the build dir and any vcpkg copy out of the repo: the Legacy of Solaris Flatpak manifest copies the whole tree (`"type": "dir", "path": "../"`). Copy vcpkg with `cp -r --no-preserve=context` (`cp -a` fails on SELinux contexts).

## Debugging crashes (Linux)

- Recompiled functions show as `__imp__sub_XXXXXXXX` (or `sub_XXXXXXXX`) with `ppc_recomp.N.cpp:line`. Guest registers are `p/x ctx.r31.u32`, `ctx.ctr.u32`; at function entry `PPCContext&` is in `rdi` and `r3` is its first field. One `PPCContext` is shared by every frame of a thread, so outer frames show current register values, not those at their call. `KeBugCheck` is `__builtin_debugtrap()` (SIGTRAP).
- Guest memory is at `g_memory.base`, normally host 0x100000000 (`kernel/memory.cpp:5`), so guest address A is at `0x100000000 + A`. `x/wx` prints host-endian words: `0xfc9b0382` is guest `0x82039bfc`.
- A toolbox (host) build is non-PIE, so `nm -C --numeric-sort` gives run-time addresses. Flatpak builds are PIE; add the load base (`info proc mappings`).
- Cores: `coredumpctl dump <pid> --output=core`, then `gdb -iex "set debuginfod enabled off" <binary> core`. The log tail is often lost (see `MarathonRecomp/os/linux/AGENTS.md`); unprotected Lua errors can be read from the core with `LC_ALL=C grep -a -o 'attempt to[^\x00]*' core`. Cores are ~8 GB; delete them after use.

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
