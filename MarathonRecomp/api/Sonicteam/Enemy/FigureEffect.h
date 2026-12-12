#pragma once

#include <Marathon.inl>
#include <Sonicteam/Enemy/Figure.h>

namespace Sonicteam::Enemy
{
    class FigureEffect : public Figure {};

    MARATHON_ASSERT_SIZEOF(FigureEffect, 0x90);
}
