# thirdparty

Mostly git submodules plus one vendored library. Only `o1heap` is checked into the repo; the rest are empty without `--recurse-submodules`.

| Library | Use |
| --- | --- |
| `plume/` | Render hardware abstraction (`plume_render_interface*`), Vulkan/D3D12/Metal backends. |
| `SDL/`, `SDL_mixer/` | Window, events, audio mixing. |
| `imgui/`, `implot/` | Custom menus and debug plots. |
| `ffmpeg-core/` | Video decoding (`.wmv`/XMV playback). |
| `json/` | nlohmann json (CSD modifier files, save/achievement JSON). |
| `o1heap/` | Deterministic heap used for guest physical memory allocations (`kernel/memory.cpp`). |
| `ddspp/`, `stb/`, `msdf-atlas-gen/`, `zlib/` | Texture, font and compression helpers. |
| `concurrentqueue/` | Lock-free queues for async work. |
| `unordered_dense/`, `magic_enum/`, `nativefiledialog-extended/`, `vcpkg/` | Containers, enum reflection, file dialogs, vcpkg checkout/triplets. |

The `vcpkg.json` manifest adds `directx-headers` and `directx12-agility` (Windows), `freetype` and `curl`. The app also links `fmt::fmt`, `libzstd_static`, `tomlplusplus::tomlplusplus` and `xxHash::xxhash`, which are resolved through the same vcpkg toolchain/overlay configuration.

`CMakeLists.txt` configures subordinate options (disables SDL_mixer codecs, MSDF extras, zlib tests; enables plume Vulkan on Linux and D3D12 agility on Windows) then adds each library. Dependency versions are pinned by submodule commits and `vcpkg.json`.
