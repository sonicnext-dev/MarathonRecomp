#pragma once

#include <Marathon.inl>

namespace Sonicteam::System::Peripheral
{
    class IMouseManagerImp
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpUpdate;
        };

        xpointer<Vftable> m_pVftable;
    };

    MARATHON_ASSERT_OFFSETOF(IMouseManagerImp, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IMouseManagerImp, 0x04);
}
