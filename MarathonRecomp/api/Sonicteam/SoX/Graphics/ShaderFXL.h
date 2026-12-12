#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Shader.h>
#include <Sonicteam/SoX/LinkedList.h>

namespace Sonicteam::SoX::Graphics
{
    class TechniqueFXL;

    class ShaderFXL : public Shader
    {
    public:
        xpointer<void> m_Field70;
        xpointer<void> m_Field74;
        MARATHON_INSERT_PADDING(0x0C); // stdx::map<?, ?>
        MARATHON_INSERT_PADDING(0x04);
        uint8_t m_Field88;
        MARATHON_INSERT_PADDING(0x18);
        LinkedList<TechniqueFXL> m_Techniques;
    };

    MARATHON_ASSERT_OFFSETOF(ShaderFXL, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(ShaderFXL, m_Field74, 0x74);
    MARATHON_ASSERT_OFFSETOF(ShaderFXL, m_Field88, 0x88);
    MARATHON_ASSERT_OFFSETOF(ShaderFXL, m_Techniques, 0xA4);
    MARATHON_ASSERT_SIZEOF(ShaderFXL, 0xB0);
}
