#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IPlugIn.h>

namespace Sonicteam::Player
{
    class IModel : public IPlugIn
    {
    public:
        struct Vftable : IPlugIn::Vftable
        {
            MARATHON_INSERT_PADDING(0x10);
            be<uint32_t> fpProcessMessage;
            MARATHON_INSERT_PADDING(0x04);
        };

        void ProcessMessage(const uint32_t in_messageId)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpProcessMessage, this, in_messageId);
        }
    };

    MARATHON_ASSERT_SIZEOF(IModel, 0x20);
}
