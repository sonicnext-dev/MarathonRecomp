#pragma once

#include <Marathon.inl>
#include <Sonicteam/Prop/AxisAlignedBoxShape.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Prop
{
    class ActiveArea : public SoX::RefCountObject
    {
    public:
        SoX::LinkNode<ActiveArea> m_Siblings;
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<AxisAlignedBoxShape> m_spAxisAlignedBoxShape;
        MARATHON_INSERT_PADDING(0x04);
        SoX::Math::Matrix4x4 m_Field20;
        SoX::Math::Vector m_Field60;
        uint8_t m_Field70;
    };

    MARATHON_ASSERT_OFFSETOF(ActiveArea, m_Siblings, 0x08);
    MARATHON_ASSERT_OFFSETOF(ActiveArea, m_spAxisAlignedBoxShape, 0x18);
    MARATHON_ASSERT_OFFSETOF(ActiveArea, m_Field20, 0x20);
    MARATHON_ASSERT_OFFSETOF(ActiveArea, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(ActiveArea, m_Field70, 0x70);
    MARATHON_ASSERT_SIZEOF(ActiveArea, 0x80);
}
