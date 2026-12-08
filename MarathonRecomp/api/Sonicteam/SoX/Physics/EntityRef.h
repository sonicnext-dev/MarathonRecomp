#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Entity.h>

namespace Sonicteam::SoX::Physics
{
    struct EntityRef
    {
        xpointer<Entity> pEntity;
    };

    MARATHON_ASSERT_OFFSETOF(EntityRef, pEntity, 0x00);
    MARATHON_ASSERT_SIZEOF(EntityRef, 0x04);
}
