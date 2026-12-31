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

Second local change (commit `9943032`): `Analyse()` also follows each `bctr` back through `mtctr` to the `lwzx` that loaded the target, evaluates the `lis`/`addis`/`addi` chain that set the table base, and makes a `sub_<addr>` for every code pointer in the table. It skips a `bctr` when a `switch_table.toml` entry lies between the function start and the `bctr`, because that file keys a switch by its dispatch sequence, not its table base; without the check ~2900 functions were recreated for the game's own switches. Reason: LoS replaces `sub_821A8540` with a dispatcher whose case bodies have no symbol, so the guest jumped to 0 on the mission loading screen.

XenonRecomp traps (files under `XenonRecomp/`):

- `lis` disassembles as `PPC_INST_LIS` (operands `rD, imm`), not as `addis` with `rA = 0`; code matching on `PPC_INST_ADDIS` alone misses it (`XenonRecomp/recompiler.cpp:1400`).
- Paths in the config are appended to the config file's directory (`XenonRecomp/recompiler_config.cpp:5,74`, `XenonRecomp/recompiler.cpp:23,3068`), so absolute paths do not work.
- Output files whose content is unchanged are not rewritten (XXH3 compare, `XenonRecomp/recompiler.cpp:3082`); see `MarathonRecompLib/AGENTS.md` for what that means for ninja.
- `Function::Analyze` (`XenonAnalyse/function.cpp`, "Sort and invalidate discontinuous blocks") drops every block after the first gap. A patch that turns a branch into `b` over code can cut a function short; e.g. LoS writes `48 00` at `0x8220924C`, which ended `sub_82209208` early and failed the C++ build with `undeclared label loc_...`.

XenosRecomp requires a D3DX constant table in every shader container (`XenosRecomp/XenosRecomp/shader_recompiler.cpp:1291`). The assert is compiled out in Release, so a container with `constantTableOffset == 0` gives HLSL with undeclared `cN` / `sN_*DescriptorIndex` and the step crashes. The LoS port fixes its input with `LoS-Port/tools/shaderfix.py` instead of patching XenosRecomp.
