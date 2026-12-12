#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::Prop
{
    class ActivationMgr;

    class ActivationObject : public SoX::RefCountObject
    {
    public:
        be<uint32_t> m_Field08;
        MARATHON_INSERT_PADDING(0x08);
        xpointer<ActivationMgr> m_pActivationMgr;
        SoX::LinkNode<ActivationObject> m_Siblings;
        SoX::LinkNode<void> m_Field24;
        SoX::Math::Vector m_Field30;
        be<float> m_Field40;
        SoX::Math::Vector m_Field50;
        SoX::Math::Vector m_Field60;
        be<float> m_Field70;
    };

    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_pActivationMgr, 0x14);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Siblings, 0x18);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field24, 0x24);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(ActivationObject, m_Field70, 0x70);
    MARATHON_ASSERT_SIZEOF(ActivationObject, 0x74);
}
