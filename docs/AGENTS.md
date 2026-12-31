# docs

User-facing documentation:

- `BUILDING.md` — prerequisites and build steps for Windows (Visual Studio), Linux (CMake presets), and macOS (Xcode). Lists the three game files that must be copied to `MarathonRecompLib/private/`.
- `DUMPING-en.md` — dumping game files from an Xbox 360 hard drive (transfer cable).
- `DUMPING-USB-en.md` — dumping to/from USB storage.
- `DUMPING-OMNIDRIVE-en.md` — dumping a retail disc with OmniDrive.
- `khronos_lua.md` — developer note on the native Khronos Lua API substitute (`patches/khronos_lua.cpp`): host primitives, the Lua 5.0 bootstrap object model, and what is still missing. Added for the Legacy of Solaris port.

Apart from `khronos_lua.md`, these are end-user guides, not developer docs. Technical build facts live in the root `AGENTS.md` and `MarathonRecomp/AGENTS.md`. Keep asset-acquisition instructions legal and generic; never add copyrighted material.
