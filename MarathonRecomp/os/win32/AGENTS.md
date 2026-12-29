# os/win32

Windows implementations of `os/*` APIs (selected when `WIN32` is true).

- `registry_win32.inl` — real registry backend under `HKCU\Software\MarathonRecomp` (`RegOpenKeyExW`/`RegSetValueExW` etc.).
- `logger_win32.cpp` — console/file logging.
- `process_win32.cpp` — executable path (`GetModuleFileNameW`), working directory, `CreateProcessW` restart, console allocation.
- `media_win32.cpp` — detects external media playback via Windows media session APIs.
- `user_win32.cpp` — dark theme via registry (`AppsUseLightTheme`).
- `version_win32.cpp` — OS version via `ntdll!RtlGetVersion`.
- `locale_win32.cpp` — Shift-JIS → UTF-8 via `MultiByteToWideChar`.

Windows builds also enable D3D12 (`MARATHON_RECOMP_D3D12`), requiring `D3D12/D3D12Core.dll`, `dxcompiler.dll`, `dxil.dll` next to the executable (checked in `main.cpp`).
