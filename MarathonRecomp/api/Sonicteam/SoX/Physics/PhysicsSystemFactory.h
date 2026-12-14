#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/BoxShape.h>
#include <Sonicteam/SoX/Physics/CapsuleShape.h>
#include <Sonicteam/SoX/Physics/CylinderShape.h>
#include <Sonicteam/SoX/Physics/Phantom.h>
#include <Sonicteam/SoX/Physics/SphereShape.h>

namespace Sonicteam::SoX::Physics
{
    class PhysicsSystemFactory
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpCreateSphereShape;
            be<uint32_t> fpCreateBoxShape;
            be<uint32_t> fpCreateCapsuleShape;
            be<uint32_t> fpCreateCylinderShape;
            be<uint32_t> fpCreateMeshShape;
            be<uint32_t> fpCreateConvexShape;
            be<uint32_t> fpCreateBodyA;
            be<uint32_t> fpCreateBodyB;
            be<uint32_t> fpCreatePhantomA;
            be<uint32_t> fpCreatePhantomB;
            be<uint32_t> fpCreateRayCastA;
            be<uint32_t> fpCreateRayCastB;
            be<uint32_t> fpCreateShapeCastA;
            be<uint32_t> fpCreateShapeCastB;
            be<uint32_t> fpCreateLineConstraint;
            be<uint32_t> fpCreateRagdollInfo;
            be<uint32_t> fpCreateVehicleInfo;
            be<uint32_t> fpCreateLandCollisionInfo;
        };

        xpointer<Vftable> m_pVftable;

        SphereShape* CreateSphereShape(float in_radius)
        {
            return GuestToHostFunction<SphereShape*>(m_pVftable->fpCreateSphereShape.get(), this, in_radius);
        }

        BoxShape* CreateBoxShape(float in_width, float in_length, float in_height)
        {
            return GuestToHostFunction<BoxShape*>(m_pVftable->fpCreateBoxShape.get(), this, in_width, in_length, in_height);
        }

        CapsuleShape* CreateCapsuleShape(float in_radius, float in_height)
        {
            return GuestToHostFunction<CapsuleShape*>(m_pVftable->fpCreateCapsuleShape.get(), this, in_radius, in_height);
        }

        CylinderShape* CreateCylinderShape(float in_radius, float in_height)
        {
            return GuestToHostFunction<CylinderShape*>(m_pVftable->fpCreateCylinderShape.get(), this, in_radius, in_height);
        }

        Phantom* CreatePhantomB()
        {
            return GuestToHostFunction<Phantom*>(m_pVftable->fpCreatePhantomB.get(), this);
        }
    };

    MARATHON_ASSERT_SIZEOF(PhysicsSystemFactory, 0x04);
}
