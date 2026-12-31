# flatpak

Flatpak packaging for the Linux build.

- `io.github.sonicnext_dev.marathonrecomp.json` — Flatpak manifest; builds CMake with `MARATHON_RECOMP_FLATPAK=ON`. Flatpak builds are restricted to the data directory under `~/.var/app/io.github.sonicnext_dev.marathonrecomp/`.
- `io.github.sonicnext_dev.marathonrecomp.desktop`, `.metainfo.xml` — desktop entry and AppStream metadata.
- `io.github.lost_legacy_team.SonicLegacyOfSolaris.json`, `.desktop`, `.metainfo.xml` — the **Legacy of Solaris** port: a separate application (own ID, own name "Sonic Legacy of Solaris", own user data dir) built from the same tree. Its `cmake --preset` line adds `-DMARATHON_RECOMP_SAVE_DIRECTORY=save-los` and `-DMARATHON_RECOMP_GAME_DIRECTORY=.var/app/io.github.sonicnext_dev.marathonrecomp/data/MarathonRecomp`, so config, `mods/` and saves stay in `~/.var/app/io.github.lost_legacy_team.SonicLegacyOfSolaris/config/MarathonRecomp/` while the game installation (`game/`, `decrypted/`, `dlc/`) is the one MarathonRecomp's Flatpak already manages. `finish-args` repeats `--filesystem=host` from the vanilla manifest **and** adds `--filesystem=~/.var/app/io.github.sonicnext_dev.marathonrecomp/data`: Flatpak never shares another app's `~/.var/app` directory, not even with `host`.
- `README.md` — `flatpak-builder` commands to build, install and bundle.

`MARATHON_RECOMP_FLATPAK` is only used in `MarathonRecomp/CMakeLists.txt`: it skips the objcopy debug split and defines `GAME_INSTALL_DIRECTORY="/var/data"`, which `user/paths.h` uses only for portable and non-Linux builds. No source checks the define itself.

## Building and debugging the Legacy of Solaris Flatpak

- Build inside a toolbox with a user installation (`flatpak remote-add --user --if-not-exists flathub https://dl.flathub.org/repo/flathub.flatpakrepo` once):
  `flatpak-builder --force-clean --user --install-deps-from=flathub --disable-rofiles-fuse --ccache --repo=<dir>/repo --state-dir=<dir>/state --install <dir>/builddir flatpak/io.github.lost_legacy_team.SonicLegacyOfSolaris.json`
  The `dir` source is copied whole, so every source change rebuilds the module from scratch; the manifest's ccache launcher only helps with `--ccache` and a `--state-dir` kept between builds, and `ppc_recomp.*.cpp` always miss after the input XEX changes. To check the installed binary has a change: `strings ~/.local/share/flatpak/app/io.github.lost_legacy_team.SonicLegacyOfSolaris/current/active/files/bin/MarathonRecomp | grep '<new log text>'`.
- Binaries built in a Fedora 44 toolbox need `GLIBC_2.43`; the 25.08 runtime has 2.42, so they cannot be dropped into the Flatpak. Build through `flatpak-builder`.
- `mods/` inside the sandbox is a copy, not a link: `rsync -a --delete LoS-Port/out/mods/ ~/.var/app/io.github.lost_legacy_team.SonicLegacyOfSolaris/config/MarathonRecomp/mods/`. The `Date` in `flatpak info` is UTC.
- gdb: `flatpak run --allow=devel --runtime=org.freedesktop.Sdk/x86_64/25.08 --command=gdb io.github.lost_legacy_team.SonicLegacyOfSolaris /app/bin/MarathonRecomp`. Symbols are in the `.Debug` extension: `~/.local/share/flatpak/runtime/io.github.lost_legacy_team.SonicLegacyOfSolaris.Debug/x86_64/master/active/files/bin/MarathonRecomp.debug`. Crashes outside gdb land in `coredumpctl`; exit 139 is SIGSEGV, 124 is a `timeout` kill.
- The Legacy of Solaris `.desktop` has no `MimeType=` line (the vanilla one registers `x-scheme-handler/marathonrecomp`).
