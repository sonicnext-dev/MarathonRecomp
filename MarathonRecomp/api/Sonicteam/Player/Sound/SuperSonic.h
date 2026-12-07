#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/Sound/Standard.h>
#include <Sonicteam/SoX/Audio/Sound.h>
#include <Sonicteam/SoX/Array.h>

namespace Sonicteam::Player::Sound
{
    class SuperSonic : public Standard
    {
    public:
        SoX::Array<SoX::Audio::Sound, 12> m_PlayerSounds;
        MARATHON_INSERT_PADDING(0x10);
    };

    MARATHON_ASSERT_OFFSETOF(SuperSonic, m_PlayerSounds, 0x150);
    MARATHON_ASSERT_SIZEOF(SuperSonic, 0x190);
}
