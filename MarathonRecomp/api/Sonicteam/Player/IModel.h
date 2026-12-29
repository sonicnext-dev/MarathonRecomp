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
            be<uint32_t> fpProcessEvent;
            MARATHON_INSERT_PADDING(0x04);
        };

        void ProcessEvent(const uint32_t in_eventId, double in_param0 = 0.0)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpProcessEvent, this, in_eventId, in_param0);
        }
    };

    MARATHON_ASSERT_SIZEOF(IModel, 0x20);
}
