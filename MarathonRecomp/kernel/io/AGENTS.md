# kernel/io

Guest file system emulation.

- `file_system.{h,cpp}` — translation of guest (Xbox 360) file paths to host paths/content roots, path normalisation and case-insensitive lookup, file handles, directory enumeration, and hooks for guest `Nt*` file APIs. Also integrates `ModLoader` path resolution/include directories. `BuildPathCache`, `XamRootCreate`/`XamGetRootPath` (declared in `kernel/xam.h`) are implemented here.

Guest paths use drive/root prefixes (e.g. `game:`, `D:`, `save:`); content roots are registered through XAM (`XamRegisterContent`) at startup in `main.cpp` (`KiSystemStartup`).

Mods are active: `FileSystem::ResolvePath(path, true)` returns `ModLoader::ResolvePath(path)` when a mod supplies the file, so every guest file open sees modded files first. `FindHandle` adds the mod include directories (highest priority first) ahead of the vanilla directory, so directory listings include modded files.

Both `ResolvePath` and `FindHandle` split the path with `SplitGuestPath` (`mod/mod_loader.h`), which accepts `game:\\file`, `game:/file` and `game://file` and normalises the relative part (forward slashes, no leading/duplicate/trailing separators). The guest CRT produces the slash forms for paths the game builds with `'/'` — e.g. Lua's `dofile("game://khronos_config.lua")` in the Legacy of Solaris scripts — and those used to fall through to a literal `game:/...` host path and fail with `No such file or directory`.
