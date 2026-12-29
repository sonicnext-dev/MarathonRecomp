# tools/file_to_c

Embed binary files as C arrays.

CLI: `file_to_c [input file] [array name] [compression type] [output C file] [output C header]`. Compression is `none` or `zstd`; generates `const uint8_t <array>[]` and a `<...>_uncompressed_size` companion. Derived from RT64's MIT-licensed tool.

Invoked from the `BIN2C` CMake helper in `MarathonRecomp/CMakeLists.txt` for resources and built-in assets. Links zstd.
