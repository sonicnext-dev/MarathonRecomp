#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam
{
    class RaderMapManager : public Actor
    {
    public:
        SoX::RefSharedPointer<SoX::Scenery::Clump> m_spClump;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP1;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP2;
        MARATHON_INSERT_PADDING(0x0C);
        SoX::Math::Vector m_Transform;
        be<float> m_Zoom;
        MARATHON_INSERT_PADDING(0x0C);
        SoX::Math::Vector m_Field90;
        be<uint32_t> m_FieldA0;
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_spClump, 0x58);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_spFrameGP1, 0x5C);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_spFrameGP2, 0x60);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_Transform, 0x70);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_Zoom, 0x80);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(RaderMapManager, m_FieldA0, 0xA0);
    MARATHON_ASSERT_SIZEOF(RaderMapManager, 0xB0);
}
