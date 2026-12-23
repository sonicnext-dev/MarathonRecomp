#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>

namespace Sonicteam
{
    class DocState
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpInit;
            be<uint32_t> fpUpdate;
        };

        xpointer<Vftable> m_pVftable;

        void* Destroy(uint8_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }

        void Init(SoX::Engine::Doc* in_pDoc)
        {
            GuestToHostFunction<void>(m_pVftable->fpInit, this, in_pDoc);
        }

        void Update(SoX::Engine::Doc* in_pDoc)
        {
            GuestToHostFunction<void>(m_pVftable->fpUpdate, this, in_pDoc);
        }
    };

    MARATHON_ASSERT_OFFSETOF(DocState, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(DocState, 0x04);
}
