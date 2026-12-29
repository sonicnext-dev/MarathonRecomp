#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/InstanceModelCommon.h>
#include <Sonicteam/SoX/Graphics/ModelCommon.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/vector.h>

namespace Sonicteam::SoX::Graphics
{
    class Node;

    class SharedObject : public RefCountObject
    {
    public:
        xpointer<void> m_Field08;
        xpointer<void> m_Field0C;
        stdx::vector<RefSharedPointer<Node>> m_Nodes;
        RefSharedPointer<ModelCommon> m_spModel;
        RefSharedPointer<InstanceModelCommon> m_spInstanceModel;
        xpointer<void> m_Field28;
        uint8_t m_Field2C;
        Math::Matrix4x4 m_Field30;
        Math::Matrix4x4 m_Field70;
        be<uint32_t> m_FieldB0;
        uint8_t m_FieldB4;
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field0C, 0x0C);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Nodes, 0x10);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_spModel, 0x20);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_spInstanceModel, 0x24);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field28, 0x28);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_Field70, 0x70);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(SharedObject, m_FieldB4, 0xB4);
    MARATHON_ASSERT_SIZEOF(SharedObject, 0xC0);
}
