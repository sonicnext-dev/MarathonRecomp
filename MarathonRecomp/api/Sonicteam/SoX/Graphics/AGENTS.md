# api/Sonicteam/SoX/Graphics

Mapped engine graphics layer (`Sonicteam::SoX::Graphics`), mirroring the Xbox 360 D3D9-style device:

- Device/resources: `Device.h`, `DeviceXenon` (`Xenon/DeviceXenon.h`), `BufferType.h`, `Surface.h`/`SurfaceMgr.h`/`SurfaceXenon.h`, `Texture.h`/`TextureMgr.h`/`TextureXenon.h`, `FrameBufferObject.h`/`FrameBufferObjectXenon.h`, `Vertex.h`, `Transforms.h`.
- Shaders/techniques: `Shader.h`, `ShaderMgr.h`, `ShaderVariant.h`, `ShaderFXL.h`, `ShaderParameter.h`/`ShaderParameterFXL.h`, `Technique.h`/`TechniqueFXL.h`, `ShaderCommon.h`.
- Rendering: `Frame.h`, `FrameGP.h`, `FrameObserver.h`, `FrameSynchronizer.h`, `DrawPrimitive.h`, `DrawPrimitiveCache.h`, `LightAnimation*`, `InstanceModel*`.
- Subdirs: `AnimationCore/` (`Core`, `CoreTemplate`), `Common/` (`Factory`), `Xenon/` (concrete Xbox 360 implementations).

Host replacements for these calls live in `gpu/guest_device.cpp`, `gpu/guest_shader.cpp`, `gpu/video.cpp`.
