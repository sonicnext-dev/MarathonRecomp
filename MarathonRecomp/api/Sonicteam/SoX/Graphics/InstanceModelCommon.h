#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/InstanceModel.h>

namespace Sonicteam::SoX::Graphics
{
    class InstanceModelCommon : public InstanceModel
    {
    public:
        MARATHON_INSERT_PADDING(0x8C);
    };

    MARATHON_ASSERT_SIZEOF(InstanceModelCommon, 0xE0);
}
