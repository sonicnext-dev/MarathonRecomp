# mod

Mod loading and path redirection. Active: `ModLoader::Init()` runs in `main.cpp` before `KiSystemStartup()`.

- `mod_loader.{h,cpp}` — two independent sources of mods, both appended to `g_mods`:
  - **ModsDb** (`InitModsDb`): reads `cpkredir.ini` (user path, then game path) and its `ModsDbIni` file, registering active UMM (`[Details]`/`[Filesystem]`) and HMM (`[Main]` `IncludeDirN`) mods, optional save-file redirection (`s_saveFilePath`), console log type (`s_isLogTypeConsole`), and hidden `[Codes]` config flags.
  - **Portable mods** (`InitPortableMods`): reads `<user>/mods` (falling back to `<game>/mods`). Load order comes from `mods.txt` (one directory name per line, later entries take priority) or, without it, alphabetically sorted subdirectories. Each subdirectory must contain a `mod.ini` (`[Details]` `Title`, `[Filesystem]` `Merge`); its files mirror the game layout and are already merged by the port tooling, so `ModType::Portable` mods always override the vanilla file.
- `ResolvePath(path)` — splits a guest path with `SplitGuestPath` (`mod_loader.h`; accepts `game:\file`, `game:/file` and `game://file`, normalising the relative part), handles `save:`, then searches mods in **reverse load order** (last mod wins) and returns the first mod file that exists; an empty path means "use the vanilla file". Results are cached per thread in a hash map keyed by `XXH3_64bits`. UMM mods with `Merge` skip `.arc`/`.arl` paths unless they are in `Read-only`.
- `GetIncludeDirectories(modIndex)` — include directories of mods, highest priority first (`modIndex == 0` is the highest). Used by `kernel/io/file_system.cpp` for directory enumeration (`FindHandle`), which lets modded files show up in listings and take priority over vanilla.
- `ApplyExecutablePatches(imageBase)` — consumes `<mods dir>/executable_patches.txt`, one patch per line: `<image offset, hex> <bytes, hex> [source]`. Offsets are image-relative (virtual address − image base, i.e. `0x82000000` for Sonic '06); each payload is `memcpy`'d to `g_memory.Translate(imageBase + offset)`. Called from `main.cpp` right after `LdrLoadModule`. Data patches take effect immediately; patches to code only take effect when the executable was recompiled from a patched image (`MarathonRecompLib/private/default.xex`, produced by `LoS-Port/tools/port.py`).
- `ini_file.h` / `ini_file.inl` — small INI parser used for mod configuration.
- `GetModCount()` / `IsModLoaded(title)` — the loaded mod list, queried by `[Details]` `Title`. Patches use it to enable a mod-specific fix only when the mod is present (`patches/point_light_patches.cpp`).

Notes:

- `kernel/io/file_system.cpp` calls `ModLoader::ResolvePath` (on `FileSystem::ResolvePath(path, true)`) and `ModLoader::GetIncludeDirectories` (in `FindHandle`), so mod files override the vanilla game directory for every guest file open.
- Mod directories are `<user>/mods/<NN Name>/` with a `mod.ini` at the root and the game layout underneath (`xenon/archives/…`, `win32/archives/…`), plus `mods.txt` and `executable_patches.txt` beside the mod folders. Nothing in a mod directory is committed to this repository (no game assets).
- There is a standalone test harness for this file outside the repo (stubbed MarathonRecomp headers, builds `mod_loader.cpp` with host `g++`); keep `mod_loader.h` self-contained (it includes its own standard headers) so it compiles without the PCH.
