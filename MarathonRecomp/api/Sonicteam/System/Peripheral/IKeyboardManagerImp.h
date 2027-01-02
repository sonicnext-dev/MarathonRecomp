#pragma once

#include <Marathon.inl>

namespace Sonicteam::System::Peripheral
{
    class IKeyboardManagerImp
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpUpdate;
            MARATHON_INSERT_PADDING(0x04);
        };

        xpointer<Vftable> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IKeyboardManagerImp, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IKeyboardManagerImp, 0x04);
}
