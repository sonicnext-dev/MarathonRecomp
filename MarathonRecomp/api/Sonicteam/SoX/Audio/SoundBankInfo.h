#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Audio
{
    struct SoundBankInfo
    {
        xpointer<const char> pSoundBankName{};
        be<uint32_t> ID{};
    };

    MARATHON_ASSERT_OFFSETOF(SoundBankInfo, pSoundBankName, 0x00);
    MARATHON_ASSERT_OFFSETOF(SoundBankInfo, ID, 0x04);
    MARATHON_ASSERT_SIZEOF(SoundBankInfo, 0x08);
}
