# flatpak

Flatpak packaging for the Linux build.

- `io.github.sonicnext_dev.marathonrecomp.json` — Flatpak manifest; builds CMake with `MARATHON_RECOMP_FLATPAK=ON`. Flatpak builds are restricted to the data directory under `~/.var/app/io.github.sonicnext_dev.marathonrecomp/`.
- `io.github.sonicnext_dev.marathonrecomp.desktop`, `.metainfo.xml` — desktop entry and AppStream metadata.
- `README.md` — `flatpak-builder` commands to build, install and bundle.

The `MARATHON_RECOMP_FLATPAK` define is consumed in `MarathonRecomp/CMakeLists.txt` and `MarathonRecomp/user/paths.cpp`.
