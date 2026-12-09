#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Entity.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Physics
{
    struct EntityRef
    {
        RefSharedPointer<Entity> spEntity;
    };

    MARATHON_ASSERT_OFFSETOF(EntityRef, spEntity, 0x00);
    MARATHON_ASSERT_SIZEOF(EntityRef, 0x04);
}
