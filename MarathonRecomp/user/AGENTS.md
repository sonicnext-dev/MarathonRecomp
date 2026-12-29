# user

User data: configuration, paths, registry and achievements.

- `config.h` / `config_def.h` — strongly typed config system. `config_def.h` declares every option with `CONFIG_DEFINE*` macros (section, type, name, default, requires-restart); options have callbacks (`Callback`, `LockCallback`, `ApplyCallback`), enum templates, localised names/descriptions, hidden/restart flags. Enums: `EVoiceLanguage`, `ECameraRotationMode`, `EControllerIcons`, `EGraphicsAPI`, `EAspectRatio`, `EAntiAliasing`, `EShadowResolution`, `EReflectionResolution`, `ERadialBlur`, etc.
- `config.cpp` — `Config::Load`/`Save` (`config.toml` via toml++), enum string templates, keyboard/mouse binding key tables, callback wiring, `GetPreferredControllerIcons`.
- `paths.{h,cpp}` — resolves user/game paths: `GetUserPath` (config dir), `GetGamePath` (install location; per-OS, XDG data dir on Linux, user dir on macOS), `GetSavePath`/`GetSaveFilePath`, and the case-insensitive `g_pathCache` (`BuildPathCache`/`FindInPathCache`); honours `portable.txt` and `MARATHON_RECOMP_FLATPAK`. Save data lives in `<user>/<SAVE_DIRECTORY>` (`SAVE_DIRECTORY` comes from the CMake cache variable `MARATHON_RECOMP_SAVE_DIRECTORY`, default `save-los` in this tree because it recompiles the Legacy of Solaris patched executable; `save` is the unmodified game's directory). A ModsDb/UMM/HMM mod or `cpkredir.ini` can still redirect it through `ModLoader::s_saveFilePath`. `GetGamePath()` returns `<user>`'s `$HOME/<GAME_DIRECTORY_RELATIVE_HOME>` instead of the XDG data dir when `GAME_DIRECTORY_RELATIVE_HOME` is non-empty (`MARATHON_RECOMP_GAME_DIRECTORY`, e.g. `.var/app/io.github.sonicnext_dev.marathonrecomp/data/MarathonRecomp` in the Legacy of Solaris Flatpak manifest, which shares MarathonRecomp's game installation); `$HOME` is the real home inside a Flatpak sandbox, only the XDG dirs are remapped.
- `registry.{h,cpp}` — `Registry::Save()` writes the host executable path into the OS registry store (`os/registry.h`).
- `achievement_manager.{h,cpp}`, `achievement_data.{h,cpp}` — achievement binary save (`ACH_FILENAME`) load/validate (`EAchBinStatus`: signature/version/checksum checks), unlock state and timestamps (`AchievementManager::Unlock*`).

Notes:

- Add a new user-facing option by adding a `CONFIG_DEFINE*` entry in `config_def.h` (and its localised strings), then reading `Config::YourOption` (implicit conversion to `T`).
- `Config::Load()` is called early in `main()`; `Config::Save()` on exit and after applying options.
- Paths differ per OS and Flatpak; avoid hardcoding directories.
