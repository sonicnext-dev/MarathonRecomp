# toolchains

- `linux-clang.cmake` — CMake toolchain file selecting Clang/Clang++ and LLD for Linux builds. Used by the `linux-*` CMake presets in `CMakePresets.json`.

No other platform toolchains are defined; Windows relies on MSVC/Clang-cl via Visual Studio, macOS on Xcode's toolchain.
