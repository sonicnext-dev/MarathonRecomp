#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Graphics/InstanceModelCommon.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyPhantom.h>
#include <stdx/string.h>

namespace Sonicteam
{
    class MyAnimation;
    class MyModel;
    class VehicleLockOnListener;

    namespace Enemy
    {
        class ShotInfo;
        class ShotParameter;
    }

    namespace SoX::Graphics
    {
        class AnimationHierarchyCommon;
    }

    class VehicleMissileCtrl
    {
    public:
        xpointer<void> m_pVftable;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_MissileType;
        MARATHON_INSERT_PADDING(0x04);
        stdx::string m_ObjectName;
        stdx::string m_ShotName;
        be<float> m_MissileBoxX;
        be<float> m_MissileBoxY;
        be<float> m_MissileBoxZ;
        SoX::RefSharedPointer<Enemy::ShotInfo> m_spShotInfo;
        SoX::RefSharedPointer<Enemy::ShotParameter> m_spShotParameter;
        MARATHON_INSERT_PADDING(0x08);
        be<float> m_Field64;
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<MyPhantom> m_spMyPhantom;
        SoX::RefSharedPointer<VehicleLockOnListener> m_spVehicleLockOnListener;
        SoX::Array<SoX::RefSharedPointer<SoX::Graphics::FrameGP>, 2> m_RightGunFrameGPs;
        SoX::RefSharedPointer<MyModel> m_spRightGunModel;
        SoX::RefSharedPointer<SoX::Graphics::InstanceModelCommon> m_spRightGunInstanceModel;
        SoX::RefSharedPointer<SoX::Scenery::Clump> m_spRightGunClump;
        SoX::RefSharedPointer<MyAnimation> m_spRightGunMotion;
        SoX::RefSharedPointer<SoX::Graphics::AnimationHierarchyCommon> m_spRightGunMotionHierarchy;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spLeftGunFrameGP;
        SoX::RefSharedPointer<MyModel> m_spLeftGunModel;
        SoX::RefSharedPointer<SoX::Graphics::InstanceModelCommon> m_spLeftGunInstanceModel;
        SoX::RefSharedPointer<SoX::Scenery::Clump> m_spLeftGunClump;
        SoX::RefSharedPointer<MyAnimation> m_spLeftGunMotion;
        SoX::RefSharedPointer<SoX::Graphics::AnimationHierarchyCommon> m_spLeftGunMotionHierarchy;
    };

    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_MissileType, 0x08);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_ObjectName, 0x10);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_ShotName, 0x2C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_MissileBoxX, 0x48);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_MissileBoxY, 0x4C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_MissileBoxZ, 0x50);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spShotInfo, 0x54);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spShotParameter, 0x58);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spMyPhantom, 0x6C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spVehicleLockOnListener, 0x70);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_RightGunFrameGPs, 0x74);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spRightGunModel, 0x7C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spRightGunInstanceModel, 0x80);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spRightGunClump, 0x84);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spRightGunMotion, 0x88);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spRightGunMotionHierarchy, 0x8C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunFrameGP, 0x90);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunModel, 0x94);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunInstanceModel, 0x98);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunClump, 0x9C);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunMotion, 0xA0);
    MARATHON_ASSERT_OFFSETOF(VehicleMissileCtrl, m_spLeftGunMotionHierarchy, 0xA4);
    MARATHON_ASSERT_SIZEOF(VehicleMissileCtrl, 0xA8);
}
