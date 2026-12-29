# install/hashes

Generated hash tables used to validate user-provided game files during installation and integrity checks. They contain hashes and file names only, not game data.

- `game.{h,cpp}` — base game files (largest table).
- `episode_sonic.{h,cpp}`, `episode_shadow.{h,cpp}`, `episode_silver.{h,cpp}`, `episode_amigo.{h,cpp}` — episode DLC packs.
- `mission_sonic.{h,cpp}`, `mission_shadow.{h,cpp}`, `mission_silver.{h,cpp}` — mission DLC packs.

Each module exposes `const std::pair<const char*, uint32_t>` file lists (`FilePair`: path + number of accepted hashes) and `uint64_t` XXH3-64 hash arrays consumed by `Installer::checkFiles` / `copyFiles` (compared with `XXH3_64bits`). Regenerate with `tools/fshasher` when file sets/versions change; do not edit by hand.
