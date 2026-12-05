#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameObserver.h>
#include <Sonicteam/SoX/Scenery/AABB.h>
#include <Sonicteam/SoX/Scenery/CameraEventCallback.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Scenery
{
    class Drawable : public RefCountObject, public CameraEventCallback
    {
    public:
        class frameObserver : public Graphics::FrameObserver
        {
        public:
            xpointer<Drawable> m_pDrawable;
            MARATHON_INSERT_PADDING(0x08);
            AABB m_AABB;
            MARATHON_INSERT_PADDING(0x10);
        };

        xpointer<World> m_pWorld;
        be<uint32_t> m_ID;
        be<uint32_t> m_Field14; // Copy of m_ID.
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_FrameCount;
        frameObserver m_FrameObserver;
    };

    MARATHON_ASSERT_OFFSETOF(Drawable, m_pWorld, 0x0C);
    MARATHON_ASSERT_OFFSETOF(Drawable, m_ID, 0x10);
    MARATHON_ASSERT_OFFSETOF(Drawable, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(Drawable, m_FrameCount, 0x1C);
    MARATHON_ASSERT_OFFSETOF(Drawable, m_FrameObserver, 0x20);
    MARATHON_ASSERT_SIZEOF(Drawable, 0x70);
}
