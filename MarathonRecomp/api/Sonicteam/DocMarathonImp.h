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
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/ArcHandle.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SoX/Thread.h>
#include <Sonicteam/Debug3DFont.h>
#include <Sonicteam/DocMarathon.h>
#include <Sonicteam/DocState.h>
#include <Sonicteam/DownloadContext.h>
#include <Sonicteam/GameRootTask.h>
#include <Sonicteam/ImageFilterCollection.h>
#include <Sonicteam/MyGraphicsCommonFactory.h>
#include <Sonicteam/MyGraphicsDevice.h>
#include <Sonicteam/NamedTask.h>
#include <Sonicteam/PackageBinary.h>
#include <Sonicteam/PostprocessController.h>
#include <Sonicteam/RenderTargetContainer.h>
#include <Sonicteam/SaveData.h>
#include <Sonicteam/SceneCollection.h>
#include <Sonicteam/SceneParamManager.h>
#include <Sonicteam/SFXAgent.h>
#include <Sonicteam/ShaderContainer.h>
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

                bool Update()
                {
                    return GuestToHostFunction<int>(sub_8260F168, this);
                }
            };

            class MyCueAdx : public MyCue, public MyCueAttenuate
            {
            public:
                MARATHON_INSERT_PADDING(0x0C);
                be<float> m_Field50;
                be<float> m_Field54;
                SoX::RefSharedPointer<sonicXmaPlayer> m_spXmaPlayer;
                bool m_IsPaused;
            };
        };

        enum UpdateFlags : uint32_t
        {
            UpdateFlags_None = (0 << 0),
            UpdateFlags_Pause = (1 << 0),
            UpdateFlags_PauseChanged = (1 << 1),
            UpdateFlags_SkipFrame = (1 << 2)
        };

        xpointer<DocState> m_pDocState;
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
        xpointer<SceneParamManager> m_pSceneParamManager;
        boost::shared_ptr<SceneCollection<SoX::Scenery::World>> m_spWorlds;
        SceneCollection<SoX::Scenery::Camera> m_Cameras;
        SoX::Graphics::FrameSynchronizer m_FrameSynchronizer;
        stdx::vector<boost::shared_ptr<SoX::Input::Manager>> m_InputManagers;
        SoX::Engine::View m_View;
        MARATHON_INSERT_PADDING(0x10);
        boost::shared_ptr<SoX::Audio::Player> m_spAudioPlayer;
        bool m_VFrame;
        bool m_SkipFrame;
        bool m_NotUseParticle;
        bool m_EnableGE1Particle;
        xpointer<ShaderContainer> m_pShaderContainer;
        xpointer<RenderTargetContainer> m_pRenderTargetContainer;
        xpointer<SFXAgent> m_pSFXAgent;
        xpointer<ImageFilterCollection> m_pImageFilterCollection;
        xpointer<PostprocessController> m_pPostprocessController;
        be<float> m_MaxTimeStep;
        be<uint32_t> m_UpdateFlags;
        be<float> m_PauseTimeStep;
        be<uint32_t> m_UpdateCount;
        xpointer<SoX::LinkedList<SoX::Thread>> m_pThreadsA;
        xpointer<SoX::LinkedList<SoX::Thread>> m_pThreadsB;
        MARATHON_INSERT_PADDING(0x08);
        xpointer<Debug3DFont> m_pDebug3DFont;
        boost::shared_ptr<MyGraphicsCommonFactory> m_spGraphicsCommonFactory;
        MARATHON_INSERT_PADDING(0x240);
        SoX::RefSharedPointer<GameRule::Context> m_spGameRuleContext;
        MARATHON_INSERT_PADDING(0x2C);
        xpointer<void> m_pParticleManager;
        MARATHON_INSERT_PADDING(0x04);
        xpointer<TextBook::TextBookContext> m_pTextBookContext;
        bool m_IsLoading;
        xpointer<SoX::Thread> m_pMainThread;
        xpointer<GameRootTask> m_pGameRootTask;
        xpointer<NamedTask> m_pTLDebug;
        xpointer<NamedTask> m_pTLPrepareMain;
        xpointer<NamedTask> m_pTLMain;
        xpointer<NamedTask> m_pTLParticle;
        xpointer<NamedTask> m_pTLNonStopTask;
        xpointer<NamedTask> m_pTLHeadUpDisplay;
        xpointer<NamedTask> m_pTLPrepareRender;
        MARATHON_INSERT_PADDING(0x04);
        SaveData m_SaveData;
        SaveData m_SaveDataBackup;
        DownloadContext m_DownloadContext;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_PrimaryPeripheralID;
        SoX::Array<be<uint32_t>, 4> m_PeripheralIDs;
        SoX::RefSharedPointer<SoX::ArcHandle> m_spShaderArcHandle;
        stdx::vector<SoX::RefSharedPointer<SoX::ArcHandle>> m_ArcHandles;
        SoX::RefSharedPointer<PackageBinary> m_spArchivePackage;
        MARATHON_INSERT_PADDING(0x0C);
        SoX::RefSharedPointer<SoX::ArcHandle> m_spCacheArcHandle;
        SoX::RefSharedPointer<SoX::ArcHandle> m_spParticleDataArcHandle;

        SoX::Input::Manager* GetUserInputManager(uint32_t in_userIndex = 0)
        {
            if (in_userIndex >= m_PeripheralIDs.Capacity())
                in_userIndex = 0;

            return m_InputManagers[m_PeripheralIDs[in_userIndex]].get();
        }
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
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spWorlds, 0x68);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_Cameras, 0x70);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_FrameSynchronizer, 0x80);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_InputManagers, 0x9C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_View, 0xAC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spAudioPlayer, 0xC8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_VFrame, 0xD0);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_SkipFrame, 0xD1);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_NotUseParticle, 0xD2);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_EnableGE1Particle, 0xD3);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pRenderTargetContainer, 0xD8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pSFXAgent, 0xDC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pPostprocessController, 0xE4);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_MaxTimeStep, 0xE8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_UpdateFlags, 0xEC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_PauseTimeStep, 0xF0);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_UpdateCount, 0xF4);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pThreadsA, 0xF8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pThreadsB, 0xFC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pDebug3DFont, 0x108);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spGraphicsCommonFactory, 0x10C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spGameRuleContext, 0x354);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pParticleManager, 0x384);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTextBookContext, 0x38C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_IsLoading, 0x390);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pMainThread, 0x394);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pGameRootTask, 0x398);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLDebug, 0x39C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLPrepareMain, 0x3A0);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLMain, 0x3A4);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLParticle, 0x3A8);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLNonStopTask, 0x3AC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLHeadUpDisplay, 0x3B0);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_pTLPrepareRender, 0x3B4);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_SaveData, 0x3BC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_SaveDataBackup, 0x2AFCC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_DownloadContext, 0x55BDC);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_PrimaryPeripheralID, 0x55C28);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_PeripheralIDs, 0x55C2C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spShaderArcHandle, 0x55C3C);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_ArcHandles, 0x55C40);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spArchivePackage, 0x55C50);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spCacheArcHandle, 0x55C60);
    MARATHON_ASSERT_OFFSETOF(DocMarathonImp, m_spParticleDataArcHandle, 0x55C64);
    MARATHON_ASSERT_SIZEOF(DocMarathonImp, 0x55C68);
}
