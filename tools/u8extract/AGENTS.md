# tools/u8extract

Extracts Nintendo/“U8” archives (magic `0x55AA382D`) such as `shader.arc` and `shader_lt.arc`.

CLI: `u8extract <archive.arc> <output_directory>`. Parses the archive tree, decompresses entries (zlib) and writes files preserving directory structure.

Used by the `MarathonRecompLib` build to unpack shader archives before XenosRecomp converts them.
