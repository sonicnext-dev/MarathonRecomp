#pragma once

#include "Sonicteam/SoX/AI/StateMachine.h"

#include <Marathon.inl>
#include <Sonicteam/Actor.h>

namespace Sonicteam::Enemy
{
    class EnemyContext;
    
    class EnemyBase : public Actor
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        xpointer<SoX::AI::StateMachine<EnemyContext>> m_pStateMachine;
        MARATHON_INSERT_PADDING(0x20);
    };

    MARATHON_ASSERT_OFFSETOF(EnemyBase, m_pStateMachine, 0x5C);
    MARATHON_ASSERT_SIZEOF(EnemyBase, 0x80);
}
