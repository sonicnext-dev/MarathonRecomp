# api/Chao/CSD/Manager

Mapped CSD scene-graph/animation manager types:

- `csdmProject.h`, `csdmScene.h`, `csdmNode.h`, `csdmNodeObserver.h`, `csdmSceneObserver.h`, `csdmObserverBase.h`, `csdmSubjectBase.h`, `csdmResourceBase.h`, `csdmMotionPalette.h`, `csdmMotionPattern.h`.

The CSD project/node structures are traversed by `patches/aspect_ratio_patches.cpp` and `patches/csd_modifier_manager.cpp` to position UI elements for arbitrary aspect ratios, and driven from Lua by `patches/khronos_lua.cpp` (game helpers listed above `FindCsdScene`).

Scene lookup trap: `CProject::m_Scenes` (+0x10) is keyed by `xpointer<const char>`. The guest tree is ordered by string contents, but `stdx::map`'s default `std::less` compares the keys as host pointers, so a lookup through it misses. Walk the tree by string compare instead (`FindCsdScene` in `khronos_lua.cpp`; node layout in `api/stdx/AGENTS.md`).

`CNode::m_pMotionPattern` offset is in doubt: `csdmNode.h` asserts 0x50 (used by `hid/event/loading_led_event.h:59`), but the game's set-pattern-index `sub_825CED98` and set-text `sub_825CF700` both read the node's pattern at +0x2C, and `khronos_lua.cpp` uses 0x2C. Check against a live node before relying on either.

Manager globals (BSS block from 0x82D3B72C): 0x82D3B744 / 0x82D3B748 are two 24-byte allocations, 0x82D3B74C the node container (16 bytes, `Guest_New`). Init `sub_825C72D8` -> `sub_825C9280`; shutdown `sub_825C72D0` -> `sub_825C7300` -> `sub_825C8C58`, which frees the container and zeroes 0x82D3B74C. Both are called from `sub_82631DD0` / `sub_82631AB0`, which the `DocMarathonState` ctor/dtor path calls (0x825EBF0C, 0x825E9948). `sub_825C9338` passes the container to `sub_825C8BE8`, which reads `[container+8]`: a fault at guest address 8 there means the manager was already shut down (e.g. a thread still running during exit).
