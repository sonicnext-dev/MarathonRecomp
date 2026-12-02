#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/State/ContextSpeedAndJump.h>
#include <Sonicteam/Player/State/ICommonContextIF.h>
#include <Sonicteam/Player/State/IContext.h>

namespace Sonicteam::Player::State
{
    class ICommonContext : public IContext, public ICommonContextIF, public ContextSpeedAndJump
    {
    public:
        be<uint32_t> m_AnimationID;
        be<float> m_GimmickTime;
        be<float> m_LastVelocityForward;
        be<float> m_LastVelocityVertical;
        be<float> m_LastGimmickTime;
        be<uint32_t> m_Buttons;
		be<float> m_CurrentStickBorder;
        MARATHON_INSERT_PADDING(0x04);
		be<uint32_t> m_AnimationState;
		MARATHON_INSERT_PADDING(0x2C);
    };

    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_AnimationID, 0x40);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_GimmickTime, 0x44);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_LastVelocityForward, 0x48);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_LastVelocityVertical, 0x4C);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_LastGimmickTime, 0x50);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_Buttons, 0x54);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_CurrentStickBorder, 0x58);
    MARATHON_ASSERT_OFFSETOF(ICommonContext, m_AnimationState, 0x60);
    MARATHON_ASSERT_SIZEOF(ICommonContext, 0x90);
}
