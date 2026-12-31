# os/linux

Linux implementations of `os/*` APIs (selected when `CMAKE_SYSTEM_NAME` matches Linux in `MarathonRecomp/CMakeLists.txt`).

- `logger_linux.cpp` — plain `fmt::println` to stdout (no colour, no log file, level ignored). Redirected to a file, stdout is block-buffered, so after a crash or kill the log stops well before the last event. Run under `stdbuf -oL -eL` (or `script -q -e -c '…' log`) when the tail matters. A log ending in `[*] Exiting...` followed by config saving and `XamLoaderLaunchTitle` stub lines is a normal quit.
- `process_linux.cpp` — `/proc/self/exe` path resolution, working directory, process spawning (`posix_spawn`/fork+exec), console handling.
- `media_linux.cpp` — queries MPRIS2 over D-Bus (`gio`) to detect external media playback.
- `user_linux.cpp` — dark-theme detection stub (always returns `false`).
- `version_linux.cpp` — unimplemented (`assert(false)`).
- `locale_linux.cpp` — Shift-JIS → UTF-8 conversion.
- `registry_linux.inl` — registry backend stubs (returns false; TODO, not implemented).

Note `registry_linux.inl` is currently a no-op TODO: `os::registry::Init` returns false and reads/writes fail.
