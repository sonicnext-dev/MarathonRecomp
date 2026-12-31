# MarathonRecompLib/config

Recompiler configuration inputs.

- `Marathon.toml.in` — template for XenonRecomp's config (`Marathon.toml`, generated into the build dir with relative paths). Sets input XEX (`private/default.xex`), output directory (`generated/ppc`), switch table path, codegen options (`skip_lr`, `skip_msr`, `*_as_local`), helper-function addresses (`rest/save` `gprlr_14`, `fpr_14`, `vmx_14`, `vmx_64`, `longjmp`, `setjmp`), an explicit `functions` list of extra addresses to recompile (e.g. `SpkHeap` allocator), and every `[[midasm_hook]]`. Each hook has `name`, `address`, `registers`, optional `jump_address`, `jump_address_on_true/false`, `after_instruction`. Hook names map to C++ functions in `MarathonRecomp` (mostly `patches/`).
  All `*_as_local` options are false, so every register lives in `ctx` across calls. Patched code that reads its caller's registers depends on this (the gauge patch at `0x8223F040` starts with `addi r20,r20,-32` and reads `r31`); setting any of them to true breaks it.
- `generate_recompiler_config.cmake` — writes `Marathon.toml` from the template: substitutes paths, drops hooks listed in `private/midasm_hooks.txt`, and inserts the entries of `private/extra_functions.txt` right after `functions = [`. Also writes `switch_table.toml` into the build dir: this template minus the `[[switch]]` bases `private/switch_tables.txt` marks `drop`, plus the tables it lists (format in `../AGENTS.md`); `Marathon.toml` points at that copy.
  It walks lines with `string(FIND)`/`SUBSTRING` on purpose: `string(REPLACE "\n" ";")` plus `foreach IN LISTS` joins lines inside `[`…`]` (e.g. after `functions = [`) and drops blank lines.
- `switch_table.toml` — jump tables only: `[[switch]]` entries with `base`, `r`, `default`, `labels`. XenonAnalyse output plus manual tables.

Do not edit generated `Marathon.toml`; edit the `.in` template (hooks, functions) or `switch_table.toml` (jump tables). Adding a hook requires a matching C++ implementation, otherwise recompiled code will fail to link.
