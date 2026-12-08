#pragma once

#include <Marathon.inl>
#include <boost/weak_ptr.hpp>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/Game.h>

namespace Sonicteam::Combo
{
    class ScoreManager : public SoX::RefCountObject
    {
    public:
        boost::weak_ptr<Game> m_wpGame;
        be<uint32_t> m_PlayerActorID;
        be<float> m_Field14;
        be<uint32_t> m_Field18;
        be<uint32_t> m_Field1C;
        be<uint32_t> m_Field20;
    };

    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_wpGame, 0x08);
    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_PlayerActorID, 0x10);
    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_Field18, 0x18);
    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(ScoreManager, m_Field20, 0x20);
    MARATHON_ASSERT_SIZEOF(ScoreManager, 0x24);
}
