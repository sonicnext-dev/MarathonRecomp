#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Texture.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyRenderProcess.h>

namespace Sonicteam::RenderAction
{
    class SetTexture : public MyRenderProcess
    {
    public:
        enum AddressMode : uint32_t
        {
            AddressMode_Wrap = 1,
            AddressMode_Clamp,
            AddressMode_Mirror,
            AddressMode_Border
        };

        enum FilterMode : uint32_t
        {
            FilterMode_Point = 1,
            FilterMode_Linear,
            FilterMode_LinearMipMap,
            FilterMode_Trilinear,
            FilterMode_Anisotropic,
            FilterMode_Gaussian = 5
        };

        be<uint32_t> m_Field38;
        SoX::RefSharedPointer<SoX::Graphics::Texture> m_spTexture;
        be<AddressMode> m_AddressModeX;
        be<AddressMode> m_AddressModeY;
        be<FilterMode> m_FilterMode;
    };

    MARATHON_ASSERT_OFFSETOF(SetTexture, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(SetTexture, m_spTexture, 0x3C);
    MARATHON_ASSERT_OFFSETOF(SetTexture, m_AddressModeX, 0x40);
    MARATHON_ASSERT_OFFSETOF(SetTexture, m_AddressModeY, 0x44);
    MARATHON_ASSERT_OFFSETOF(SetTexture, m_FilterMode, 0x48);
    MARATHON_ASSERT_SIZEOF(SetTexture, 0x4C);
}
