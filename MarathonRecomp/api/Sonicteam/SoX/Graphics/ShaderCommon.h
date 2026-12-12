#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/TechniqueFXL.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class ShaderCommon : public RefCountObject
    {
    public:
        Array<RefSharedPointer<TechniqueFXL>, 8> m_Techniques;
    };

    MARATHON_ASSERT_OFFSETOF(ShaderCommon, m_Techniques, 0x08);
    MARATHON_ASSERT_SIZEOF(ShaderCommon, 0x28);
}
