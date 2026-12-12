#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Audio/SoundBankMgr.h>
#include <Sonicteam/SoX/IResource2.h>
#include <Sonicteam/SoX/LinkNode.h>

namespace Sonicteam::SoX::Audio
{
    class Player;

    class SoundBank : public IResource2<SoundBank, SoundBankMgr>
    {
    public:
        struct Vftable : public IResource2<SoundBank, SoundBankMgr>::Vftable
        {
            MARATHON_INSERT_PADDING(0x08);
            be<uint32_t> fpGetSound;
            MARATHON_INSERT_PADDING(0x08);
        };

        xpointer<Player> m_pPlayer;
        MARATHON_INSERT_PADDING(0x04);
        LinkNode<SoundBank> m_Siblings;
    };

    MARATHON_ASSERT_OFFSETOF(SoundBank, m_pPlayer, 0x64);
    MARATHON_ASSERT_OFFSETOF(SoundBank, m_Siblings, 0x6C);
    MARATHON_ASSERT_SIZEOF(SoundBank, 0x78);
}
