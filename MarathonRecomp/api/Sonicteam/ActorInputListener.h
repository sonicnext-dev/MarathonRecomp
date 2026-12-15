#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam
{
    class ActorInputListener : public SoX::RefCountObject
    {
    public:
        struct Vftable : SoX::RefCountObject::Vftable
        {
            be<uint32_t> fpProcessInput;
        };
    };

    MARATHON_ASSERT_SIZEOF(ActorInputListener, 0x08);
}
