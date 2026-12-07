#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/IEventerListener.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Audio/Player.h>

namespace Sonicteam::Player::Sound
{
    class Base : public IPlugIn, public IEventerListener
    {
    public:
        boost::shared_ptr<SoX::Audio::Player> m_spAudioPlayer;
        xpointer<RootFrame> m_pRootFrame;
    };

    MARATHON_ASSERT_OFFSETOF(Base, m_spAudioPlayer, 0x2C);
    MARATHON_ASSERT_OFFSETOF(Base, m_pRootFrame, 0x34);
    MARATHON_ASSERT_SIZEOF(Base, 0x38);
}
