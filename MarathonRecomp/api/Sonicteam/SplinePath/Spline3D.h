#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/MoveArray.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SplinePath
{
    class Spline3D : public SoX::RefCountObject
    {
    public:
        struct Vertex
        {
            be<uint32_t> Flags;
            SoX::Math::Vector Position;
            SoX::Math::Vector In;
            SoX::Math::Vector Out;
        };

        SoX::MoveArray<Vertex> m_Vertices;
        uint8_t m_Field10;
    };

    MARATHON_ASSERT_OFFSETOF(Spline3D::Vertex, Flags, 0x00);
    MARATHON_ASSERT_OFFSETOF(Spline3D::Vertex, Position, 0x10);
    MARATHON_ASSERT_OFFSETOF(Spline3D::Vertex, In, 0x20);
    MARATHON_ASSERT_OFFSETOF(Spline3D::Vertex, Out, 0x30);
    MARATHON_ASSERT_SIZEOF(Spline3D::Vertex, 0x40);

    MARATHON_ASSERT_OFFSETOF(Spline3D, m_Vertices, 0x08);
    MARATHON_ASSERT_OFFSETOF(Spline3D, m_Field10, 0x10);
    MARATHON_ASSERT_SIZEOF(Spline3D, 0x14);
}
