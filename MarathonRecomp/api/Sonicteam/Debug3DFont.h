#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/GTask.h>
#include <Sonicteam/SoX/Math/Vector3.h>
#include <stdx/deque.h>
#include <stdx/string.h>

namespace Sonicteam
{
    class Debug3DFont : public SoX::Engine::GTask
    {
    public:
        struct Debug3DText
        {
            SoX::Math::Vector3 Position;
            stdx::string Text;
        };

        stdx::deque<Debug3DText> m_TextQueue;
    };

    MARATHON_ASSERT_OFFSETOF(Debug3DFont, m_TextQueue, 0x34);
    MARATHON_ASSERT_SIZEOF(Debug3DFont, 0x48);
}
