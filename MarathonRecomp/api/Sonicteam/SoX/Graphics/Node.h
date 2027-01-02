#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Frame.h>
#include <Sonicteam/SoX/Graphics/SharedObject.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Scenery/AABB.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class Node : public Frame
    {
    public:
        be<uint32_t> m_Field4C;
        be<uint32_t> m_Field50;
        xpointer<const char> m_pName;
        RefSharedPointer<SharedObject> m_spSharedObject;
        MARATHON_INSERT_PADDING(0x04);
        Math::Matrix4x4 m_Field60;
        Math::Matrix4x4 m_FieldA0;
        Math::Matrix4x4 m_FieldE0;
        Scenery::AABB m_Field120;
        Scenery::AABB m_Field140;
        Math::Vector m_Field160;
        Math::Vector m_Field170;
        Array<Math::Vector, 8> m_Field180;
        uint8_t m_Field200;
    };

    MARATHON_ASSERT_OFFSETOF(Node, m_Field4C, 0x4C);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(Node, m_pName, 0x54);
    MARATHON_ASSERT_OFFSETOF(Node, m_spSharedObject, 0x58);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(Node, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(Node, m_FieldE0, 0xE0);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field120, 0x120);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field140, 0x140);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field160, 0x160);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field170, 0x170);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field180, 0x180);
    MARATHON_ASSERT_OFFSETOF(Node, m_Field200, 0x200);
    MARATHON_ASSERT_SIZEOF(Node, 0x210);
}
