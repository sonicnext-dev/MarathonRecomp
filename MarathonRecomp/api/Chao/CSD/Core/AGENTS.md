# api/Chao/CSD/Core

Mapped CSD core primitives used by the game's UI/character scene data:

- `csdBase.h`, `csdRCObject.h`, `csdPlatform.h`, `csdMemoryAlloc.h`, `csdReadFile.h`, `csdTexList.h`, `csdColor.h`, `csdVector.h`, `csdVertex.h`.

These are building blocks for `api/Chao/CSD/Manager/`; UI patches inspect CSD trees to apply aspect-ratio and alignment modifiers.
