#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Audio
{
    struct SoundInfo
    {
        xpointer<const char> pSoundBankName{};
        xpointer<const char> pSoundName{};
    };

    MARATHON_ASSERT_OFFSETOF(SoundInfo, pSoundBankName, 0x00);
    MARATHON_ASSERT_OFFSETOF(SoundInfo, pSoundName, 0x04);
    MARATHON_ASSERT_SIZEOF(SoundInfo, 0x08);
}
