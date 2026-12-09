#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/Input/ListenerVehicle.h>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/ActorManager.h>

namespace Sonicteam::Player
{
    class PostureRodeo : public IPlugIn, public IPosturePlugIn, public IFlagCommunicator, public IStepable, public IDynamicLink
    {
    public:
        uint8_t m_Field30;
        SoX::Math::Vector m_Field40;
        SoX::Math::Vector m_Field50;
        be<uint32_t> m_Field60;
        be<uint32_t> m_Field64;
        boost::shared_ptr<ActorManager> m_spActorManager;
        boost::shared_ptr<Input::ListenerVehicle> m_spInputListenerVehicle;
        boost::shared_ptr<IVariable> m_spPathLightDashVariable;
    };

    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_Field30, 0x30);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_Field60, 0x60);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_spActorManager, 0x68);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_spInputListenerVehicle, 0x70);
    MARATHON_ASSERT_OFFSETOF(PostureRodeo, m_spPathLightDashVariable, 0x78);
    MARATHON_ASSERT_SIZEOF(PostureRodeo, 0x80);
}
