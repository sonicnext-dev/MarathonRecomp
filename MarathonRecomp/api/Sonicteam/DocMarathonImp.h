#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/GameRule/Context.h>
#include <Sonicteam/SoX/Audio/Cue.h>
#include <Sonicteam/SoX/Audio/ObjectManager.h>
#include <Sonicteam/SoX/Audio/Player.h>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Engine/View.h>
#include <Sonicteam/SoX/Graphics/FrameSynchronizer.h>
#include <Sonicteam/SoX/Input/Manager.h>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SoX/Thread.h>
#include <Sonicteam/DocMarathon.h>
#include <Sonicteam/DocState.h>
#include <Sonicteam/DownloadContext.h>
#include <Sonicteam/MyGraphicsDevice.h>
#include <Sonicteam/PostprocessController.h>
#include <Sonicteam/RaderMapManager.h>
#include <Sonicteam/RenderTargetContainer.h>
#include <Sonicteam/SceneCollection.h>
#include <Sonicteam/SceneParamManager.h>
#include <Sonicteam/SFXAgent.h>
#include <Sonicteam/sonicXmaPlayer.h>
#include <Sonicteam/TextBook.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class DocMarathonImp : public DocMarathon
    {
    public:
        class AudioPlayerXenon : public SoX::Audio::ObjectManager
        {
        public:
            class MyCue : public SoX::Audio::Cue {};
            
            class MyCueAttenuate
            {
            public:
                be<float> m_Time;
                be<float> m_FadeOutRate;
                be<float> m_FadeInRate;
                be<float> m_MinVolume;
                be<float> m_MaxVolume;
                bool m_IsFadeOut;
                MARATHON_INSERT_PADDING(0x03);
            };

            class MyCueAdx : public MyCue, public MyCueAttenuate
            {
            public:
                MARATHON_INSERT_PADDING(0x0C);
                be<float> m_Field50;
                be<float> m_Field54;
                SoX::RefSharedPointer<sonicXmaPlayer> m_spXmaPlayer;
                bool m_IsPaused;
                MARATHON_INSERT_PADDING(0x03);
            };
        };

        xpointer<DocState> m_pDocState;
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
        xpointer<SceneParamManager> m_pSceneParamManager;
        MARATHON_INSERT_PADDING(0x08);
        SceneCollection<SoX::Scenery::Camera> m_Cameras;
        SoX::Graphics::FrameSynchronizer m_FrameSynchronizer;
        stdx::vector<boost::shared_ptr<SoX::Input::Manager>> m_InputManagers;
        SoX::Engine::View m_View;
        MARATHON_INSERT_PADDING(0x10);
        boost::shared_ptr<SoX::Audio::Player> m_spAudioPlayer;
        bool m_VFrame;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<RenderTargetContainer> m_pRenderTargetContainer;
        xpointer<SFXAgent> m_pSFXAgent;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<PostprocessController> m_pPostprocessController;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_PauseFlags;
        MARATHON_INSERT_PADDING(0x08);
        xpointer<SoX::LinkedList<SoX::Thread>> m_pThreads;
        MARATHON_INSERT_PADDING(0x258);
        SoX::RefSharedPointer<GameRule::Context> m_spGameRuleContext;
        MARATHON_INSERT_PADDING(0x2C);
        xpointer<void> m_pParticleManager;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<TextBook::TextBookContext> m_pTextBookContext;
        bool m_IsLoading;
        xpointer<SoX::Thread> m_pMainThread;
        MARATHON_INSERT_PADDING(0x15C0);
        xpointer<RaderMapManager> m_pRaderMapManager;
        MARATHON_INSERT_PADDING(0x54280);
        DownloadContext m_DownloadContext;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_P1PadID;
        SoX::Array<be<uint32_t>, 4> m_PadIDs;
        MARATHON_INSERT_PADDING(0x2C);
    };

    MARATHON_ASSERT_SIZEOF(DocMarathonImp::AudioPlayerXenon::MyCue, 0x2C);

    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_Time, 0x00);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_FadeOutRate, 0x04);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_FadeInRate, 0x08);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_MinVolume, 0x0C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_MaxVolume, 0x10);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, m_IsFadeOut, 0x14);
    MARATHON_ASSERT_SIZEOF(DocMarathonImp::AudioPlayerXenon::MyCueAttenuate, 0x18);

    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAdx, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAdx, m_Field54, 0x54);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAdx, m_spXmaPlayer, 0x58);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp::AudioPlayerXenon::MyCueAdx, m_IsPaused, 0x5C);
    MARATHON_ASSERT_SIZEOF(DocMarathonImp::AudioPlayerXenon::MyCueAdx, 0x60);

    MARATHON_ASSERT_SIZEOF(DocMarathonImp::AudioPlayerXenon, 0x04);

    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pDocState, 0x5C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pGraphicsDevice, 0x60);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pSceneParamManager, 0x64);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_Cameras, 0x70);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_FrameSynchronizer, 0x80);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_InputManagers, 0x9C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_View, 0xAC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spAudioPlayer, 0xC8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_VFrame, 0xD0);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pRenderTargetContainer, 0xD8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pSFXAgent, 0xDC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pPostprocessController, 0xE4);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_PauseFlags, 0xEC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pThreads, 0xF8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spGameRuleContext, 0x354);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pParticleManager, 0x384);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTextBookContext, 0x38C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_IsLoading, 0x390);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pMainThread, 0x394);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pRaderMapManager, 0x1958);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_DownloadContext, 0x55BDC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_P1PadID, 0x55C28);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_PadIDs, 0x55C2C);
    MARATHON_ASSERT_SIZEOF(DocMarathonImp, 0x55C68);
}
