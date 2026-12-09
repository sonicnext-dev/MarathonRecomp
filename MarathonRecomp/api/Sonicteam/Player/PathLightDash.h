#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/PathAnimation/Controller.h>
#include <Sonicteam/Player/GroundRayListener.h>
#include <Sonicteam/Player/IExportExternalFlag.h>
#include <Sonicteam/Player/IPath.h>
#include <Sonicteam/Player/IPostureSupportRayTemplate.h>
#include <Sonicteam/Player/LockOn.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/Physics/EntityJointOffset.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class PathLightDash : public IPath, public IPostureSupportRayTemplate<GroundRayListener>, public IExportExternalFlag
    {
    public:
        SoX::RefSharedPointer<PathAnimation::Controller> m_spPathAnimationController;
        be<uint32_t> m_Field6C;
        MARATHON_INSERT_PADDING(0x04);
        be<float> m_Field74;
        be<float> m_Field78;
        SoX::Math::Vector m_Field80;
        be<float> m_Field90;
        SoX::Math::Vector m_FieldA0;
        be<uint32_t> m_FieldB0;
        MARATHON_INSERT_PADDING(0x0C);
        SoX::Physics::EntityJointOffset m_EntityJointOffset;
        MARATHON_INSERT_PADDING(0x08);
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        be<uint32_t> m_Field12C;
        boost::shared_ptr<LockOn> m_spLockOn;
        MARATHON_INSERT_PADDING(0x18);
    };

    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_spPathAnimationController, 0x68);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field6C, 0x6C);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field74, 0x74);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field78, 0x78);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_FieldA0, 0xA0);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_FieldB0, 0xB0);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_EntityJointOffset, 0xC0);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_spRootFrame, 0x128);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_Field12C, 0x12C);
    MARATHON_ASSERT_OFFSETOF(PathLightDash, m_spLockOn, 0x130);
    MARATHON_ASSERT_SIZEOF(PathLightDash, 0x150);
}
