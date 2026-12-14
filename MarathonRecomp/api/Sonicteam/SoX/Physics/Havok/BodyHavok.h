#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Havok/EntityHavokImp.h>
#include <Sonicteam/SoX/Physics/Body.h>

namespace Sonicteam::SoX::Physics::Havok
{
    class BodyHavok : public EntityHavokImp<Body>
    {
        MARATHON_INSERT_PADDING(0x10);
    };

    MARATHON_ASSERT_SIZEOF(BodyHavok, 0x90);
}
