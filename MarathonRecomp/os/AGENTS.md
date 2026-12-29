# os

Platform abstraction layer: headers declare cross-platform APIs; `win32/`, `linux/`, and `macos/` provide implementations selected in `MarathonRecomp/CMakeLists.txt`.

- `logger.h` — `LOG*` / `LOGF*` macros (`os::logger::Log`, level + function name) used everywhere.
- `process.h` — executable path/root, working directory, starting child processes (used by `AppMarathonRecomp::Restart`), console show/hide.
- `registry.h` — small key/value store backing game "registry" settings; implementation in `registry_<platform>.inl` (Windows Registry vs. file-backed on Linux/macOS).
- `user.h` — `IsDarkTheme()` (used for UI theme detection).
- `media.h` — `IsExternalMediaPlaying()` (suppresses/adjusts audio when other media plays).
- `version.h` — OS version query (used for compatibility checks).
- `locale.h` — codepage conversion (Shift-JIS → UTF-8 for game text/names).

Conventions: keep headers platform-neutral, prefer pimpl/local static state in the platform `.cpp`, and add new platform implementations to all three backends plus the CMake source list.
