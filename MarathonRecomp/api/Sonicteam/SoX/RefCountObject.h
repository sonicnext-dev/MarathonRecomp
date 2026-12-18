#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX
{
    class RefCountObject
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
        };

        xpointer<Vftable> m_pVftable;
        be<uint32_t> m_ReferenceCount;

        void* Destroy(uint8_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }

        void Release(uint8_t in_flags = 1)
        {
            m_ReferenceCount = m_ReferenceCount - 1;

            if (!m_ReferenceCount.get())
                Destroy(in_flags);
        }

        void AddReference()
        {
            m_ReferenceCount = m_ReferenceCount + 1;
        }
    };

    MARATHON_ASSERT_OFFSETOF(RefCountObject, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(RefCountObject, m_ReferenceCount, 0x04);
    MARATHON_ASSERT_SIZEOF(RefCountObject, 0x08);
}
