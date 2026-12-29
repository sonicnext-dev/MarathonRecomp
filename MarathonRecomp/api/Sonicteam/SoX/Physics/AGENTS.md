# api/Sonicteam/SoX/Physics

Mapped physics abstraction and its Havok implementation:

- Abstractions: `World.h`, `Body.h`, `Shape.h`/`ShapeType.h`/`BoxShape`/`CapsuleShape`/`ConvexShape`/`CylinderShape`/`MeshShape`/`SphereShape`, `Phantom.h`, `Entity.h`/`EntityRef.h`/`EntityJoint*`, `RagdollInfo.h`/`RagdollMgr.h`, `VehicleInfo.h`/`VehicleMgr.h`, `RayCast.h`, `ShapeCast.h`, `LandCollisionInfo.h`/`LandCollisionMgr.h`, `IntersectEvent.h`/`IntersectListener.h`/`PhantomListener.h`/`ShapeCast*`, `PhysicsSystemFactory.h`.
- `Havok/` — concrete implementations backed by Havok 3.3.0: `WorldHavok`, `BodyHavok`, `*ShapeHavok`, `PhantomHavok`, `EntityHavok*`, `EntityJointHavok`, `MeshShapeHavok`, `RagdollInfoHavok`, `VehicleInfoHavok`, `PhysicsSystemFactoryHavok`, `LandCollisionInfoHavok`, `IntersectLineCallback`, `RayCastHavok`, `ShapeCastHavok`.

Raw Havok structures are mapped in `api/hk330/`.
