# api/hk330

Mapped **Havok 3.3.0** physics types (`hk*`), used by the game's physics layers and patches:

- World/broadphase: `hkWorld`, `hkWorldObject`, `hkEntity`, `hkPhantom`, `hkCollidable`, `hkLinkedCollidable`, `hkTypedBroadPhaseHandle`, `hkBroadPhaseHandle`.
- Shapes/filters: `hkShape`, `hkConvexShape`, `hkConvexVerticesShape`, `hkShapeCollectionFilter`, `hkCollisionFilter`, `hkCollidableCollidableFilter`, `hkRayCollidableFilter`, `hkRayShapeCollectionFilter`.
- Base/utility: `hkReferencedObject`, `hkArray`, `hkProperty`, `hkCdBody`.

Mapped layouts only (no Havok code runs natively here; it is recompiled). See `api/AGENTS.md`.
