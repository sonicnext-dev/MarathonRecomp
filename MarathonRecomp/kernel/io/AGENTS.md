# kernel/io

Guest file system emulation.

- `file_system.{h,cpp}` — translation of guest (Xbox 360) file paths to host paths/content roots, path normalisation and case-insensitive lookup, file handles, directory enumeration, and hooks for guest `Nt*` file APIs. Also integrates `ModLoader` path resolution/include directories. `BuildPathCache`, `XamRootCreate`/`XamGetRootPath` (declared in `kernel/xam.h`) are implemented here.

Guest paths use drive/root prefixes (e.g. `game:`, `D:`, `save:`); content roots are registered through XAM (`XamRegisterContent`) at startup in `main.cpp` (`KiSystemStartup`).

Mods are active: `FileSystem::ResolvePath(path, true)` returns `ModLoader::ResolvePath(path)` when a mod supplies the file, so every guest file open sees modded files first. `FindHandle` adds the mod include directories (highest priority first) ahead of the vanilla directory, so directory listings include modded files.
