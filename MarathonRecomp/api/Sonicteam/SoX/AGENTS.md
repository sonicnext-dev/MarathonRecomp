# api/Sonicteam/SoX

Mapped core engine library (`Sonicteam::SoX`), the game's reusable runtime layer.

Top-level: application (`ApplicationXenon`, `ApplicationConfigXenon`, `ApplicationMessageXenon`), object/resource model (`Object`, `Component`, `RefCountObject`, `IResource`, `IResourceMgr`, `ResourceManager`, `RefSharedPointer`), containers/lists (`Array`, `MoveArray`, `LinkedList*`, `LinkNode`, `LinkNeighbor*`, `RefLinkNode`), archives (`ArcFile`, `ArcHandle*`), messaging (`Message`, `MessageReceiver`), threading (`Thread`), math/colour (`Color`, `Region`), language, rich presence (`RichPresenceContext*`).

Subdirectories:

| Dir | Contents |
| --- | --- |
| `Engine/` | `Application`, `Doc`, `DocMode`, `Task`, `GTask`, `View`, render process/scheduler/listener. |
| `Graphics/` | Device/frame/FBO/surface/texture/shader/technique/render primitives, `Xenon/*` concrete D3D9-on-Xbox360 wrappers, animation/light models, transforms. |
| `Physics/` | Physics abstractions (`World`, `Body`, `Shape*`, `Phantom`, `Ragdoll*`, `Vehicle*`, `RayCast`, `ShapeCast`, `LandCollision*`) and `Havok/*` implementations of each. |
| `Scenery/` | `World`/`WorldImp`, cameras, culling, terrain, voxel space, drawable clumps, world pipeline. |
| `Audio/` | `IAudioEngine`, `Sound`, `SoundBank*`, `Cue`, `Listener`, `Player*`, `ObjectManager`. |
| `AI/` | `State`, `StateMachine`. |
| `Input/` | Input `Manager` (with `.inl`) and `Listener`. |
| `Math/` | `Vector*`, `Matrix`, `Quaternion`, `Transform`, `Distance`, `Math`. |

The `Task` class here is fundamental: game tasks are linked into a tree walked by `Doc`/`GTask`, and host code hooks `Task::Update` in `app.cpp`.

`RefCountObject` (vtable 0x82001358): the game's release is `sub_82581E38` (decrement +0x04, at zero call vtable slot 0 with flag 1); `RefSharedPointer` stores call it.
