# tools/x_decompress

Decompresses Xbox 360 XMemCompress (`XCompress`) LZX blocks.

CLI: `x_decompress [input file path] [output file path]`. Recognises the Xbox 360 compressed stream framing and decompresses via bundled libmspack's LZX decoder (`../XenonRecomp/thirdparty/libmspack`).

Development utility for inspecting game archives; not part of the runtime build pipeline.
