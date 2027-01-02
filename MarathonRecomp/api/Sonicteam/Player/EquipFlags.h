#pragma once

namespace Sonicteam::Player
{
    enum EquipFlags : uint32_t
    {
        EquipFlags_None = (0 << 0),
        EquipFlags_LightDash = (1 << 0),
        EquipFlags_Sliding = (1 << 1),
        EquipFlags_BoundJump = (1 << 2),
        EquipFlags_HomingSmash = (1 << 3),
        EquipFlags_GemGreen = (1 << 4),
        EquipFlags_GemRed = (1 << 5),
        EquipFlags_GemBlue = (1 << 6),
        EquipFlags_GemWhite = (1 << 7),
        EquipFlags_GemSky = (1 << 8),
        EquipFlags_GemYellow = (1 << 9),
        EquipFlags_GemPurple = (1 << 10),
        EquipFlags_GemSuper = (1 << 11),
        EquipFlags_ShadowLightDash = (1 << 12),
        EquipFlags_ShadowBoostLv1 = (1 << 13),
        EquipFlags_ShadowBoostLv2 = (1 << 14),
        EquipFlags_ShadowBoostLv3 = (1 << 15),
        EquipFlags_SilverHoldSmash = (1 << 16),
        EquipFlags_SilverCatchAll = (1 << 17),
        EquipFlags_SilverTeleport = (1 << 18),
        EquipFlags_SilverPsychoShock = (1 << 19),
        EquipFlags_SilverSpeedUp = (1 << 20)
    };
}
