#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Physics/Entity.h>

namespace Sonicteam::SoX::Physics
{
    class Body : public Entity {};

    MARATHON_ASSERT_SIZEOF(Body, 0x28);
}
