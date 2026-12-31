# MarathonRecompLib

Build-time generated library: recompiled PowerPC game code plus the precompiled shader cache. It has no handwritten runtime logic beyond config files.

## What it builds

`CMakeLists.txt` defines custom commands that run the tools in `tools/`:

- **XenonRecomp** reads `config/Marathon.toml` (generated from `config/Marathon.toml.in` by `config/generate_recompiler_config.cmake`), the game's `private/default.xex`, and `config/switch_table.toml`, and emits into `${CMAKE_CURRENT_BINARY_DIR}/generated/ppc/`:
  - `ppc_config.h`, `ppc_context.h`, `ppc_func_mapping.cpp`, `ppc_recomp_shared.h` (precompiled header)
  - `ppc_recomp.0.cpp` … `ppc_recomp.N.cpp` (N depends on the input image and config)
- **u8extract** unpacks `private/shader.arc` and `private/shader_lt.arc`, **xexshaderextract** extracts shaders from `default.xex`, and **XenosRecomp** compiles them into `generated/shader/shader_cache.cpp`.
  The extraction step declares a stamp file (`${CMAKE_CURRENT_BINARY_DIR}/shader/extracted.stamp`) as its OUTPUT, not the `shader/` directory: a directory's mtime does not change when the extraction overwrites the files already in it, so replacing `private/shader.arc` with a mod's copy left the cache describing the vanilla shaders and the game trapped in `GetOrCreateShader` on the first modded shader it built.
- `shader/shader_cache.h` is copied next to the generated shader cache; it declares `ShaderCacheEntry` and the compressed DXIL/SPIR-V/AIR blobs and entry tables.

The generated files are consumed by `MarathonRecomp` (`ppc_recomp_shared.h` is force-included via the PCH; `generated/` is on the include path).

## Required private inputs

`private/` must contain `default.xex`, `shader.arc`, `shader_lt.arc` (see `docs/BUILDING.md`). It is gitignored and not shipped.

A port that recompiles a *patched* executable also writes `private/midasm_hooks.txt`: one
`<address hex> <hook name> <patched by>` per line, for the mid-asm hooks whose code the patches
replace. The generated `Marathon.toml` drops those hooks, because the instructions they were written
for are gone (and a hook's `jump_address_on_true`/`jump_address` target may no longer be a block of
the function it lands in, which fails the generated C++ compile). Without the file the config is the
template with its paths substituted, exactly as before.

It may also write `private/extra_functions.txt`: one `<address hex> <size hex> <source>` per line,
for patch-written code reached only through a pointer (e.g. a vtable slot redirected into a code
cave). XenonRecomp makes functions at `.pdata` entries, branch targets and the code pointers of
`lwzx`/`mtctr`/`bctr` dispatch tables (see `tools/AGENTS.md`), not at pointers stored in vtables or
other data, so without an entry `PPC_CALL_INDIRECT_FUNC` resolves such a pointer to null. The entries are inserted at the top of the
generated `functions` array.

And `private/switch_tables.txt`: `<base hex> drop <patched by>` for a `config/switch_table.toml`
entry whose dispatch or jump table the patches rewrote, and `<base hex> r<N> <label>,... <written by>`
for a jump table the patches write. XenonRecomp then reads a generated `switch_table.toml` in the
build directory instead of the template. A stale entry turns the patch's new code into a `switch`
over the vanilla labels: the gem drain `sub_8223F138`, rewritten by the Physics mod's
`RestoreSonicActionGauge.mlua`, always hit
`__builtin_unreachable`, so the gauge never drained.

## Directory map

- `config/Marathon.toml.in` — XenonRecomp settings: input/output paths, register localisation options, special function addresses (`longjmp`, `setjmp`, rest/save GPR/FPR/VMX helpers), extra function list, and all `[[midasm_hook]]` entries (hook name, address, registers, optional jump targets). Hook names correspond to C++ functions in `MarathonRecomp/patches/` and `MarathonRecomp/`.
- `config/generate_recompiler_config.cmake` — turns `Marathon.toml.in` into `Marathon.toml` in the build directory (path substitution, dropping the hooks listed in `private/midasm_hooks.txt`, adding the functions listed in `private/extra_functions.txt`) and writes the build-dir `switch_table.toml` (template with `private/switch_tables.txt` applied).
- `config/switch_table.toml` — jump tables only (`[[switch]]`); mid-asm hooks are in `Marathon.toml.in`.
- `shader/shader_cache.h` — interface shared with generated `shader_cache.cpp`.

## Notes

- Do not edit generated output; change the templates/config or the tools instead.
- Adding a mid-asm hook means editing `config/Marathon.toml.in` and implementing the named function in the host app.
- XenonRecomp does not rewrite a `ppc_recomp.*.cpp` whose content is unchanged, and the ninja rule has `restat = 1`, so "ninja: no work to do" after a config change that changed no output is normal. To rerun it by hand: `cd <build>/MarathonRecompLib && <build>/tools/XenonRecomp/XenonRecomp/XenonRecomp Marathon.toml <repo>/tools/XenonRecomp/XenonUtils/ppc_context.h`.
- Image layout is in generated `ppc_config.h`: image `0x82000000`, size `0xD98000`; code `0x82160000`–`0x82B0ABB8`.
- In generated code every register is a `ctx` field shared across calls (`*_as_local` all false), so a non-volatile register that changes across a `bl` was clobbered by the callee or something it called; check those before the caller.
