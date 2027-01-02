#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Audio/Player.h>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Graphics/FrameSynchronizer.h>
#include <Sonicteam/SoX/Input/Listener.h>
#include <Sonicteam/SoX/Input/Manager.h>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/Scenery/CameraType.h>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SoX/Thread.h>
#include <Sonicteam/Debug3DFont.h>
#include <Sonicteam/DocState.h>
#include <Sonicteam/DownloadContext.h>
#include <Sonicteam/GameRule/Context.h>
#include <Sonicteam/ImageFilterCollection.h>
#include <Sonicteam/MyGraphicsDevice.h>
#include <Sonicteam/NamedTask.h>
#include <Sonicteam/PostprocessController.h>
#include <Sonicteam/RenderTargetContainer.h>
#include <Sonicteam/SceneParamManager.h>
#include <Sonicteam/SFXAgent.h>
#include <Sonicteam/ShaderContainer.h>
#include <Sonicteam/StateMainMode.h>
#include <Sonicteam/TextBook.h>
#include <stdx/string.h>

namespace Sonicteam
{
    class DocMarathon : public SoX::Engine::Doc
    {
    public:
        struct Vftable : Doc::Vftable
        {
            be<uint32_t> fpGetGraphicsDevice;
            be<uint32_t> fpGetFrameSynchronizer;
            be<uint32_t> fpGetCamera;
            MARATHON_INSERT_PADDING(0x08);
            be<uint32_t> fpGetMainCamera;
            be<uint32_t> fpGetParticleManager;
            be<uint32_t> fpGetInputManager;
            MARATHON_INSERT_PADDING(0x08);
            be<uint32_t> fpAttachInputListener;
            be<uint32_t> fpGetShaderContainer;
            be<uint32_t> fpGetRenderTargetContainer;
            be<uint32_t> fpGetSFXAgent;
            be<uint32_t> fpGetImageFilterCollection;
            be<uint32_t> fpGetPostprocessController;
            be<uint32_t> fpGetUpdateCount;
            be<uint32_t> fpGetAudioPlayer;
            be<uint32_t> fpSetDocState;
            be<uint32_t> fpGetDebug3DFont;
            be<uint32_t> fpGetSceneParamManager;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpGetTextBookContext;
            MARATHON_INSERT_PADDING(0x28);
            be<uint32_t> fpSkipFrame;
            be<uint32_t> fpSetPause;
            be<uint32_t> fpChangeArea;
            MARATHON_INSERT_PADDING(0x08);
            be<uint32_t> fpSetMaxTimeStep;
            be<uint32_t> fpGetVFrame;
            be<uint32_t> fpSetVFrame;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpGetGameRuleContext;
            be<uint32_t> fpSetGameRuleContext;
            be<uint32_t> fpGetTaskLayer;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpGetThreads;
            be<uint32_t> fpSetLoading;
            MARATHON_INSERT_PADDING(0x3C);
            be<uint32_t> fpSetSaveFlag;
            be<uint32_t> fpGetSaveFlag;
            be<uint32_t> fpGetLanguageName;
            MARATHON_INSERT_PADDING(0x10);
            be<uint32_t> fpGetDownloadContext;
            MARATHON_INSERT_PADDING(0x0C);
            be<uint32_t> fpSetPrimaryPeripheralID;
            be<uint32_t> fpGetPrimaryPeripheralID;
            be<uint32_t> fpSetPeripheralID;
            be<uint32_t> fpGetPeripheralID;
            MARATHON_INSERT_PADDING(0x14);
            be<uint32_t> fpSetShaderQuality;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpSetMainMode;
        };

        enum TaskLayer : uint32_t
        {
            TaskLayer_Root,
            TaskLayer_Debug,
            TaskLayer_PrepareMain,
            TaskLayer_Main,
            TaskLayer_Particle,
            TaskLayer_NonStopTask,
            TaskLayer_HeadUpDisplay,
            TaskLayer_PrepareRender
        };

        enum ShaderQuality : uint32_t
        {
            ShaderQuality_High,
            ShaderQuality_Low
        };

        MyGraphicsDevice* GetGraphicsDevice()
        {
            return GuestToHostFunction<MyGraphicsDevice*>(static_cast<Vftable*>(m_pVftable.get())->fpGetGraphicsDevice, this);
        }

        SoX::Graphics::FrameSynchronizer* GetFrameSynchronizer()
        {
            return GuestToHostFunction<SoX::Graphics::FrameSynchronizer*>(static_cast<Vftable*>(m_pVftable.get())->fpGetFrameSynchronizer, this);
        }

        boost::shared_ptr<SoX::Scenery::Camera> GetCamera(const std::underlying_type_t<SoX::Scenery::CameraType> in_type, const uint32_t in_screenIndex = 0)
        {
            auto result = guest_stack_var<boost::shared_ptr<SoX::Scenery::Camera>>();

            GuestToHostFunction<void*>(static_cast<Vftable*>(m_pVftable.get())->fpGetCamera, result.get(), this, in_type, in_screenIndex);

            return *result;
        }

        boost::shared_ptr<SoX::Scenery::Camera> GetMainCamera(const uint32_t in_screenIndex = 0)
        {
            auto result = guest_stack_var<boost::shared_ptr<SoX::Scenery::Camera>>();

            GuestToHostFunction<void*>(static_cast<Vftable*>(m_pVftable.get())->fpGetMainCamera, result.get(), this, in_screenIndex);

            return *result;
        }

        void* GetParticleManager()
        {
            return GuestToHostFunction<void*>(static_cast<Vftable*>(m_pVftable.get())->fpGetParticleManager, this);
        }

        SoX::Input::Manager* GetInputManager(const uint32_t in_peripheralId = 0)
        {
            return GuestToHostFunction<SoX::Input::Manager*>(static_cast<Vftable*>(m_pVftable.get())->fpGetInputManager, this, in_peripheralId);
        }

        void AttachInputListener(const SoX::Input::Listener* in_pListener, const uint32_t in_peripheralId = 0)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpAttachInputListener, this, in_pListener, in_peripheralId);
        }

        ShaderContainer* GetShaderContainer()
        {
            return GuestToHostFunction<ShaderContainer*>(static_cast<Vftable*>(m_pVftable.get())->fpGetShaderContainer, this);
        }

        RenderTargetContainer* GetRenderTargetContainer()
        {
            return GuestToHostFunction<RenderTargetContainer*>(static_cast<Vftable*>(m_pVftable.get())->fpGetRenderTargetContainer, this);
        }

        SFXAgent* GetSFXAgent()
        {
            return GuestToHostFunction<SFXAgent*>(static_cast<Vftable*>(m_pVftable.get())->fpGetSFXAgent, this);
        }

        ImageFilterCollection* GetImageFilterCollection()
        {
            return GuestToHostFunction<ImageFilterCollection*>(static_cast<Vftable*>(m_pVftable.get())->fpGetImageFilterCollection, this);
        }

        PostprocessController* GetPostprocessController()
        {
            return GuestToHostFunction<PostprocessController*>(static_cast<Vftable*>(m_pVftable.get())->fpGetPostprocessController, this);
        }

        uint32_t GetUpdateCount()
        {
            return GuestToHostFunction<uint32_t>(static_cast<Vftable*>(m_pVftable.get())->fpGetUpdateCount, this);
        }

        boost::shared_ptr<SoX::Audio::Player> GetAudioPlayer()
        {
            auto result = guest_stack_var<boost::shared_ptr<SoX::Audio::Player>>();

            GuestToHostFunction<void*>(static_cast<Vftable*>(m_pVftable.get())->fpGetAudioPlayer, result.get(), this);

            return *result;
        }

        DocMarathon* SetDocState(DocState* in_pDocState)
        {
            return GuestToHostFunction<DocMarathon*>(static_cast<Vftable*>(m_pVftable.get())->fpSetDocState, this, in_pDocState);
        }

        Debug3DFont* GetDebug3DFont()
        {
            return GuestToHostFunction<Debug3DFont*>(static_cast<Vftable*>(m_pVftable.get())->fpGetDebug3DFont, this);
        }

        SceneParamManager* GetSceneParamManager()
        {
            return GuestToHostFunction<SceneParamManager*>(static_cast<Vftable*>(m_pVftable.get())->fpGetSceneParamManager, this);
        }

        TextBook::TextBookContext* GetTextBookContext()
        {
            return GuestToHostFunction<TextBook::TextBookContext*>(static_cast<Vftable*>(m_pVftable.get())->fpGetTextBookContext, this);
        }

        void SkipFrame()
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSkipFrame, this);
        }

        void SetPause(bool in_isPaused)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetPause, this, in_isPaused);
        }

        void ChangeArea(const char* in_pName)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpChangeArea, this, name.get());
        }

        void SetMaxTimeStep(bool in_enabled, double in_timeStep)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetMaxTimeStep, this, in_enabled, in_timeStep);
        }

        bool GetVFrame()
        {
            return GuestToHostFunction<bool>(static_cast<Vftable*>(m_pVftable.get())->fpGetVFrame, this);
        }

        void SetVFrame(bool in_enabled, bool in_commitToRegistry = false)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetVFrame, this, in_enabled, in_commitToRegistry);
        }

        GameRule::Context* GetGameRuleContext()
        {
            return GuestToHostFunction<GameRule::Context*>(static_cast<Vftable*>(m_pVftable.get())->fpGetGameRuleContext, this);
        }

        void SetGameRuleContext(SoX::RefSharedPointer<GameRule::Context> in_spGameRuleContext)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetGameRuleContext, this, in_spGameRuleContext.Get());
        }

        NamedTask* GetTaskLayer(const TaskLayer in_taskLayer)
        {
            return GuestToHostFunction<NamedTask*>(static_cast<Vftable*>(m_pVftable.get())->fpGetTaskLayer, this, in_taskLayer);
        }

        SoX::LinkedList<SoX::Thread>* GetThreads()
        {
            return GuestToHostFunction<SoX::LinkedList<SoX::Thread>*>(static_cast<Vftable*>(m_pVftable.get())->fpGetThreads, this);
        }

        void SetLoading(bool in_isLoading)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetLoading, this, in_isLoading);
        }

        /// 
        /// Sets a named flag in the current save data.
        /// 
        /// Supported flags:
        /// - `subtitle`: determines whether subtitles are enabled.
        /// 
        /// @param in_pName The name of the flag.
        /// @param in_value The value of the flag.
        /// 
        void SetSaveFlag(const char* in_pName, const uint32_t in_value)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetSaveFlag, this, name.get(), in_value);
        }

        /// 
        /// Gets a named flag in the current save data.
        /// 
        /// Supported flags:
        /// - `subtitle`: determines whether subtitles are enabled.
        /// 
        /// @param in_pName The name of the flag.
        /// 
        /// @returns The value of the specified flag.
        /// 
        uint32_t GetSaveFlag(const char* in_pName)
        {
            auto name = guest_stack_var<stdx::string>(in_pName);

            return GuestToHostFunction<uint32_t>(static_cast<Vftable*>(m_pVftable.get())->fpGetSaveFlag, this, name.get());
        }

        const char* GetLanguageName()
        {
            return GuestToHostFunction<const char*>(static_cast<Vftable*>(m_pVftable.get())->fpGetLanguageName, this);
        }

        DownloadContext* GetDownloadContext()
        {
            return GuestToHostFunction<DownloadContext*>(static_cast<Vftable*>(m_pVftable.get())->fpGetDownloadContext, this);
        }

        void SetPrimaryPeripheralID(const uint32_t in_peripheralId)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetPrimaryPeripheralID, this, in_peripheralId);
        }

        uint32_t GetPrimaryPeripheralID()
        {
            return GuestToHostFunction<uint32_t>(static_cast<Vftable*>(m_pVftable.get())->fpGetPrimaryPeripheralID, this);
        }

        void SetPeripheralID(const uint32_t in_userIndex, const uint32_t in_peripheralId)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetPeripheralID, this, in_userIndex, in_peripheralId);
        }

        uint32_t GetPeripheralID(const uint32_t in_userIndex)
        {
            return GuestToHostFunction<uint32_t>(static_cast<Vftable*>(m_pVftable.get())->fpGetPeripheralID, this, in_userIndex);
        }

        void SetShaderQuality(const ShaderQuality in_quality)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpSetShaderQuality, this, in_quality);
        }

        DocMarathon* SetMainMode()
        {
            return GuestToHostFunction<DocMarathon*>(static_cast<Vftable*>(m_pVftable.get())->fpSetMainMode, this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetGraphicsDevice, 0x0C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetFrameSynchronizer, 0x10);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetCamera, 0x14);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetMainCamera, 0x20);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetParticleManager, 0x24);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetShaderContainer, 0x38);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetRenderTargetContainer, 0x3C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetSFXAgent, 0x40);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetImageFilterCollection, 0x44);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetPostprocessController, 0x48);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetUpdateCount, 0x4C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetAudioPlayer, 0x50);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetDocState, 0x54);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetDebug3DFont, 0x58);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetSceneParamManager, 0x5C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetTextBookContext, 0x64);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSkipFrame, 0x90);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetPause, 0x94);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpChangeArea, 0x98);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetMaxTimeStep, 0xA4);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetVFrame, 0xA8);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetVFrame, 0xAC);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetGameRuleContext, 0xB4);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetGameRuleContext, 0xB8);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetTaskLayer, 0xBC);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetThreads, 0xC4);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetLoading, 0xC8);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetSaveFlag, 0x108);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetSaveFlag, 0x10C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetLanguageName, 0x110);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetDownloadContext, 0x124);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetPrimaryPeripheralID, 0x134);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetPrimaryPeripheralID, 0x138);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetPeripheralID, 0x13C);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpGetPeripheralID, 0x140);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetShaderQuality, 0x158);
    MARATHON_ASSERT_OFFSETOF(DocMarathon::Vftable, fpSetMainMode, 0x160);
    MARATHON_ASSERT_SIZEOF(DocMarathon::Vftable, 0x164);
    
    MARATHON_ASSERT_SIZEOF(DocMarathon, 0x5C);
}
