#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>

namespace Sonicteam
{
    class ImageFilter
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpGetName;
            be<uint32_t> fpDtor;
        };

        xpointer<Vftable> m_pVftable;
        xpointer<SoX::Engine::Doc> m_pDoc;

        const char* GetName()
        {
            return GuestToHostFunction<const char*>(m_pVftable->fpGetName);
        }

        void* Destroy(uint8_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }
    };

    MARATHON_ASSERT_OFFSETOF(ImageFilter, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(ImageFilter, m_pDoc, 0x04);
    MARATHON_ASSERT_SIZEOF(ImageFilter, 0x08);
}
