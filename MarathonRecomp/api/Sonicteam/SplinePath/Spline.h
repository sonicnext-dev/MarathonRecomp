#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SplinePath/Spline3D.h>
#include <stdx/vector.h>

namespace Sonicteam::SplinePath
{
    class Spline : public SoX::RefCountObject
    {
    public:
        be<float> m_Field08;
        stdx::vector<SoX::RefSharedPointer<Spline3D>> m_Splines;
    };

    MARATHON_ASSERT_OFFSETOF(Spline, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(Spline, m_Splines, 0x0C);
    MARATHON_ASSERT_SIZEOF(Spline, 0x1C);
}
