#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Audio/Sound.h>
#include <Sonicteam/SoX/Audio/SoundBank.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Audio
{
    class Cue;

    class Player
    {
    public:
        struct Vftable
        {
            MARATHON_INSERT_PADDING(0x14);
            be<uint32_t> fpFindSoundBank;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpFindSound;
            MARATHON_INSERT_PADDING(0x10);
            be<uint32_t> fpCreateCue;
        };

        xpointer<Vftable> m_pVftable;

        uint32_t FindSoundBank(const char* in_pName)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<uint32_t>(m_pVftable->fpFindSoundBank, this, name->c_str());
        }

        Sound FindSound(int in_soundBankId, const char* in_pName)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return Sound(GuestToHostFunction<uint32_t>(m_pVftable->fpFindSound, this, in_soundBankId, name->c_str()));
        }

        SoX::RefSharedPointer<Cue> CreateCue(const Sound& in_rSound)
        {
            auto cue = guest_stack_var<SoX::RefSharedPointer<Cue>>();

            GuestToHostFunction<void*>(m_pVftable->fpCreateCue, cue.get(), this, in_rSound.ID);

            return *cue;
        }
    };

    MARATHON_ASSERT_OFFSETOF(Player, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(Player, 0x04);
}
