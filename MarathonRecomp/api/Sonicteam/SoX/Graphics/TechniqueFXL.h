#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Technique.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Graphics
{
    class ShaderFXL;

    class TechniqueFXL : public Technique
    {
    public:
        RefSharedPointer<ShaderFXL> m_spShaderFXL;
        MARATHON_INSERT_PADDING(0x10);
        RefSharedPointer<TechniqueFXL> m_spParent;
        MARATHON_INSERT_PADDING(0x04);
        stdx::string m_TechniqueName;
    };

    MARATHON_ASSERT_OFFSETOF(TechniqueFXL, m_spShaderFXL, 0x0C);
    MARATHON_ASSERT_OFFSETOF(TechniqueFXL, m_spParent, 0x20);
    MARATHON_ASSERT_OFFSETOF(TechniqueFXL, m_TechniqueName, 0x28);
    MARATHON_ASSERT_SIZEOF(TechniqueFXL, 0x44);
}
