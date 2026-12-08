#pragma once

#include <Marathon.inl>
#include <Sonicteam/Combo/ScoreManager.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Combo
{
    class AttackManager : public SoX::RefCountObject
    {
    public:
        SoX::RefSharedPointer<ScoreManager> m_spScoreManager;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_Field10;
        be<uint32_t> m_Field14;
        be<uint32_t> m_Field18;
    };

    MARATHON_ASSERT_OFFSETOF(AttackManager, m_spScoreManager, 0x08);
    MARATHON_ASSERT_OFFSETOF(AttackManager, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(AttackManager, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(AttackManager, m_Field18, 0x18);
    MARATHON_ASSERT_SIZEOF(AttackManager, 0x1C);
}
