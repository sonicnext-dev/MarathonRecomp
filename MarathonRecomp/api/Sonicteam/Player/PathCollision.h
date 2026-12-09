#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPath.h>

namespace Sonicteam::Player
{
    class PathCollision : public IPath
    {
    public:
        uint8_t m_Field50;
        be<float> m_DeltaTime;
        be<float> m_Weight; // c_weight
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(PathCollision, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(PathCollision, m_DeltaTime, 0x54);
    MARATHON_ASSERT_OFFSETOF(PathCollision, m_Weight, 0x58);
    MARATHON_ASSERT_SIZEOF(PathCollision, 0x64);
}
