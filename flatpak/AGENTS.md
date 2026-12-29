# flatpak

Flatpak packaging for the Linux build.

- `io.github.sonicnext_dev.marathonrecomp.json` — Flatpak manifest; builds CMake with `MARATHON_RECOMP_FLATPAK=ON`. Flatpak builds are restricted to the data directory under `~/.var/app/io.github.sonicnext_dev.marathonrecomp/`.
- `io.github.sonicnext_dev.marathonrecomp.desktop`, `.metainfo.xml` — desktop entry and AppStream metadata.
- `io.github.lost_legacy_team.SonicLegacyOfSolaris.json`, `.desktop`, `.metainfo.xml` — the **Legacy of Solaris** port: a separate application (own ID, own name "Sonic Legacy of Solaris", own user data dir) built from the same tree. Its `cmake --preset` line adds `-DMARATHON_RECOMP_SAVE_DIRECTORY=save-los` and `-DMARATHON_RECOMP_GAME_DIRECTORY=.var/app/io.github.sonicnext_dev.marathonrecomp/data/MarathonRecomp`, so config, `mods/` and saves stay in `~/.var/app/io.github.lost_legacy_team.SonicLegacyOfSolaris/config/MarathonRecomp/` while the game installation (`game/`, `decrypted/`, `dlc/`) is the one MarathonRecomp's Flatpak already manages. `finish-args` repeats `--filesystem=host` from the vanilla manifest **and** adds `--filesystem=~/.var/app/io.github.sonicnext_dev.marathonrecomp/data`: Flatpak never shares another app's `~/.var/app` directory, not even with `host`.
- `README.md` — `flatpak-builder` commands to build, install and bundle.

The `MARATHON_RECOMP_FLATPAK` define is consumed in `MarathonRecomp/CMakeLists.txt` and `MarathonRecomp/user/paths.cpp`.
