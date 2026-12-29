# tools/xexshaderextract

Extracts embedded Xenos shader bytecode from a `default.xex`.

CLI: `xexshaderextract <default.xex> <output_directory>`. Uses a hardcoded table (`ShaderAddresses`, e.g. `movie_vs.fxo`) specific to Sonic '06 to locate shader headers in the XEX, reads the payloads and writes `*.fxo` files.

Called by the `MarathonRecompLib` build before XenosRecomp; links `XenonUtils` (from the XenonRecomp submodule). Addresses may need updating if targeting a different game build.
