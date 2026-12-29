# mod

Mod loading and path redirection scaffolding, currently inactive in normal builds (`ModLoader::Init()` is commented out in `main.cpp`).

- `mod_loader.{h,cpp}` — reads `cpkredir.ini` (user path or game path) and a ModsDb INI (`CPKREDIR`/`Main`/`Mods` sections), registers active mod include directories, resolves redirected file paths (`ResolvePath`), and optionally redirects the save file (`s_saveFilePath`, `SYS-DATA` under `mlsave`/configured fallback).
- `ini_file.h` / `ini_file.inl` — small INI parser used for mod configuration.

Notes:

- `kernel/io/file_system.cpp` calls `ModLoader::ResolvePath` and `ModLoader::GetIncludeDirectories`, so filesystem hooks exist even when no mods are loaded.
- If enabling the loader, uncomment `ModLoader::Init()` in `main.cpp` and verify save-path fallback behaviour.
