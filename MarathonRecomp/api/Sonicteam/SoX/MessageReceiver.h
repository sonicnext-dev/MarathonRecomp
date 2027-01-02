#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Message.h>

namespace Sonicteam::SoX
{
    class MessageReceiver
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpProcessMessage;
        };

        xpointer<Vftable> m_pVftable;

        void* Destroy(uint8_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }

        bool ProcessMessage(IMessage* in_pMessage)
        {
            return GuestToHostFunction<bool>(m_pVftable->fpProcessMessage, this, in_pMessage);
        }

        template <typename T, typename... TArgs>
        bool ProcessMessage(TArgs&&... in_args)
        {
            guest_stack_var<T> msg(std::forward<TArgs>(in_args)...);
            return ProcessMessage(msg);
        }
    };

    MARATHON_ASSERT_OFFSETOF(MessageReceiver, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(MessageReceiver, 0x04);
}
