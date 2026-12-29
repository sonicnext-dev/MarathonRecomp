# api/Sonicteam/SoX/Physics/Havok

Mapped Havok 3.3.0-backed implementations of the physics abstractions:

- World/entity/scene: `WorldHavok`, `EntityHavok`, `EntityHavokImp`, `EntityJointHavok`, `EntityJointOffset`, `PhysicsSystemFactoryHavok`, `RagdollInfoHavok`, `VehicleInfoHavok`, `LandCollisionInfoHavok`, `IntersectLineCallback`.
- Shapes/bodies: `BodyHavok`, `ShapeHavok`, `BoxShapeHavok`, `CapsuleShapeHavok`, `ConvexShapeHavok`, `CylinderShapeHavok`, `MeshShapeHavok`, `SphereShapeHavok`.
- Queries: `PhantomHavok`, `RayCastHavok`, `ShapeCastHavok`.

Raw Havok types are mapped in `api/hk330/`.
