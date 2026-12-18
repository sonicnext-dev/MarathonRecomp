#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Graphics
{
    class ShaderParameter : public RefCountObject {};

    MARATHON_ASSERT_SIZEOF(ShaderParameter, 0x08);
}
