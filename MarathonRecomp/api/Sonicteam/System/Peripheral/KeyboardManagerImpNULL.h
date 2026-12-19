#pragma once

#include <Marathon.inl>
#include <Sonicteam/System/Peripheral/IKeyboardManagerImp.h>

namespace Sonicteam::System::Peripheral
{
    class KeyboardManagerImpNULL : public IKeyboardManagerImp {};

    MARATHON_ASSERT_SIZEOF(KeyboardManagerImpNULL, 0x04);
}
