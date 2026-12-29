# api/Sonicteam/SoX/Graphics/Xenon

Concrete Xbox 360 graphics implementations:

- `DeviceXenon.h` — guest D3D device state.
- `FrameBufferObjectXenon.h`, `SurfaceXenon.h`, `TextureXenon.h` — resource wrappers.

The host translates calls on these objects in `gpu/` (`guest_device.cpp`, `gpu/video.cpp`).
