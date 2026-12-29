# tools/fshasher

Generates file-hash tables for the installer.

CLI: `fshasher --directory <directory1 directory2 ...> --source <source file> --header <header file> --variable <variable name>` (argument parsing in `plainargs.h`). Walks the directories, hashes file names/contents with xxHash, and writes C++ arrays consumed by `install/hashes/*`.

Usage example: regenerate the hash tables in `MarathonRecomp/install/hashes/` when the game file manifest changes.
