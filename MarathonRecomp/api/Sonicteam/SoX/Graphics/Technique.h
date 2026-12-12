#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Shader.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class Technique : public RefCountObject
    {
    public:
        RefSharedPointer<Shader> m_spShader;
    };

    MARATHON_ASSERT_OFFSETOF(Technique, m_spShader, 0x08);
    MARATHON_ASSERT_SIZEOF(Technique, 0x0C);
}
