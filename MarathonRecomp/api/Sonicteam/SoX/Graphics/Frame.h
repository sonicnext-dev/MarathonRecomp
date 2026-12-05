#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::SoX::Graphics
{
    class FrameGP;
    class FrameObserver;
    class FrameSynchronizer;

    class Frame : public RefCountObject
    {
    public:
        be<uint32_t> m_Field08;
        xpointer<Frame> m_pRoot;
        LinkNode<Frame> m_Siblings;
        be<uint32_t> m_Field1C;
        LinkNeighbor<LinkNode<FrameObserver>> m_FrameObservers;
        be<uint32_t> m_Field28;
        xpointer<LinkNode<void>> m_Field2C;
        xpointer<FrameSynchronizer> m_pFrameSynchronizer;
        LinkNode<Frame> m_Field34;
        LinkNode<Frame> m_Field40;
    };

    MARATHON_ASSERT_OFFSETOF(Frame, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(Frame, m_pRoot, 0x0C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Siblings, 0x10);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_FrameObservers, 0x20);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field28, 0x28);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_pFrameSynchronizer, 0x30);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field34, 0x34);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field40, 0x40);
    MARATHON_ASSERT_SIZEOF(Frame, 0x4C);
}
