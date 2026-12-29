# os/macos

macOS implementations of `os/*` APIs (selected when `APPLE` is set).

- `logger_macos.cpp`, `process_macos.cpp`, `media_macos.cpp`, `locale_macos.cpp` — platform implementations.
- `user_macos.cpp` — dark-theme stub (always `false`); `version_macos.cpp` — unimplemented (`assert(false)`).
- `registry_macos.inl` — registry backend stubs (returns false; not implemented).

macOS additionally requires the Metal backend (`MARATHON_RECOMP_METAL`) and the AVFoundation audio driver (`apu/driver/avfoundation_driver.mm`).
