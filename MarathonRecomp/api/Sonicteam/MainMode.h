#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/RefSharedPointer.h>

namespace Sonicteam
{
    class MainMode : public SoX::Engine::DocMode
    {
    public:
        enum MainModeState : uint32_t
        {
            MainModeState_SEGALogo = 1,
            MainModeState_SonicTeamLogo,
            MainModeState_CriWareLogo,
            MainModeState_Title,
            MainModeState_LoadSavedData,
            MainModeState_MainMenu,
            MainModeState_LoadArea,
            MainModeState_AdvertiseMovie,
            MainModeState_AdvertiseMovieNext,
            MainModeState_GameShowCharacterSelect,
            MainModeState_ComingSoon,
            MainModeState_SaveSavedData
        };

        be<MainModeState> m_State;
        be<MainModeState> m_NextState;
        MARATHON_INSERT_PADDING(0x14);
        xpointer<SoX::Scenery::World> m_pWorld;
        MARATHON_INSERT_PADDING(0x04);
        boost::shared_ptr<SoX::Scenery::Camera> m_spSelectCamera;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<Task> m_pMainTask;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(MainMode, m_State, 0x50);
    MARATHON_ASSERT_OFFSETOF(MainMode, m_NextState, 0x54);
    MARATHON_ASSERT_OFFSETOF(MainMode, m_pWorld, 0x6C);
    MARATHON_ASSERT_OFFSETOF(MainMode, m_spSelectCamera, 0x74);
    MARATHON_ASSERT_OFFSETOF(MainMode, m_spFrameGP, 0x7C);
    MARATHON_ASSERT_OFFSETOF(MainMode, m_pMainTask, 0x84);
    MARATHON_ASSERT_SIZEOF(MainMode, 0x8C);
}
