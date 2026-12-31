# api/Sonicteam/Camera

Mapped camera classes in `Sonicteam::Camera`:

- `Cameraman.h` — camera manager/task that drives active camera modes.
- `CameraMode.h`, `CameraModeManager.h` — camera mode base/manager.
- `SonicCamera.h` — Sonic's gameplay camera (patched by `SonicCameraEx` for mouse look/FOV/collision).
- `DemoGMCamera.h` — demo/cutscene camera.
- `SnipeCamera.h` — lock-on/snipe camera.

Patches in `patches/camera_patches.cpp` subclass/override these (aspect ratio/vertical FOV, input inversion, orbit-to-mouse).

Vtables (from RTTI): `Cameraman` 0x82001F2C, its `MessageReceiver` base at +0x20 0x82001F20 (what `Player::Object::m_pCameramanMessageReceiver` +0x94 points at); `SonicCamera` 0x82002348, `FixCamera` 0x8200207C, `FixChaseCamera` 0x820020BC; `SoX::Scenery::CameraImp` 0x82046774.

Cameraman messages: `ProcessMessage` is `sub_821897C8` (receiver `this`, handlers get `this - 0x20`).

| ID | Handler | Effect |
| --- | --- | --- |
| 0x14005 `MsgPushCameraMode` | `sub_82188DE0` | push onto `CameraModeManager::m_CameraEvents` (`sub_8218C100`) |
| 0x14006 | `sub_82188E68` | pop (`sub_8218BAB8`) |
| 0x14007 | `sub_82189678` | msg+8 to `m_TargetActorID` (+0x88), rebuilds the base mode |
| 0x14008 | `sub_82188B68` | |
| 0x14009 | `sub_82188BD8` | builds a `FixChaseCamera` (`sub_8218D830`), sets it via `sub_8218AA68` |
| 0x10007 / 0x10009 | `sub_82188B18` / `sub_82188938` | |
| 0x1400A-0x14010 | jump table at 0x82189918 | 0x1400A `sub_82188C60`, 0x1400D `sub_82188D48`, 0x14010 `sub_82188EB8` |

`sub_8218ACD0` assigns the base mode (`CameraModeManager::m_spCameraMode` +0x04); 0x14007, 0x1400A and 0x1400D call it. Pushed modes sit above the base mode until popped, and nothing pops them for the sender: a push without a matching 0x14006 holds the camera until the cameraman is rebuilt (on death).
