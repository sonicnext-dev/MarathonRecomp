#pragma once

namespace Sonicteam::Player::State
{
    enum VehicleFlags : uint32_t
    {
        VehicleFlags_None = (0 << 0),
        VehicleFlags_Reverse = (1 << 0),
        VehicleFlags_SteerLeft = (1 << 1),
        VehicleFlags_SteerRight = (1 << 2),
        VehicleFlags_Damage = (1 << 4),
        VehicleFlags_DamageLight = (1 << 5),
        VehicleFlags_GetOff = (1 << 19)
    };
}
