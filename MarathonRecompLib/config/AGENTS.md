# MarathonRecompLib/config

Recompiler configuration inputs.

- `Marathon.toml.in` — template for XenonRecomp's config (`Marathon.toml`, generated into the build dir with relative paths). Sets input XEX (`private/default.xex`), output directory (`generated/ppc`), switch table path, codegen options (`skip_lr`, `skip_msr`, `*_as_local`), helper-function addresses (`restgprlr_14`, `savegprlr_14`, `restfpr_14`, `restvmx_64`, `longjmp`, `setjmp`), and an explicit `functions` list of extra addresses to recompile (e.g. `SpkHeap` allocator).
- `generate_recompiler_config.cmake` — writes `Marathon.toml` from the template: substitutes paths, drops hooks listed in `private/midasm_hooks.txt`, and inserts the entries of `private/extra_functions.txt` right after `functions = [`. Also writes `switch_table.toml` into the build dir: this template minus the `[[switch]]` bases `private/switch_tables.txt` marks `drop`, plus the tables it lists (format in `../AGENTS.md`); `Marathon.toml` points at that copy.
- `switch_table.toml` — switch/jump-table tables and `[[midasm_hook]]` definitions. Each hook has `name`, `address`, `registers`, optional `jump_address`, `jump_address_on_true/false`, `after_instruction`. Hook names map to C++ functions in `MarathonRecomp` (mostly `patches/`).

Do not edit generated `Marathon.toml`; edit the `.in` template or `switch_table.toml`. Adding a hook requires a matching C++ implementation, otherwise recompiled code will fail to link.
