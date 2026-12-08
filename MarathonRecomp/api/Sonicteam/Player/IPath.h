#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/PathAnimation/Controller.h>
#include <Sonicteam/Player/Gravity.h>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam::Player
{
    class IPath : public IPlugIn, public IPosturePlugIn, public IFlagCommunicator, public IStepable, public IDynamicLink, public IVariable
    {
    public:
        be<float> m_Field34;
        be<float> m_Field38;
        be<float> m_Field3C;
        be<float> m_Field40;
        SoX::RefSharedPointer<PathAnimation::Controller> m_spPathAnimationController;
        boost::shared_ptr<Gravity> m_spGravity;
    };

    MARATHON_ASSERT_OFFSETOF(IPath, m_Field34, 0x34);
    MARATHON_ASSERT_OFFSETOF(IPath, m_Field38, 0x38);
    MARATHON_ASSERT_OFFSETOF(IPath, m_Field3C, 0x3C);
    MARATHON_ASSERT_OFFSETOF(IPath, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(IPath, m_spPathAnimationController, 0x44);
    MARATHON_ASSERT_OFFSETOF(IPath, m_spGravity, 0x48);
    MARATHON_ASSERT_SIZEOF(IPath, 0x50);
}
