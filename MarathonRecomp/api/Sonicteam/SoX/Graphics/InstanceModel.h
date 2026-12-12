#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameObserver.h>
#include <Sonicteam/SoX/Scenery/CameraEventCallback.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class InstanceModel : public RefCountObject, public Scenery::CameraEventCallback
    {
    public:
        class frameObserver : public FrameObserver
        {
        public:
            SoX::RefSharedPointer<InstanceModel> m_spOwner;
        };

        frameObserver m_FrameObserver;
        be<uint32_t> m_Field24;
        MARATHON_INSERT_PADDING(0x28);
        uint8_t m_Field50;
    };

    MARATHON_ASSERT_OFFSETOF(InstanceModel::frameObserver, m_spOwner, 0x14);
    MARATHON_ASSERT_SIZEOF(InstanceModel::frameObserver, 0x18);

    MARATHON_ASSERT_OFFSETOF(InstanceModel, m_FrameObserver, 0x0C);
    MARATHON_ASSERT_OFFSETOF(InstanceModel, m_Field24, 0x24);
    MARATHON_ASSERT_OFFSETOF(InstanceModel, m_Field50, 0x50);
    MARATHON_ASSERT_SIZEOF(InstanceModel, 0x54);
}
