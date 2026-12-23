#include "app.h"
#include <gpu/imgui/imgui_snapshot.h>
#include <gpu/video.h>
#include <hid/message/messages.h>
#include <hid/hid.h>
#include <install/installer.h>
#include <kernel/function.h>
#include <kernel/memory.h>
#include <os/process.h>
#include <os/logger.h>
#include <patches/audio_patches.h>
#include <patches/patches.h>
#include <ui/game_window.h>
#include <user/config.h>
#include <user/paths.h>
#include <user/registry.h>
#include <utils/host_thread.h>
#include <utils/message_box.h>
#include <xxHashMap.h>

static AppMarathonRecomp* g_pApp{};
static uint32_t g_MainThreadID = HostThread::GetCurrentID();

void AppMarathonRecomp::Restart(const std::vector<std::string> in_args)
{
    LOGN("Restarting...");
    os::process::StartProcess(os::process::GetExecutablePath(), in_args, os::process::GetWorkingDirectory());
    Exit();
}

void AppMarathonRecomp::Exit()
{
    LOGN("Exiting...");

    Config::Save();

#ifdef _WIN32
    timeEndPeriod(1);
#endif

    if (const auto pApp = GetInstance())
    {
        // Exit application loop gracefully.
        pApp->m_Flags |= ApplicationFlags_Exit;
    }
    else
    {
        std::_Exit(0);
    }
}

void AppMarathonRecomp::CheckIntegrity(const IntegrityCheckType in_type)
{
    if (in_type != IntegrityCheckType::UserRequest)
    {
        std::string msg{};

        if (in_type == IntegrityCheckType::GameDataError)
            msg = Localise("IntegrityCheck_GameError");
        else if (in_type == IntegrityCheckType::DLCDataError)
            msg = Localise("IntegrityCheck_DLCError");

        SimpleMessageBox::Show(MessageType::Error, msg);
    }

    Journal journal{};
    double lastProgressMiB{};
    double lastTotalMiB{};

    Installer::checkInstallIntegrity(GetGamePath(), journal, [&]()
    {
        constexpr auto MiBDivisor = 1024.0 * 1024.0;
        constexpr auto MiBProgressThreshold = 128.0;

        const auto progressMiB = double(journal.progressCounter) / MiBDivisor;
        const auto totalMiB = double(journal.progressTotal) / MiBDivisor;

        if (journal.progressCounter > 0)
        {
            if ((progressMiB - lastProgressMiB) > MiBProgressThreshold)
            {
                LOGFN("Checking files: {:.2f} MiB / {:.2f} MiB", progressMiB, totalMiB);
                lastProgressMiB = progressMiB;
            }
        }
        else
        {
            if ((totalMiB - lastTotalMiB) > MiBProgressThreshold)
            {
                LOGFN("Scanning files: {:.2f} MiB", totalMiB);
                lastTotalMiB = totalMiB;
            }
        }

        return true;
    });

    if (journal.lastResult == Journal::Result::Success)
    {
        SimpleMessageBox::Show(MessageType::Info, Localise("IntegrityCheck_Success"));
        Exit();
    }
    else
    {
        char msg[512]{};
        snprintf(msg, sizeof(msg), Localise("IntegrityCheck_Failed").c_str(), journal.lastErrorMessage.c_str());

        const std::vector options = { Localise("Common_Yes"), Localise("Common_No") };

        int buttonId{};
        ChoiceMessageBox::Show(MessageType::Error, msg, options, &buttonId);

        if (buttonId == 0)
            Restart({ in_type == IntegrityCheckType::DLCDataError ? "--install-dlc" : "--install" });
        else
            Exit();
    }
}

void App_Alloc(PPCRegister& r3)
{
    r3.u32 = g_memory.MapVirtual(Guest_New(sizeof(AppMarathonRecomp)));
}

// Sonicteam::AppMarathon::AppMarathon
PPC_FUNC_IMPL(__imp__sub_8262A568);
PPC_FUNC(sub_8262A568)
{
    const auto pApp = reinterpret_cast<AppMarathonRecomp*>(base + ctx.r3.u32);

    memset(pApp, 0, sizeof(AppMarathonRecomp));

    Sonicteam::Globals::Init();
    Registry::Save();

    struct RenderConfig
    {
        be<uint32_t> Width;
        be<uint32_t> Height;
        be<uint32_t> VertexShaderGPRCount;
        be<uint32_t> PixelShaderGPRCount;
        be<uint32_t> Field10;
    };

    const auto pRenderConfig = reinterpret_cast<RenderConfig*>(base + ctx.r4.u32);
    pRenderConfig->Width = Video::s_viewportWidth;
    pRenderConfig->Height = Video::s_viewportHeight;

    LOGFN_UTILITY("Changed resolution: {}x{}", pRenderConfig->Width.get(), pRenderConfig->Height.get());

    const auto pAudioEngine = Sonicteam::AudioEngineXenon::GetInstance();
    pAudioEngine->m_MusicVolume = Config::MusicVolume;
    pAudioEngine->m_EffectsVolume = Config::EffectsVolume;

    Video::StartPipelinePrecompilation();

    __imp__sub_8262A568(ctx, base);

    g_pApp = pApp;

    pApp->m_IsReturningToTitle = pApp->ms_BootDirectlyToTitle || Config::BootDirectlyToTitle;

    ImFontAtlasSnapshot::Init();
    InitPatches();
}

AppMarathonRecomp* AppMarathonRecomp::GetInstance()
{
    return g_pApp;
}

void AppMarathonRecomp::Update()
{
    const auto deltaTime = GetDeltaTime();

    ms_DeltaTime = deltaTime;
    ms_Time += deltaTime;

    if (HostThread::GetCurrentID() == g_MainThreadID)
    {
        SDL_PumpEvents();
        SDL_FlushEvents(SDL_EVENT_FIRST, SDL_EVENT_LAST);

        GameWindow::Update();
    }

    AudioPatches::Update(deltaTime);
}

// Sonicteam::AppMarathon is stack allocated and run inline.
// This redirects the primary Run function to use our heap
// allocated instance instead, should we need to extend it.
void App_Run_RedirectToAppMarathonRecomp(PPCRegister& r3)
{
    r3.u32 = g_memory.MapVirtual(g_pApp);
}

void App_Run_PreUpdate(PPCRegister& r31)
{
    const auto pApp = reinterpret_cast<AppMarathonRecomp*>(g_memory.Translate(r31.u32));

    Video::WaitOnSwapChain();
    Video::BeginCpuFrame();

    pApp->Update();
}

void App_Run_PostUpdate(PPCRegister& r31)
{
    const auto pApp = reinterpret_cast<AppMarathonRecomp*>(g_memory.Translate(r31.u32));

    if (const auto pDoc = pApp->m_pDoc)
    {
        const auto isPaused = (pDoc->m_UpdateFlags.get() & Sonicteam::DocMarathonImp::UpdateFlags_Pause) != 0;

        if (isPaused)
        {
            static std::array<XXH64_hash_t, 7> pauseTaskUpdates =
            {
                HashStr("Cameraman"),                  // Required for camera aspect ratio.
                HashStr("FrameSynchronizerTask"),      // Required for frames.
                HashStr("HintWindowTask"),             // Required for hint window animations for "Restore Pause Mission Text".
                HashStr("HUDMessageWindow"),           // Required for message window animations for "Restore Pause Mission Text".
                HashStr("ReflectionManager"),          // Required for reflection cameras.
                HashStr("ResumeWorkerThreadTask"),     // Required for render tasks.
                HashStr("UpdateResourceInFrustumTask") // Required for actors.
            };
            
            // Update visual tasks for resizing buffers on pause.
            pDoc->m_pRootTask->WalkTasks([](Sonicteam::SoX::Engine::Task* in_pTask) -> bool
            {
                if ((in_pTask->m_TaskFlags & Sonicteam::SoX::Engine::Task::TaskFlags_Update) != 0)
                    return true;
            
                const auto taskNameHash = HashStr(in_pTask->GetName());

                if (std::find(pauseTaskUpdates.begin(), pauseTaskUpdates.end(), taskNameHash) != pauseTaskUpdates.end())
                    in_pTask->Update();
            
                return true;
            });
        }

        const auto pHidManager = HID::GetManager();

        if (const auto pGame = pApp->GetGame())
        {
            switch (pGame->m_State)
            {
                case Sonicteam::GameImp::GameState_Stage:
                case Sonicteam::GameImp::GameState_Quit:
                    pHidManager->BroadcastMessage<HID::MsgSetMouseCapture>(!isPaused);
                    break;

                default:
                    pHidManager->BroadcastMessage<HID::MsgSetMouseCapture>(false);
                    break;
            }
        }
        else
        {
            pHidManager->BroadcastMessage<HID::MsgSetMouseCapture>(false);
        }
    }

    Video::EndCpuFrame();
}

// Sonicteam::SoX::ApplicationXenon::ProcessMessage
PPC_FUNC_IMPL(__imp__sub_825B2400);
PPC_FUNC(sub_825B2400)
{
    const auto pApp = reinterpret_cast<AppMarathonRecomp*>(base + ctx.r3.u32);
    const auto messageId = ctx.r4.u32;

    auto& rParam0 = ctx.r5.u32;
    auto& rParam1 = ctx.r6.u32;

    if (messageId == Sonicteam::SoX::ApplicationMessageXenon_ReadProfileSettings && rParam0 != 0)
    {
        // Reassign user that pressed start as the primary user.
        HID::GetManager()->ProcessMessage<HID::MsgChangeUser>(rParam0, 0);
        pApp->m_pDoc->SetPeripheralID(0, 0);
        rParam0 = 0;
    }

    __imp__sub_825B2400(ctx, base);
}

// Sonicteam::SoX::ApplicationXenon::IsUnfocused
PPC_FUNC_IMPL(__imp__sub_825B0BB0);
PPC_FUNC(sub_825B0BB0)
{
    __imp__sub_825B0BB0(ctx, base);

    if (!Config::AllowBackgroundInput)
        ctx.r3.u32 = static_cast<uint32_t>(ctx.r3.u32 || !GameWindow::s_isFocused);
}

// Sonicteam::SoX::ApplicationXenon::WriteSaveFile
PPC_FUNC_IMPL(__imp__sub_825B1198);
PPC_FUNC(sub_825B1198)
{
    const auto pApp = reinterpret_cast<AppMarathonRecomp*>(base + ctx.r3.u32);

    pApp->ms_IsSaving = true;
    __imp__sub_825B1198(ctx, base);
    pApp->ms_IsSaving = false;
}

// DiscReadError
PPC_FUNC(sub_82537750)
{
    AppMarathonRecomp::CheckIntegrity(IntegrityCheckType::GameDataError);
}

// DLCReadError
PPC_FUNC(sub_825B1588)
{
    AppMarathonRecomp::CheckIntegrity(IntegrityCheckType::DLCDataError);
}
