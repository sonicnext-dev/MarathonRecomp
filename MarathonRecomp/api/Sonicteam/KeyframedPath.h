#pragma once

#include <Marathon.inl>
#include <Sonicteam/PathAnimation/Animation.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SplinePath/Spline.h>

namespace Sonicteam
{
    class KeyframedPath : public PathAnimation::Animation
    {
    public:
        xpointer<SoX::Math::Vector> m_pKeyframes;
        be<uint32_t> m_Field0C;
        be<uint32_t> m_Field10;
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<SplinePath::Spline> m_spSpline;
        MARATHON_INSERT_PADDING(0x04);
        SoX::Math::Matrix4x4 m_Field20;
    };

    MARATHON_ASSERT_OFFSETOF(KeyframedPath, m_pKeyframes, 0x08);
    MARATHON_ASSERT_OFFSETOF(KeyframedPath, m_Field0C, 0x0C);
    MARATHON_ASSERT_OFFSETOF(KeyframedPath, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(KeyframedPath, m_spSpline, 0x18);
    MARATHON_ASSERT_OFFSETOF(KeyframedPath, m_Field20, 0x20);
    MARATHON_ASSERT_SIZEOF(KeyframedPath, 0x60);
}
