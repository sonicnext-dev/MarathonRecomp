#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/PackageBinary.h>

namespace Sonicteam
{
    class ShaderContainer
    {
    public:
        xpointer<void> m_pVftable;
        SoX::RefSharedPointer<PackageBinary> m_spShaderPackage;
    };

    MARATHON_ASSERT_OFFSETOF(ShaderContainer, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(ShaderContainer, m_spShaderPackage, 0x04);
    MARATHON_ASSERT_SIZEOF(ShaderContainer, 0x08);
}
