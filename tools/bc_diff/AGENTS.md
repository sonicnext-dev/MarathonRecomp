# tools/bc_diff

Generates a block-compression diff table between an "old" and "new" directory of same-sized textures/BC files.

- `bc_diff.cpp` — CLI: `bc_diff [old directory] [new directory] [destination file]`. Compares files in 8-byte BC blocks (`BC_STRIDE = 8`), records changed byte runs as `BlockCompressionDiffPatch` entries keyed by file hash (`BlockCompressionDiffPatchHeader` + `BlockCompressionDiffPatchEntry`), and writes a binary patch file.
- `bc_diff.h` — shared structs; also included by the host app (`gpu/texture_loader.cpp`, `#include <bc_diff.h>`).

The produced binary (e.g. `res/bc_diff/button_bc_diff.bin`) is embedded via `BIN2C` and applied at runtime to replace a small number of block-compressed texture blocks without shipping full textures. Links `xxHash`.
