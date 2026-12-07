#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/Sound/Standard.h>
#include <Sonicteam/SoX/Audio/Sound.h>
#include <Sonicteam/SoX/Array.h>

namespace Sonicteam::Player::Sound
{
    class SuperSilver : public Standard
    {
    public:
        SoX::Array<SoX::Audio::Sound, 11> m_PlayerSounds;
        MARATHON_INSERT_PADDING(0x14);
    };

    MARATHON_ASSERT_OFFSETOF(SuperSilver, m_PlayerSounds, 0x150);
    MARATHON_ASSERT_SIZEOF(SuperSilver, 0x190);
}
