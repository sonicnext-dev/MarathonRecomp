#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/GTask.h>
#include <Sonicteam/SoX/Component.h>

namespace Sonicteam
{
    template <typename T = SoX::Component>
    class RenderFromComponent : public SoX::Engine::GTask {};

    MARATHON_ASSERT_SIZEOF(RenderFromComponent<SoX::Component>, 0x34);
}
