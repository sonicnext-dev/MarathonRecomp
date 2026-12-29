# api/Chao/CSD/Manager

Mapped CSD scene-graph/animation manager types:

- `csdmProject.h`, `csdmNode.h`, `csdmNodeObserver.h`, `csdmObserverBase.h`, `csdmResourceBase.h`, `csdmMotionPalette.h`, `csdmMotionPattern.h`.

The CSD project/node structures are traversed by `patches/aspect_ratio_patches.cpp` and `patches/csd_modifier_manager.cpp` to position UI elements for arbitrary aspect ratios.
