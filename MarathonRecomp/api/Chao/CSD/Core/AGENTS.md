# api/Chao/CSD/Core

Mapped CSD core primitives used by the game's UI/character scene data:

- `csdBase.h`, `csdRCObject.h`, `csdPlatform.h`, `csdMemoryAlloc.h`, `csdReadFile.h`, `csdTexList.h`, `csdColor.h`, `csdVector.h`, `csdVertex.h`.

These are building blocks for `api/Chao/CSD/Manager/`; UI patches inspect CSD trees to apply aspect-ratio and alignment modifiers.

`RCObject` reference counting (`csdRCObject.h`): release is `sub_825C7328` (decrements +0x08; at zero calls `sub_825C7100(+0x10, +0x04, +0x0C)`, clears +0x0C, then vtable `fpDestroy(rc, 1)`). Holders are a single `RCObject*`; `sub_8249FE20(dst, src)` assigns one (releases the old, adds a reference to the new). Game getters that fill a holder, such as `sub_825CEB58` (get-or-create scene), leave it owning a reference the caller must drop with `sub_825C7328`.
