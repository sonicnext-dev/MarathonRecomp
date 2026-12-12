#pragma once

#include <Marathon.inl>
#include <Acroarts/kine/SpkHeap.h>
#include <Sonicteam/System/CreateStatic.h>
#include <Sonicteam/System/Singleton.h>

namespace Sonicteam
{
    class SpanverseHeap : public SpkHeap, public System::Singleton<SpanverseHeap, 0x82D3C63C, System::CreateStatic<SpanverseHeap, 0x82659A10>>
    {
    public:
        be<uint32_t> m_Alignment;
    };

    MARATHON_ASSERT_OFFSETOF(SpanverseHeap, m_Alignment, 0x14);
    MARATHON_ASSERT_SIZEOF(SpanverseHeap, 0x18);
}
