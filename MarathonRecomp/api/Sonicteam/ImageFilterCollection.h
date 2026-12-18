#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/ImageFilter.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class ImageFilterCollection
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpGetName;
            be<uint32_t> fpDtor;
        };

        xpointer<Vftable> m_pVftable;
        xpointer<SoX::Engine::Doc> m_pDoc;
        bool m_IsInitialized;
        stdx::vector<boost::shared_ptr<ImageFilter>> m_ImageFilters;

        const char* GetName()
        {
            return GuestToHostFunction<const char*>(m_pVftable->fpGetName);
        }

        void* Destroy(uint8_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }
    };

    MARATHON_ASSERT_OFFSETOF(ImageFilterCollection, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(ImageFilterCollection, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(ImageFilterCollection, m_IsInitialized, 0x08);
    MARATHON_ASSERT_OFFSETOF(ImageFilterCollection, m_ImageFilters, 0x0C);
    MARATHON_ASSERT_SIZEOF(ImageFilterCollection, 0x1C);
}
