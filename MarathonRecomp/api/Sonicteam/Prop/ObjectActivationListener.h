#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>

namespace Sonicteam::Prop
{
    class ObjectActivationListener : public SoX::RefCountObject {};

    MARATHON_ASSERT_SIZEOF(ObjectActivationListener, 0x08);
}
