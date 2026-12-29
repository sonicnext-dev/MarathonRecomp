# install

Game and DLC installation/validation from user-supplied Xbox 360 game containers.

- `installer.{h,cpp}` — `Installer`: detects game/DLC sources (`checkGameInstall`, `checkDLCInstall`, `findDLC`), parses sources into virtual filesystems, verifies existing installs (`checkInstallIntegrity`, `checkFiles`), copies files with hash validation, rolls back on failure. Defines `Journal` (progress, created files/dirs, result) and `DLC` enum (episode/mission packs).
- `virtual_file_system.h` — abstract VFS (`load`, `getSize`, `exists`, `getName`).
- `directory_file_system.h` — VFS over a plain directory (user-selected extracted files).
- `iso_file_system.{h,cpp}` — VFS over an ISO/GDF image (retail disc dumps).
- `xcontent_file_system.{h,cpp}` — VFS over Xbox 360 XContent containers (HDD/USB dumps, STFS/FATX data).
- `update_checker.{h,cpp}` — periodic GitHub/HTTP update check (libcurl), exposes `initialize/start/check/visitWebsite`.
- `hashes/` — generated XXH3-64 (`uint64_t`) content-hash tables for the base game and each DLC (`game.*`, `episode_*.h`, `mission_*.h`), mapping file names to accepted hashes. These are hashes only, not game data.

Notes:

- The installer only accepts unmodified original files; region and title-update mismatches fail hash validation.
- `main.cpp` runs the installer wizard when `Installer::checkGameInstall` returns false or `--install`/`--install-dlc` is passed; `app.cpp` handles integrity errors from the game (`CheckIntegrity`).
- `install/directory_file_system.h` has no `.cpp`; it is header-only.
