# res

Embedded and build-time resources for the host app.

- `credits.h` — credits data used by the UI.
- `csd_modifiers.json` — built-in CSD (UI node) aspect-ratio modifier definitions loaded by `CsdModifierManager`; also embedded with `BIN2C`.
- `version.h.template` / `version.cpp.template` — templates filled by CMake (`version.cmake`) to generate version constants.
- `version.txt` — version string source.
- `win32/res.rc.template` — Windows resource script template (icons/version info).
- `macos/MacOSXBundleInfo.plist.in` — macOS bundle Info.plist template.
- `macos/game_icon.icns` — macOS app icon.
- `.gitignore` — excludes generated/private resource files.

Large shared art assets (fonts, textures, installer images, `bc_diff` patches, installer music) come from the `MarathonRecompResources` submodule at `RESOURCES_SOURCE_PATH` (`../MarathonRecompResources` relative to the project) and are embedded with `BIN2C` in `MarathonRecomp/CMakeLists.txt`; they are not stored in this repository.
