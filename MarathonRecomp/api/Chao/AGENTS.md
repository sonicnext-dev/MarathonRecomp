# api/Chao

Mapped **CSD** (character/scene data) rendering structures, named after the Chao CSD library:

- `CSD/Core/` — base objects and primitives: `csdBase`, `csdColor`, `csdMemoryAlloc`, `csdPlatform`, `csdRCObject`, `csdReadFile`, `csdTexList`, `csdVector`, `csdVertex`.
- `CSD/Manager/` — scene graph/animation management: `csdmMotionPalette`, `csdmMotionPattern`, `csdmNode`, `csdmNodeObserver`, `csdmObserverBase`, `csdmProject`, `csdmResourceBase` (plus additional manager types).

The game uses these CSD structures for UI nodes; `patches/aspect_ratio_patches.cpp` and `patches/csd_modifier*` inspect them to apply aspect-ratio/alignment modifiers.
