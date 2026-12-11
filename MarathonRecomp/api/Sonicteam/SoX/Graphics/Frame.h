#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class FrameGP;
    class FrameObserver;
    class FrameSynchronizer;

    class Frame : public RefCountObject
    {
    public:
        be<uint32_t> m_Field08;
        SoX::RefSharedPointer<Frame> m_spRoot;
        SoX::RefSharedPointer<Frame> m_spParent;
        LinkNeighbor<Frame> m_Siblings;
        SoX::RefSharedPointer<Frame> m_spChild;
        LinkedList<LinkNode<FrameObserver>> m_FrameObservers;
        xpointer<LinkNode<void>> m_Field2C;
        xpointer<FrameSynchronizer> m_pFrameSynchronizer;
        LinkNode<Frame> m_Field34;
        LinkNode<Frame> m_Field40;
    };

    MARATHON_ASSERT_OFFSETOF(Frame, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(Frame, m_spRoot, 0x0C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_spParent, 0x10);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Siblings, 0x14);
    MARATHON_ASSERT_OFFSETOF(Frame, m_spChild, 0x1C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_FrameObservers, 0x20);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field2C, 0x2C);
    MARATHON_ASSERT_OFFSETOF(Frame, m_pFrameSynchronizer, 0x30);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field34, 0x34);
    MARATHON_ASSERT_OFFSETOF(Frame, m_Field40, 0x40);
    MARATHON_ASSERT_SIZEOF(Frame, 0x4C);
}
