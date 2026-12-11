#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Frame.h>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/LinkNeighbor.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/MoveArray.h>

namespace Sonicteam::SoX::Graphics
{
    class FrameSynchronizer
    {
    public:
        xpointer<void> m_pVftable;
        LinkedList<Frame> m_Frames;
        xpointer<LinkNode<Frame>> m_Field10;
        SoX::MoveArray<be<uint32_t>> m_Field14;
    };

    MARATHON_ASSERT_OFFSETOF(FrameSynchronizer, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(FrameSynchronizer, m_Frames, 0x04);
    MARATHON_ASSERT_OFFSETOF(FrameSynchronizer, m_Field10, 0x10);
    MARATHON_ASSERT_OFFSETOF(FrameSynchronizer, m_Field14, 0x14);
    MARATHON_ASSERT_SIZEOF(FrameSynchronizer, 0x1C);
}
