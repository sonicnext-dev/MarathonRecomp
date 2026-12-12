#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/StdImageFilters/SingleTechniqueFilter.h>

namespace Sonicteam::StdImageFilters
{
    class BurnoutBlurFilter : public SingleTechniqueFilter
    {
    public:
        MARATHON_INSERT_PADDING(0x14);
        be<float> m_Speed;
        SoX::RefSharedPointer<SoX::Graphics::TechniqueFXL> m_spBlurTechnique1x;
        SoX::RefSharedPointer<SoX::Graphics::TechniqueFXL> m_spBlurTechnique4x;
        SoX::RefSharedPointer<SoX::Graphics::TechniqueFXL> m_spBlurTechnique8x;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(BurnoutBlurFilter, m_Speed, 0x2C);
    MARATHON_ASSERT_OFFSETOF(BurnoutBlurFilter, m_spBlurTechnique1x, 0x30);
    MARATHON_ASSERT_OFFSETOF(BurnoutBlurFilter, m_spBlurTechnique4x, 0x34);
    MARATHON_ASSERT_OFFSETOF(BurnoutBlurFilter, m_spBlurTechnique8x, 0x38);
    MARATHON_ASSERT_SIZEOF(BurnoutBlurFilter, 0x40);
}
