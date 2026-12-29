# MarathonRecompLib

Build-time generated library: recompiled PowerPC game code plus the precompiled shader cache. It has no handwritten runtime logic beyond config files.

## What it builds

`CMakeLists.txt` defines custom commands that run the tools in `tools/`:

- **XenonRecomp** reads `config/Marathon.toml` (configured from `config/Marathon.toml.in`), the game's `private/default.xex`, and `config/switch_table.toml`, and emits into `${CMAKE_CURRENT_BINARY_DIR}/generated/ppc/`:
  - `ppc_config.h`, `ppc_context.h`, `ppc_func_mapping.cpp`, `ppc_recomp_shared.h` (precompiled header)
  - `ppc_recomp.0.cpp` … `ppc_recomp.145.cpp`
- **u8extract** unpacks `private/shader.arc` and `private/shader_lt.arc`, **xexshaderextract** extracts shaders from `default.xex`, and **XenosRecomp** compiles them into `generated/shader/shader_cache.cpp`.
- `shader/shader_cache.h` is copied next to the generated shader cache; it declares `ShaderCacheEntry` and the compressed DXIL/SPIR-V/AIR blobs and entry tables.

The generated files are consumed by `MarathonRecomp` (`ppc_recomp_shared.h` is force-included via the PCH; `generated/` is on the include path).

## Required private inputs

`private/` must contain `default.xex`, `shader.arc`, `shader_lt.arc` (see `docs/BUILDING.md`). It is gitignored and not shipped.

## Directory map

- `config/Marathon.toml.in` — XenonRecomp settings: input/output paths, register localisation options, special function addresses (`longjmp`, `setjmp`, rest/save GPR/FPR/VMX helpers), extra function list.
- `config/switch_table.toml` — switch/jump-table descriptions and all `[[midasm_hook]]` entries (hook name, address, registers, optional jump targets). Hook names correspond to C++ functions in `MarathonRecomp/patches/` and `MarathonRecomp/`.
- `shader/shader_cache.h` — interface shared with generated `shader_cache.cpp`.

## Notes

- Do not edit generated output; change the templates/config or the tools instead.
- Adding a mid-asm hook means editing `switch_table.toml` and implementing the named function in the host app.
