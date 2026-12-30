# tools

Build-time helper executables plus two recompiler submodules. All are added from `tools/CMakeLists.txt`; optimisation is controlled by `MARATHON_RECOMP_OPTIMIZE_TOOLS` (default ON: `-O3`/`/O2` + IPO).

| Tool | Purpose |
| --- | --- |
| `bc_diff/` | Byte-compare helper used in development. |
| `file_to_c/` | Converts a binary file into a C array/header (optional zstd compression); used by the `BIN2C` CMake helper in `MarathonRecomp/CMakeLists.txt` for embedding resources. |
| `fshasher/` | Walks a directory tree and emits XXH3-64 content-hash tables for the installer (`MarathonRecomp/install/hashes/`). |
| `u8extract/` | Extracts Unreal/”u8” archive packages (used for `shader.arc`, `shader_lt.arc`); links zlib. |
| `x_decompress/` | Decompresses Xbox 360 XMem/LZX-compressed data; links bundled libmspack. |
| `xexshaderextract/` | Extracts shader payloads from a `default.xex`; links `XenonUtils`. |
| `XenonRecomp/` | **Git submodule.** PowerPC static recompiler. Must be initialised; provides `XenonUtils/ppc_context.h` and the `XenonRecomp` target. |
| `XenosRecomp/` | **Git submodule.** Xenos shader recompiler (Xbox 360 shader bytecode → HLSL/SPIR-V/DXIL/Metal); also bundles `smol-v` and `simde`. |

Submodules are empty in a non-recursive clone; initialise with `git submodule update --init --recursive` before configuring CMake.

Local submodule change (Legacy of Solaris port, commit `7b64711`): `XenonRecomp/XenonRecomp/recompiler.cpp` `Analyse()` now collects direct non-link `b`/`bc` targets that land inside a function's range without a symbol and creates a `sub_<addr>` running from the target to the end of the containing function. Mod byte patches frequently jump into the middle of a function; without this XenonRecomp emitted `// ERROR` at the target and dropped the callee-saved register restores on that path.
