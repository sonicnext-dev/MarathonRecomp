# api/Sonicteam/Camera

Mapped camera classes in `Sonicteam::Camera`:

- `Cameraman.h` — camera manager/task that drives active camera modes.
- `CameraMode.h`, `CameraModeManager.h` — camera mode base/manager.
- `SonicCamera.h` — Sonic's gameplay camera (patched by `SonicCameraEx` for mouse look/FOV/collision).
- `DemoGMCamera.h` — demo/cutscene camera.
- `SnipeCamera.h` — lock-on/snipe camera.

Patches in `patches/camera_patches.cpp` subclass/override these (aspect ratio/vertical FOV, input inversion, orbit-to-mouse).
