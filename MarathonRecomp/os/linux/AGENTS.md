# os/linux

Linux implementations of `os/*` APIs (selected when `CMAKE_SYSTEM_NAME` matches Linux in `MarathonRecomp/CMakeLists.txt`).

- `logger_linux.cpp` — coloured console logging.
- `process_linux.cpp` — `/proc/self/exe` path resolution, working directory, process spawning (`posix_spawn`/fork+exec), console handling.
- `media_linux.cpp` — queries MPRIS2 over D-Bus (`gio`) to detect external media playback.
- `user_linux.cpp` — dark-theme detection stub (always returns `false`).
- `version_linux.cpp` — unimplemented (`assert(false)`).
- `locale_linux.cpp` — Shift-JIS → UTF-8 conversion.
- `registry_linux.inl` — registry backend stubs (returns false; TODO, not implemented).

Note `registry_linux.inl` is currently a no-op TODO: `os::registry::Init` returns false and reads/writes fail.
