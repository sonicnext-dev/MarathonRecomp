#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX::Audio
{
    union Sound
    {
        be<uint32_t> ID{};

        struct
        {
            be<uint16_t> SoundBankID;
            be<uint16_t> SoundID;
        };

        explicit Sound(const uint32_t in_id)
            : SoundBankID(in_id >> 16), SoundID(in_id & 0xFFFF) {}

        Sound(const uint16_t in_soundBankId, const uint16_t in_soundId)
            : SoundBankID(in_soundBankId), SoundID(in_soundId) {}
    };

    MARATHON_ASSERT_OFFSETOF(Sound, ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(Sound, SoundBankID, 0x00);
    MARATHON_ASSERT_OFFSETOF(Sound, SoundID, 0x02);
    MARATHON_ASSERT_SIZEOF(Sound, 0x04);
}
