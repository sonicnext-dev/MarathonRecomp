#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/Input/ListenerNormal.h>
#include <Sonicteam/Player/State/ICommonContext.h>
#include <Sonicteam/Player/IExportPostureRequestFlag.h>

namespace Sonicteam::Player::State
{
    class FastContext : public ICommonContext, public IExportPostureRequestFlag
    {
    public:
        be<uint32_t> m_Field94;
        be<uint32_t> m_Field98;
        be<uint32_t> m_Field9C;
        be<uint32_t> m_FieldA0;
        be<float> m_FieldA4;
        be<float> m_FieldA8;
        be<uint32_t> m_FieldAC;
        be<uint64_t> m_FieldB0;
        be<uint32_t> m_FieldB8;
        be<float> m_FieldBC;
        be<uint16_t> m_FieldC0;
        be<uint16_t> m_FieldC2;
        be<uint16_t> m_FieldC4;
        be<uint16_t> m_FieldC6;
        be<uint16_t> m_FieldC8;
        be<uint16_t> m_FieldCA;
        be<uint16_t> m_FieldCC;
        be<uint16_t> m_FieldCE;
        uint8_t m_FieldD0;
        uint8_t m_FieldD1;
        be<uint16_t> m_FieldD2;
        boost::shared_ptr<Score> m_spScore;
        boost::shared_ptr<Input::ListenerNormal> m_spInputListenerNormal;
        be<float> m_WalkBorder;             // c_walk_border
        be<float> m_RunAcceleration;        // c_run_acc
        be<float> m_WalkSpeedMax;           // c_walk_speed_max
        be<float> m_RunSpeedMax;            // c_run_speed_max
        be<float> m_BrakeAcceleration;      // c_brake_acc
        be<float> m_BrakeDashPanel;         // c_brake_dashpanel
        be<float> m_JumpRun;                // c_jump_run
        be<float> m_BrakeQuickAcceleration; // c_brake_quick_acc
        be<float> m_JumpSpeed;              // c_jump_speed
        be<float> m_JumpWalk;               // c_jump_walk
        be<float> m_InvincibleTime;         // c_invincible_time
        be<float> m_JumpTimeMin;            // c_jump_time_min
        be<float> m_JumpBrake;              // c_jump_brake
        be<float> m_HomingTime;             // c_homing_time
        be<float> m_HomingSpeed;            // c_homing_spd
        be<float> m_LightDashSpeed;         // c_lightdash_speed
        be<uint32_t> m_Field124;
        be<uint32_t> m_Field128;
        be<uint32_t> m_Field12C;
    };

    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field94, 0x94);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field98, 0x98);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field9C, 0x9C);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldA4, 0xA4);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldA8, 0xA8);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldAC, 0xAC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldB8, 0xB8);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldBC, 0xBC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldC0, 0xC0);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldC2, 0xC2);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldC4, 0xC4);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldC6, 0xC6);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldC8, 0xC8);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldCA, 0xCA);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldCC, 0xCC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldCE, 0xCE);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldD0, 0xD0);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldD1, 0xD1);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_FieldD2, 0xD2);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_spScore, 0xD4);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_spInputListenerNormal, 0xDC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_WalkBorder, 0xE4);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_RunAcceleration, 0xE8);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_WalkSpeedMax, 0xEC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_RunSpeedMax, 0xF0);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_BrakeAcceleration, 0xF4);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_BrakeDashPanel, 0xF8);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_JumpRun, 0xFC);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_BrakeQuickAcceleration, 0x100);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_JumpSpeed, 0x104);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_JumpWalk, 0x108);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_InvincibleTime, 0x10C);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_JumpTimeMin, 0x110);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_JumpBrake, 0x114);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_HomingTime, 0x118);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_HomingSpeed, 0x11C);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_LightDashSpeed, 0x120);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field124, 0x124);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field128, 0x128);
    MARATHON_ASSERT_OFFSETOF(FastContext, m_Field12C, 0x12C);
    MARATHON_ASSERT_SIZEOF(FastContext, 0x130);
}
