#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::SoX::Graphics
{
    class FrameObserver
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpUpdate;
            be<uint32_t> fpDtor;
        };

        xpointer<Vftable> m_pVftable;
        LinkNode<FrameObserver> m_Siblings;
        SoX::RefSharedPointer<FrameGP> m_spFrameGP;
    };

    MARATHON_ASSERT_OFFSETOF(FrameObserver, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(FrameObserver, m_Siblings, 0x04);
    MARATHON_ASSERT_OFFSETOF(FrameObserver, m_spFrameGP, 0x10);
    MARATHON_ASSERT_SIZEOF(FrameObserver, 0x14);
}
