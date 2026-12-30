#include "aspect_ratio_patches.h"
#include <gpu/video.h>
#include <hid/hid.h>
#include <mod/mod_loader.h>
#include <patches/csd_modifier.h>
#include <patches/csd_modifier_manager.h>
#include <patches/hook_event.h>
#include <patches/MainMenuTask_patches.h>
#include <patches/movie_patches.h>
#include <ui/achievement_menu.h>
#include <ui/black_bar.h>
#include <ui/game_window.h>
#include <ui/imgui_utils.h>
#include <ui/options_menu.h>
#include <user/config.h>
#include <app.h>

float g_aspectRatio{};
float g_aspectRatioOffsetX{};
float g_aspectRatioOffsetY{};
float g_aspectRatioMultiplayerOffsetX{};
float g_aspectRatioScale{};
float g_aspectRatioGameplayScale{};
float g_aspectRatioNarrowScale{};
float g_aspectRatioNarrowMargin{};
float g_horzCentre{};
float g_vertCentre{};
float g_radarMapScale{};

constexpr float CHEVRON_INTRO_DURATION = 0.083f;
constexpr float CHEVRON_OUTRO_DURATION = 2.01666666666667f;

static bool g_isMoviePlaying{};

static CsdModifier* g_pSceneModifier{};
static CsdModifier* g_pCastNodeModifier{};
static CsdModifier* g_pCastModifier{};

static float g_fontPictureWidth{};
static float g_fontPictureHeight{};

std::array<float, 8> g_csdCorners{};
static bool g_csdCornerExtract{};

static float g_radarMapX{};
static float g_radarMapY{};
static float g_radarMapCoverWidth{};
static float g_radarMapCoverHeight{};

static float g_podBaseRightX{};

static float g_bgArrowsEnd{};
static float g_fgArrowsEnd{};
static float g_chevronLoopTime{};

struct ChevronAnim
{
    uint8_t EndAlpha{};

    float IntroDuration{};
    float IntroStartTime{};

    float OutroDuration{};
    float OutroStartTime{};

    float TimeElapsed{};

    uint8_t CurrentAlpha{};
    float CurrentOffsetX{};

    void Reset()
    {
        TimeElapsed = 0.0f;
        CurrentAlpha = 0;
    }

    void Update(float deltaTime)
    {
        TimeElapsed += deltaTime;

        if (TimeElapsed < IntroStartTime && TimeElapsed < OutroStartTime)
        {
            CurrentAlpha = std::lerp(0, EndAlpha, static_cast<float>(std::clamp((TimeElapsed - IntroStartTime) / IntroDuration, 0.0f, 1.0f)));
        }
        else
        {
            CurrentAlpha = std::lerp(EndAlpha, 0, static_cast<float>(std::clamp((TimeElapsed - OutroStartTime) / OutroDuration, 0.0f, 1.0f)));
        }

        CurrentOffsetX = std::lerp(0.0f, 5.0f, std::clamp(TimeElapsed / g_chevronLoopTime, 0.0f, 1.0f));

        if (TimeElapsed < g_chevronLoopTime)
            return;

        Reset();
    }
};

static std::unordered_map<int32_t, ChevronAnim> g_bgArrows{};
static std::unordered_map<int32_t, ChevronAnim> g_fgArrows{};

static class ChevronAnimResetEvent : public ContextHookEvent<Sonicteam::MainMenuTask>
{
    float m_chevronAspectRatio{};

public:
    void Update(Sonicteam::MainMenuTask* pThis, float deltaTime) override
    {
        if (g_aspectRatio <= WIDE_ASPECT_RATIO)
            return;

        auto aspectRatioChanged = false;

        if (g_aspectRatio != m_chevronAspectRatio)
            aspectRatioChanged = true;

        m_chevronAspectRatio = g_aspectRatio;

        if (pThis->m_State == Sonicteam::MainMenuTask::MainMenuState_MainMenuBack ||
            pThis->m_State == Sonicteam::MainMenuTask::MainMenuState_AudioRoom    ||
            pThis->m_State == Sonicteam::MainMenuTask::MainMenuState_TheaterRoom  ||
            aspectRatioChanged)
        {
            g_bgArrows.clear();
            g_fgArrows.clear();
        }

        for (auto& arrow : g_bgArrows)
            arrow.second.Update(deltaTime);

        for (auto& arrow : g_fgArrows)
            arrow.second.Update(deltaTime);
    }
}
g_chevronAnimResetEvent{};

static float ComputeScale(float aspectRatio)
{
    return (aspectRatio * 720.0f) / 1280.0f;
}

void AspectRatioPatches::Init()
{
    CsdModifierManager::Read();

    // A mod that adds CSD scenes has no entry for them in the built-in table, so
    // they would be centred while the vanilla scenes beside them are aligned to
    // the screen edges. Each mod may ship a csd_modifiers.json (same format);
    // they are read lowest priority first, so later mods win on a shared path.
    for (size_t i = ModLoader::GetModCount(); i-- > 0;)
    {
        for (const auto& rIncludeDir : *ModLoader::GetIncludeDirectories(i))
        {
            const auto path = rIncludeDir / "csd_modifiers.json";
            std::error_code ec;

            if (!std::filesystem::is_regular_file(path, ec))
                continue;

            const auto status = CsdModifierManager::Read(path);

            if (status == CsdModifierManager::Status::Success)
                LOGF_IMPL(os::logger::ELogType::Info, "CSD Modifier Manager", "Loaded {}", path.string());
            else
                LOGF_IMPL(os::logger::ELogType::Error, "CSD Modifier Manager", "{}: {}", path.string(), CsdModifierManager::GetStatusMessage(status));
        }
    }

    MainMenuTaskPatches::s_events.push_back(&g_chevronAnimResetEvent);
}

void AspectRatioPatches::ComputeOffsets()
{
    const auto width = static_cast<float>(Video::s_viewportWidth);
    const auto height = static_cast<float>(Video::s_viewportHeight);

    g_aspectRatio = width / height;
    g_aspectRatioGameplayScale = 1.0f;

    if (g_aspectRatio >= NARROW_ASPECT_RATIO)
    {
        g_aspectRatioOffsetX = (width - height * WIDE_ASPECT_RATIO) / 2.0f;
        g_aspectRatioOffsetY = 0.0f;
        g_aspectRatioScale = height / 720.0f;

        // Keep same scale at 16:10.
        if (g_aspectRatio < WIDE_ASPECT_RATIO)
        {
            const auto narrowScale = ComputeScale(NARROW_ASPECT_RATIO);
            const auto lerpFactor = std::clamp((g_aspectRatio - NARROW_ASPECT_RATIO) / (WIDE_ASPECT_RATIO - NARROW_ASPECT_RATIO), 0.0f, 1.0f);

            g_aspectRatioGameplayScale = std::lerp(narrowScale, 1.0f, lerpFactor);
        }
    }
    else
    {
        // 4:3 crop.
        g_aspectRatioOffsetX = (width - width * NARROW_ASPECT_RATIO) / 2.0f;
        g_aspectRatioOffsetY = (height - width / NARROW_ASPECT_RATIO) / 2.0f;
        g_aspectRatioScale = width / 960.0f;
        g_aspectRatioGameplayScale = ComputeScale(NARROW_ASPECT_RATIO);
    }

    g_aspectRatioMultiplayerOffsetX = g_aspectRatioOffsetX / 2.0f;
    g_aspectRatioNarrowScale = std::clamp((g_aspectRatio - NARROW_ASPECT_RATIO) / (WIDE_ASPECT_RATIO - NARROW_ASPECT_RATIO), 0.0f, 1.0f);
    g_aspectRatioNarrowMargin = std::lerp(50.0f, 0.0f, g_aspectRatioNarrowScale);
    g_horzCentre = g_aspectRatioOffsetX + 640.0f * (1.0f - g_aspectRatioGameplayScale) * g_aspectRatioScale;
    g_vertCentre = g_aspectRatioOffsetY + 360.0f * (1.0f - g_aspectRatioGameplayScale) * g_aspectRatioScale;
    g_radarMapScale = 256.0f * g_aspectRatioScale * g_aspectRatioGameplayScale;
}

float AspectRatioPatches::AlignX(float in_offset)
{
    if (Config::UIAlignmentMode == EUIAlignmentMode::Centre && g_aspectRatioOffsetX > 0)
        return g_aspectRatioOffsetX + in_offset;

    return in_offset;
}

float AspectRatioPatches::AlignY(float in_offset)
{
    if (Config::UIAlignmentMode == EUIAlignmentMode::Centre && g_aspectRatioOffsetY > 0)
        return g_aspectRatioOffsetY + in_offset;

    return in_offset;
}

// Chao::CSD::Scene::Render
PPC_FUNC_IMPL(__imp__sub_828C8F60);
PPC_FUNC(sub_828C8F60)
{
    const auto pScene = reinterpret_cast<Chao::CSD::Scene*>(base + ctx.r3.u32);

    g_pSceneModifier = CsdModifierManager::FindNodeModifier(ctx.r3.u32);

    if (g_pSceneModifier)
    {
        const auto flags = g_pSceneModifier->GetFlags();

        pScene->FPS = ((flags & CSD_SCENE_DISABLE_MOTION) != 0) ? 0 : 60;

        if (g_aspectRatio != WIDE_ASPECT_RATIO)
        {
            if ((flags & (CSD_CORNER_EXTRACT | CSD_OFFSET_SCALE_TOP_LEFT | CSD_OFFSET_SCALE_BOTTOM_RIGHT)) != 0)
            {
                auto r3 = ctx.r3;
                auto r4 = ctx.r4;
                auto r5 = ctx.r5;
                auto r6 = ctx.r6;

                // Queue draw calls, but don't actually draw anything.
                // We just want to extract the corner.
                g_csdCornerExtract = true;
                __imp__sub_828C8F60(ctx, base);
                g_csdCornerExtract = false;

                ctx.r3 = r3;
                ctx.r4 = r4;
                ctx.r5 = r5;
                ctx.r6 = r6;
            }
        }
    }

    __imp__sub_828C8F60(ctx, base);
}

void RenderCsdCastNodeMidAsmHook(PPCRegister& r10, PPCRegister& r27)
{
    g_pCastNodeModifier = CsdModifierManager::FindNodeModifier(r10.u32 + r27.u32);
}

void RenderCsdCastMidAsmHook(PPCRegister& r4)
{
    g_pCastModifier = CsdModifierManager::FindNodeModifier(r4.u32);
}

struct CsdTransform
{
    CsdVector2 Offset{};
    CsdVector2 Origin{};
    CsdVector2 Scale{};
};

static CsdTransform GetTransform(CsdModifier* in_pModifier, uint64_t in_flags)
{
    CsdTransform result{};

    const auto viewportWidth = static_cast<float>(Video::s_viewportWidth);
    const auto viewportHeight = static_cast<float>(Video::s_viewportHeight);

    if (g_aspectRatio >= WIDE_ASPECT_RATIO && (in_flags & CSD_STRETCH_H) != 0)
    {
        result.Scale.X = viewportWidth / 1280.0f;
    }
    else
    {
        result.Scale.X = g_aspectRatioScale;

        if ((in_flags & CSD_ALIGN_RIGHT) != 0)
        {
            result.Offset.X = g_aspectRatioOffsetX * 2.0f;

            if ((in_flags & CSD_MULTIPLAYER) != 0 && g_aspectRatio > WIDE_ASPECT_RATIO)
                result.Offset.X = g_aspectRatioMultiplayerOffsetX * 2.0f;
        }
        else if ((in_flags & CSD_ALIGN_LEFT) == 0)
        {
            result.Offset.X = g_aspectRatioOffsetX;
        }

        if ((in_flags & CSD_CROP_TO_FIT) != 0)
        {
            result.Scale.X = std::max(viewportWidth / 1280.0f, viewportHeight / 720.0f);

            if ((in_flags & CSD_ALIGN_RIGHT) != 0)
            {
                result.Offset.X = viewportWidth - (1280.0f * result.Scale.X);
            }
            else if ((in_flags & CSD_ALIGN_LEFT) != 0)
            {
                result.Offset.X = 0.0f;
            }
            else
            {
                result.Offset.X = (viewportWidth - (1280.0f * result.Scale.X)) * 0.5f;
            }

            result.Offset.X += result.Origin.X * result.Scale.X;
        }
        else
        {
            const auto fitScale = std::min((viewportWidth / 1280.0f) / g_aspectRatioScale, 1.0f);

            result.Scale.X *= fitScale;

            if ((in_flags & CSD_ALIGN_RIGHT) != 0)
            {
                result.Offset.X += 1280.0f * (1.0f - fitScale) * g_aspectRatioScale;
            }
            else if ((in_flags & CSD_ALIGN_LEFT) == 0)
            {
                result.Offset.X += g_aspectRatioOffsetX + 640.0f * (1.0f - fitScale) * g_aspectRatioScale - g_aspectRatioOffsetX;
            }

            result.Offset.X += result.Origin.X * g_aspectRatioScale;
        }

        // Use camera aspect ratio to correct 3D CSD scenes, rather than viewport aspect ratio.
        if ((in_flags & CSD_3D) != 0 && g_aspectRatio > WIDE_ASPECT_RATIO)
        {
            if (const auto pApp = AppMarathonRecomp::GetInstance())
            {
                if (const auto pMainCamera = pApp->m_pDoc->GetCamera(Sonicteam::SoX::Scenery::CameraType_Main))
                {
                    const auto aspectRatio = pMainCamera->GetAspectRatio();
                    result.Offset.X = g_aspectRatioOffsetX * (aspectRatio.X / aspectRatio.Y / g_aspectRatio);
                }
            }
        }
    }

    if ((in_flags & CSD_STRETCH_V) != 0)
    {
        result.Scale.Y = viewportHeight / 720.0f;
    }
    else
    {
        result.Scale.Y = g_aspectRatioScale;

        if ((in_flags & CSD_ALIGN_BOTTOM) != 0)
        {
            result.Offset.Y = g_aspectRatioOffsetY * 2.0f;
        }
        else if ((in_flags & CSD_ALIGN_TOP) == 0)
        {
            result.Offset.Y = g_aspectRatioOffsetY;
        }

        if ((in_flags & CSD_CROP_TO_FIT) != 0)
        {
            result.Scale.Y = std::max(viewportWidth / 1280.0f, viewportHeight / 720.0f);

            if ((in_flags & CSD_ALIGN_BOTTOM) != 0)
            {
                result.Offset.Y = viewportHeight - (720.0f * result.Scale.Y);
            }
            else if ((in_flags & CSD_ALIGN_TOP) != 0)
            {
                result.Offset.Y = 0.0f;
            }
            else
            {
                result.Offset.Y = (viewportHeight - (720.0f * result.Scale.Y)) * 0.5f;
            }

            result.Offset.Y += result.Origin.Y * result.Scale.Y;
        }
        else
        {
            const auto fitScale = std::min((viewportWidth / 1280.0f) / g_aspectRatioScale, 1.0f);

            result.Scale.Y *= fitScale;

            if ((in_flags & CSD_ALIGN_BOTTOM) != 0)
            {
                result.Offset.Y += 720.0f * (1.0f - fitScale) * g_aspectRatioScale;
            }
            else if ((in_flags & CSD_ALIGN_TOP) == 0)
            {
                result.Offset.Y += g_aspectRatioOffsetY + 360.0f * (1.0f - fitScale) * g_aspectRatioScale - g_aspectRatioOffsetY;
            }

            result.Offset.Y += result.Origin.Y * g_aspectRatioScale;
        }
    }

    const auto cornerMax = g_aspectRatio > WIDE_ASPECT_RATIO
        ? in_pModifier->Ultrawide.CornerMax
        : in_pModifier->Narrow.CornerMax;

    if (cornerMax != 0.0f)
    {
        const auto corner = g_aspectRatio > WIDE_ASPECT_RATIO
            ? g_csdCorners[in_pModifier->Ultrawide.CornerIndex]
            : g_csdCorners[in_pModifier->Narrow.CornerIndex];

        // Offset transform by progress of current corner to corner max.
        if ((in_flags & CSD_OFFSET_SCALE_TOP_LEFT) != 0)
        {
            if (g_aspectRatio > WIDE_ASPECT_RATIO)
            {
                result.Offset.X *= corner / cornerMax;
            }
            else if (g_aspectRatio < WIDE_ASPECT_RATIO)
            {
                result.Offset.Y *= corner / cornerMax;
            }
        }
        else if ((in_flags & CSD_OFFSET_SCALE_BOTTOM_RIGHT) != 0)
        {
            if (g_aspectRatio > WIDE_ASPECT_RATIO)
            {
                result.Offset.X = viewportWidth - (viewportWidth - result.Offset.X) * (1280.0f - corner) / (1280.0f - cornerMax);
            }
            else if (g_aspectRatio < WIDE_ASPECT_RATIO)
            {
                result.Offset.Y += (corner - cornerMax) * (viewportHeight / 360.0f);
            }
        }
    }

    return result;
}

static void Draw(PPCContext& ctx, uint8_t* base, PPCFunc* original, uint32_t stride)
{
    CsdModifier* pModifier{};

    if (g_pCastModifier)
    {
        pModifier = g_pCastModifier;
    }
    else if (g_pCastNodeModifier)
    {
        pModifier = g_pCastNodeModifier;
    }
    else if (g_pSceneModifier)
    {
        pModifier = g_pSceneModifier;
    }

    if (!pModifier)
    {
        static CsdModifier defaultModifier{};

        pModifier = &defaultModifier;
    }

    const auto flags = pModifier->GetFlags();

    const auto viewportWidth = static_cast<float>(Video::s_viewportWidth);
    const auto viewportHeight = static_cast<float>(Video::s_viewportHeight);

    if (!AppMarathonRecomp::ms_RenderUI)
    {
        // Hide radar map... elegantly...
        if ((flags & CSD_RADARMAP) != 0)
            g_radarMapX = viewportWidth * 2;

        return;
    }

    if (g_csdCornerExtract)
    {
        if ((flags & (CSD_STORE_CORNER_TOP_LEFT | CSD_STORE_CORNER_BOTTOM_RIGHT)) != 0)
        {
            const auto vertexIndex = ((flags & CSD_STORE_CORNER_TOP_LEFT) != 0) ? 0 : 3;
            const auto pVertex = reinterpret_cast<Chao::CSD::Vertex*>(base + ctx.r4.u32 + vertexIndex * stride);

            if (g_aspectRatio > WIDE_ASPECT_RATIO)
            {
                g_csdCorners[pModifier->Ultrawide.CornerIndex] = pVertex->X;
            }
            else if (g_aspectRatio < WIDE_ASPECT_RATIO)
            {
                g_csdCorners[pModifier->Narrow.CornerIndex] = pVertex->Y;
            }
        }

        return;
    }

    // Hide original button window whilst the options menu is visible.
    if ((flags & CSD_BUTTON_WINDOW) != 0 && MainMenuTaskPatches::s_hideButtonWindow)
        return;

    // Hide life counters when lives are disabled.
    if ((flags & CSD_LIFE_COUNTER) != 0 && Config::DisableLives)
        return;

    CsdAlignmentModifier* pAlignmentModifier{};
    CsdVertexModifierGroup* pBaseVertexModifiers{};
    CsdVertexModifierGroup* pRepeatVertexModifiers{};

    if (g_aspectRatio > WIDE_ASPECT_RATIO)
    {
        pAlignmentModifier = Config::UIAlignmentMode == EUIAlignmentMode::Edge
            ? &pModifier->Ultrawide.Edge
            : &pModifier->Ultrawide.Center;

        pBaseVertexModifiers = &pAlignmentModifier->Base;
        pRepeatVertexModifiers = &pAlignmentModifier->Repeat;
    }
    else if (g_aspectRatio < WIDE_ASPECT_RATIO)
    {
        pAlignmentModifier = Config::UIAlignmentMode == EUIAlignmentMode::Edge
            ? &pModifier->Narrow.Edge
            : &pModifier->Narrow.Center;

        pBaseVertexModifiers = &pAlignmentModifier->Base;
        pRepeatVertexModifiers = &pAlignmentModifier->Repeat;
    }
    else
    {
        static CsdAlignmentModifier defaultAlignmentModifier{};
        
        pAlignmentModifier = &defaultAlignmentModifier;
        pBaseVertexModifiers = &defaultAlignmentModifier.Base;
        pRepeatVertexModifiers = &defaultAlignmentModifier.Repeat;
    }
    
    if ((flags & CSD_SKIP) != 0)
    {
        if ((flags & CSD_CHEVRON) != 0)
        {
            // Don't draw non-extended arrows at ultrawide.
            if (g_aspectRatio > WIDE_ASPECT_RATIO)
                return;
        }
        else
        {
            // Skip drawing this cast.
            return;
        }
    }

    // Reserve stack space for vertices.
    const auto size = ctx.r5.u32 * stride;
    ctx.r1.u32 -= (size + 0x0F) & ~0x0F;

    // Copy vertices to stack.
    const auto stack = base + ctx.r1.u32;
    memcpy(stack, base + ctx.r4.u32, size);

    auto firstX = 0.0f;
    auto firstY = 0.0f;
    auto lastX = 0.0f;
    auto lastY = 0.0f;
    auto width = 0.0f;
    auto height = 0.0f;

    const auto transform = GetTransform(pModifier, flags);

    const auto getVertex = [&](const size_t in_index)
    {
        return reinterpret_cast<Chao::CSD::Vertex*>(stack + (in_index * stride));
    };

    for (size_t i = 0; i < ctx.r5.u32; i++)
    {
        const auto vertex = getVertex(i);

        const auto x = transform.Offset.X + (vertex->X - transform.Origin.X) * transform.Scale.X;
        const auto y = transform.Offset.Y + (vertex->Y - transform.Origin.Y) * transform.Scale.Y;

        switch (i)
        {
            case 0: firstX = x; break;
            case 1: lastY  = y; break;
            case 2: firstY = y; break;
            case 3: lastX  = x; break;

            default:
                break;
        }

        if ((flags & CSD_RADARMAP) != 0)
        {
            g_radarMapX = x;
            g_radarMapY = y;
        }

        vertex->X = x;
        vertex->Y = y;
    }

    width = fabs(lastX - firstX);
    height = fabs(lastY - firstY);

    auto tl = CSD_TL;
    auto bl = CSD_BL;
    auto tr = CSD_TR;
    auto br = CSD_BR;

    // Swap left and right vertices.
    if (lastX < firstX)
    {
        tl = CSD_TR;
        bl = CSD_BR;
        tr = CSD_TL;
        br = CSD_BL;
    }

    // Swap top and bottom vertices.
    if (lastY < firstY)
    {
        const auto lastTL = tl;
        const auto lastBL = bl;
        const auto lastTR = tr;
        const auto lastBR = br;

        tl = lastBL;
        bl = lastTL;
        tr = lastBR;
        br = lastTR;
    }

    if ((flags & CSD_EXTEND_LEFT) != 0)
    {
        getVertex(tl)->X = std::lerp(viewportWidth, std::min(getVertex(tl)->X.get(), 0.0f), pBaseVertexModifiers->Extend.TopLeft.X);
        getVertex(bl)->X = std::lerp(viewportWidth, std::min(getVertex(bl)->X.get(), 0.0f), pBaseVertexModifiers->Extend.TopLeft.X);
    }

    if ((flags & CSD_EXTEND_RIGHT) != 0)
    {
        getVertex(tr)->X = std::lerp(0.0f, std::max(getVertex(tr)->X.get(), viewportWidth), pBaseVertexModifiers->Extend.BottomRight.X);
        getVertex(br)->X = std::lerp(0.0f, std::max(getVertex(br)->X.get(), viewportWidth), pBaseVertexModifiers->Extend.BottomRight.X);
    }

    if ((flags & CSD_EXTEND_UP) != 0)
    {
        getVertex(tl)->Y = std::lerp(viewportHeight, std::min(getVertex(tl)->Y.get(), 0.0f), pBaseVertexModifiers->Extend.TopLeft.Y);
        getVertex(tr)->Y = std::lerp(viewportHeight, std::min(getVertex(tr)->Y.get(), 0.0f), pBaseVertexModifiers->Extend.TopLeft.Y);
    }

    if ((flags & CSD_EXTEND_DOWN) != 0)
    {
        getVertex(bl)->Y = std::lerp(0.0f, std::max(getVertex(bl)->Y.get(), viewportHeight), pBaseVertexModifiers->Extend.BottomRight.Y);
        getVertex(br)->Y = std::lerp(0.0f, std::max(getVertex(br)->Y.get(), viewportHeight), pBaseVertexModifiers->Extend.BottomRight.Y);
    }

    if ((flags & CSD_RADARMAP) != 0)
    {
        g_radarMapCoverWidth = width;
        g_radarMapCoverHeight = height;
    }

    auto targetScaleX = 1.0f;
    auto targetScaleY = 1.0f;

    const auto pApp = AppMarathonRecomp::GetInstance();

    if (pApp && pApp->m_pDevice)
    {
        const auto pDevice = static_cast<GuestDevice*>(pApp->m_pDevice.get());
        const auto pFrameBufferObject = pApp->m_pDoc->m_pGraphicsDevice->m_spFrameBufferObject.Get();

        targetScaleX = float(pDevice->viewport.Width.get()) / viewportWidth;
        targetScaleY = float(pDevice->viewport.Height.get()) / viewportHeight;

        if (pFrameBufferObject && pFrameBufferObject->m_FrameBufferSurfaces[0])
        {
            const auto fboName = std::string_view(pFrameBufferObject->m_FrameBufferSurfaces[0]->m_MgrResourceName.c_str());

            if (fboName == "backbuffer")
            {
                // Always unstretch backbuffer CSD draws.
                targetScaleX = 1.0f;
                targetScaleY = 1.0f;
            }
            else if (fboName.starts_with("coframebuffer"))
            {
                // coframebufferN is stretched 2x wide on the x-axis.
                // Following plain viewport will squash CSD.
                targetScaleX *= 2;
            }
        }
    }

    const auto r3 = ctx.r3;
    const auto r5 = ctx.r5;
    const auto needsTargetScale = targetScaleX != 1.0f || targetScaleY != 1.0f;

    const auto drawOriginal = [&]()
    {
        ctx.r3 = r3;
        ctx.r4 = ctx.r1;
        ctx.r5 = r5;

        if (!needsTargetScale)
        {
            original(ctx, base);
            return;
        }

        const auto scaledSize = (size + 0x0F) & ~0x0F;

        ctx.r1.u32 -= scaledSize;
        ctx.r4 = ctx.r1;

        const auto scaled = base + ctx.r1.u32;

        memcpy(scaled, stack, size);

        for (size_t i = 0; i < r5.u32; i++)
        {
            const auto vertex = reinterpret_cast<Chao::CSD::Vertex*>(scaled + (i * stride));

            vertex->X = vertex->X * targetScaleX;
            vertex->Y = vertex->Y * targetScaleY;
        }

        original(ctx, base);

        ctx.r1.u32 += scaledSize;
    };

    const auto flipHorizontally = [&]()
    {
        const auto tlColor = getVertex(tl)->Color;
        const auto blColor = getVertex(bl)->Color;
        const auto trColor = getVertex(tr)->Color;
        const auto brColor = getVertex(br)->Color;
        const auto tlU = getVertex(tl)->U;
        const auto blU = getVertex(bl)->U;
        const auto trU = getVertex(tr)->U;
        const auto brU = getVertex(br)->U;

        getVertex(tl)->Color = trColor;
        getVertex(bl)->Color = brColor;
        getVertex(tr)->Color = tlColor;
        getVertex(br)->Color = blColor;
        getVertex(tl)->U = trU;
        getVertex(bl)->U = brU;
        getVertex(tr)->U = tlU;
        getVertex(br)->U = blU;
    };

    const auto flipVertically = [&]()
    {
        const auto tlColor = getVertex(tl)->Color;
        const auto blColor = getVertex(bl)->Color;
        const auto trColor = getVertex(tr)->Color;
        const auto brColor = getVertex(br)->Color;
        const auto tlV = getVertex(tl)->V;
        const auto blV = getVertex(bl)->V;
        const auto trV = getVertex(tr)->V;
        const auto brV = getVertex(br)->V;

        getVertex(tl)->Color = blColor;
        getVertex(bl)->Color = tlColor;
        getVertex(tr)->Color = brColor;
        getVertex(br)->Color = trColor;
        getVertex(tl)->V = blV;
        getVertex(bl)->V = tlV;
        getVertex(tr)->V = brV;
        getVertex(br)->V = trV;
    };

    const auto applyPositionModifier = [&](CsdVertexModifierGroup* in_pModifier)
    {
        const auto offsetX = in_pModifier->Offset.X * g_aspectRatioScale;
        const auto offsetY = in_pModifier->Offset.Y * g_aspectRatioScale;

        getVertex(tl)->X = getVertex(tl)->X + in_pModifier->GetVertexModifier(tl).X + offsetX;
        getVertex(tl)->Y = getVertex(tl)->Y + in_pModifier->GetVertexModifier(tl).Y + offsetY;
        getVertex(bl)->X = getVertex(bl)->X + in_pModifier->GetVertexModifier(bl).X + offsetX;
        getVertex(bl)->Y = getVertex(bl)->Y + in_pModifier->GetVertexModifier(bl).Y + offsetY;
        getVertex(tr)->X = getVertex(tr)->X + in_pModifier->GetVertexModifier(tr).X + offsetX;
        getVertex(tr)->Y = getVertex(tr)->Y + in_pModifier->GetVertexModifier(tr).Y + offsetY;
        getVertex(br)->X = getVertex(br)->X + in_pModifier->GetVertexModifier(br).X + offsetX;
        getVertex(br)->Y = getVertex(br)->Y + in_pModifier->GetVertexModifier(br).Y + offsetY;
    };

    const auto applyUVModifier = [&](CsdVertexModifierGroup* in_pModifier)
    {
        getVertex(tl)->U = getVertex(tl)->U + in_pModifier->GetVertexModifier(tl).U + in_pModifier->Offset.U;
        getVertex(tl)->V = getVertex(tl)->V + in_pModifier->GetVertexModifier(tl).V + in_pModifier->Offset.V;
        getVertex(bl)->U = getVertex(bl)->U + in_pModifier->GetVertexModifier(bl).U + in_pModifier->Offset.U;
        getVertex(bl)->V = getVertex(bl)->V + in_pModifier->GetVertexModifier(bl).V + in_pModifier->Offset.V;
        getVertex(tr)->U = getVertex(tr)->U + in_pModifier->GetVertexModifier(tr).U + in_pModifier->Offset.U;
        getVertex(tr)->V = getVertex(tr)->V + in_pModifier->GetVertexModifier(tr).V + in_pModifier->Offset.V;
        getVertex(br)->U = getVertex(br)->U + in_pModifier->GetVertexModifier(br).U + in_pModifier->Offset.U;
        getVertex(br)->V = getVertex(br)->V + in_pModifier->GetVertexModifier(br).V + in_pModifier->Offset.V;
    };

    const auto applyColorModifier = [&](CsdVertexModifierGroup* in_pModifier)
    {
        in_pModifier->GetVertexModifier(tl).ApplyColorModifier(getVertex(tl));
        in_pModifier->GetVertexModifier(bl).ApplyColorModifier(getVertex(bl));
        in_pModifier->GetVertexModifier(tr).ApplyColorModifier(getVertex(tr));
        in_pModifier->GetVertexModifier(br).ApplyColorModifier(getVertex(br));
    };

    const auto applyModifiers = [&](CsdVertexModifierGroup* in_pModifier, uint64_t in_flags)
    {
        if ((in_flags & CSD_FLIP_H) != 0)
            flipHorizontally();

        if ((in_flags & CSD_FLIP_V) != 0)
            flipVertically();

        if ((in_flags & CSD_POSITION_MODIFIER) != 0)
            applyPositionModifier(in_pModifier);

        if ((in_flags & CSD_UV_MODIFIER) != 0)
            applyUVModifier(in_pModifier);

        if ((in_flags & CSD_COLOR_MODIFIER) != 0)
            applyColorModifier(in_pModifier);
    };

    applyModifiers(pBaseVertexModifiers, flags);

    if ((flags & CSD_CROP_TO_WIDESCREEN) != 0)
    {
        const auto v0 = getVertex(tl);
        const auto v2 = getVertex(tr);

        const float left = BlackBar::s_pillarboxWidth;
        const float right = viewportWidth - BlackBar::s_pillarboxWidth;
        const float uvWidth = v2->U - v0->U;
        const float cropWidth = v2->X - v0->X;

        const auto cropLeft = [&](Chao::CSD::Vertex* in_pVertex)
        {
            if (in_pVertex->X < left)
            {
                in_pVertex->U = in_pVertex->U + ((left - in_pVertex->X) / cropWidth) * uvWidth;
                in_pVertex->X = left;
            }
        };

        const auto cropRight = [&](Chao::CSD::Vertex* in_pVertex)
        {
            if (in_pVertex->X > right)
            {
                in_pVertex->U = in_pVertex->U - ((in_pVertex->X - right) / cropWidth) * uvWidth;
                in_pVertex->X = right;
            }
        };

        cropLeft(v0);
        cropLeft(getVertex(bl));
        cropRight(v2);
        cropRight(getVertex(br));
    }

    if (!pBaseVertexModifiers->Slices.empty())
    {
        const auto baseLeft = std::min(getVertex(tl)->X, getVertex(bl)->X);
        const auto baseRight = std::max(getVertex(tr)->X, getVertex(br)->X);
        const auto baseTop = std::min(getVertex(tl)->Y, getVertex(tr)->Y);
        const auto baseBottom = std::max(getVertex(bl)->Y, getVertex(br)->Y);
        const auto baseWidth = baseRight - baseLeft;
        const auto baseHeight = baseBottom - baseTop;

        const auto baseLeftU = std::min(getVertex(tl)->U, getVertex(bl)->U);
        const auto baseRightU = std::max(getVertex(tr)->U, getVertex(br)->U);
        const auto baseWidthU = baseRightU - baseLeftU;

        const auto sliceCount = static_cast<int>(pBaseVertexModifiers->Slices.size());

        const auto getSliceWidth = [&](const int in_index, const float in_baseWidth) -> float
        {
            // Gets the width of the slice at this index, starting from the
            // left-most edge and shrinking the original width, proportionate
            // to the total number of slices.
            return in_baseWidth * (static_cast<float>(in_index) / static_cast<float>(sliceCount));
        };

        const auto getSliceX = [&](const int in_index, const float in_x, const float in_baseWidth) -> float
        {
            // If the slice has no neighbours, then revert to extending
            // to the left-most or right-most edges of the viewport.
            if (in_index < 0)
            {
                return 0.0f;
            }
            else if (in_index > sliceCount)
            {
                return viewportWidth;
            }

            return in_x + getSliceWidth(in_index, in_baseWidth);
        };

        struct SliceTransform
        {
            float LX{}, RX{};
            float LU{}, RU{};
            float Top{}, Bottom{};
        };

        auto sliceTransforms = std::vector<SliceTransform>(sliceCount);

        // Precompute each slice's bounds. This is necessary for slices to
        // be able to extend to their neighbours without mutating each other.
        for (int i = 0; i < sliceCount; i++)
        {
            const auto& rSlice = pBaseVertexModifiers->Slices[i];
            
            auto sliceTransform = GetTransform(pModifier, rSlice.Flags);

            // Prevent offset being applied twice.
            sliceTransform.Offset.X -= transform.Offset.X;
            sliceTransform.Offset.Y -= transform.Offset.Y;

            sliceTransforms[i].LX = getSliceX(i, baseLeft, baseWidth) + sliceTransform.Offset.X;
            sliceTransforms[i].RX = getSliceX(i + 1, baseLeft, baseWidth) + sliceTransform.Offset.X;
            sliceTransforms[i].LU = getSliceX(i, baseLeftU, baseWidthU);
            sliceTransforms[i].RU = getSliceX(i + 1, baseLeftU, baseWidthU);
            sliceTransforms[i].Top = baseTop + sliceTransform.Offset.Y;
            sliceTransforms[i].Bottom = baseBottom + sliceTransform.Offset.Y;
        }

        for (int i = 0; i < sliceCount; i++)
        {
            auto& rSlice = pBaseVertexModifiers->Slices[i];
            auto& rSliceTransform = sliceTransforms[i];

            auto leftX = rSliceTransform.LX;
            auto rightX = rSliceTransform.RX;

            // Extend slice to left neighbour, or left viewport edge.
            if ((rSlice.Flags & CSD_EXTEND_LEFT) != 0)
                leftX = ((i > 0) ? sliceTransforms[i - 1].RX : 0.0f) * rSlice.Extend.TopLeft.X;

            // Extend slice to right neighbour, or right viewport edge.
            if ((rSlice.Flags & CSD_EXTEND_RIGHT) != 0)
                rightX = ((i + 1 < sliceCount) ? sliceTransforms[i + 1].LX : viewportWidth) * rSlice.Extend.BottomRight.X;

            getVertex(tl)->X = leftX;
            getVertex(tl)->Y = rSliceTransform.Top;
            getVertex(bl)->X = leftX;
            getVertex(bl)->Y = rSliceTransform.Bottom;
            getVertex(tr)->X = rightX;
            getVertex(tr)->Y = rSliceTransform.Top;
            getVertex(br)->X = rightX;
            getVertex(br)->Y = rSliceTransform.Bottom;

            getVertex(tl)->U = rSliceTransform.LU;
            getVertex(bl)->U = rSliceTransform.LU;
            getVertex(tr)->U = rSliceTransform.RU;
            getVertex(br)->U = rSliceTransform.RU;

            applyModifiers(&rSlice, rSlice.Flags);

            if (i < sliceCount - 1)
                drawOriginal();
        }
    }

    const auto repeatVertexModifierFlags = flags | pRepeatVertexModifiers->Flags;

    if ((flags & CSD_REPEAT_LEFT) != 0)
    {
        auto x = getVertex(tr)->X;

        auto arrowIndex = 0;
        auto arrowCount = 0;
        const auto arrowWidth = (width - (width / 2.5f));

        if ((flags & CSD_CHEVRON) != 0)
        {
            // Shift root arrow forwards to use entirely custom arrows.
            for (size_t i = 0; i < r5.u32; i++)
                getVertex(i)->X = getVertex(i)->X + arrowWidth;

            // Compute number of foreground arrows.
            while (arrowWidth > 0.0f && x > 0.0f)
            {
                x = x - arrowWidth;
                arrowCount++;
            }

            g_fgArrowsEnd = (CHEVRON_INTRO_DURATION / 2.0f) * static_cast<float>(arrowCount + 1);

            // Reset X to first vertex.
            x = getVertex(0)->X;
        }

        bool hasExtendedLeft{};

        while (x > 0.0f)
        {
            const auto lastWidth = getVertex(tr)->X - getVertex(tl)->X;

            drawOriginal();

            if (hasExtendedLeft || lastWidth <= 0.0f)
                break;

            if ((flags & CSD_CHEVRON) != 0)
            {
                ///////////////////////////////////////////////////////////
                // Clone foreground arrows to recreate chevron animation //
                ///////////////////////////////////////////////////////////

                // Store current arrow animation progress.
                // These values are based off the animation in background.xncp.
                auto& rArrow = g_fgArrows[arrowIndex];
                rArrow.EndAlpha = static_cast<uint8_t>(std::lerp(30, 10, x / viewportWidth));
                rArrow.IntroDuration = CHEVRON_INTRO_DURATION;
                rArrow.IntroStartTime = (rArrow.IntroDuration / 2.0f) * static_cast<float>(arrowIndex + 1) + g_bgArrowsEnd;
                rArrow.OutroDuration = CHEVRON_OUTRO_DURATION;
                rArrow.OutroStartTime = (g_fgArrowsEnd + rArrow.IntroStartTime) + 0.5f;

                // This will be set by the last foreground arrow in the
                // sequence, therefore making it the loop end point.
                g_chevronLoopTime = rArrow.OutroStartTime + rArrow.OutroDuration;

                // Animate arrow position and alpha.
                for (size_t i = 0; i < r5.u32; i++)
                {
                    getVertex(i)->X = (getVertex(i)->X - arrowWidth) - g_bgArrows[arrowIndex].CurrentOffsetX;
                    getVertex(i)->Color.A(g_fgArrows[arrowIndex].CurrentAlpha);
                }

                arrowIndex++;
            }
            else
            {
                // Move cloned cast to left edge of existing cast.
                for (size_t i = 0; i < r5.u32; i++)
                    getVertex(i)->X = getVertex(i)->X - lastWidth;
            }

            // Update loop condition.
            x = getVertex(tr)->X;

            applyModifiers(pRepeatVertexModifiers, repeatVertexModifierFlags);

            // Extend to the left of the screen.
            if ((pRepeatVertexModifiers->Flags & CSD_EXTEND_LEFT) != 0)
            {
                for (size_t i = 0; i < r5.u32; i++)
                {
                    if (i == tl || i == bl)
                        getVertex(i)->X = std::lerp(viewportWidth, std::min(getVertex(i)->X.get(), 0.0f), pRepeatVertexModifiers->Extend.TopLeft.X);
                }

                hasExtendedLeft = true;
            }
        }
    }

    if ((flags & CSD_REPEAT_RIGHT) != 0)
    {
        auto x = getVertex(tl)->X;

        auto arrowIndex = 0;
        auto arrowCount = 0;
        const auto arrowWidth = (width - (width / 4.0f));

        if ((flags & CSD_CHEVRON) != 0)
        {
            // Shift root arrow backwards to use entirely custom arrows.
            for (size_t i = 0; i < r5.u32; i++)
                getVertex(i)->X = getVertex(i)->X - arrowWidth;

            // Compute number of background arrows.
            while (arrowWidth > 0.0f && x < viewportWidth)
            {
                x = x + arrowWidth;
                arrowCount++;
            }

            g_bgArrowsEnd = (CHEVRON_INTRO_DURATION / 2.0f) * static_cast<float>(arrowCount + 1);

            // Reset X to first vertex.
            x = getVertex(0)->X;
        }

        bool hasExtendedRight{};

        while (x < viewportWidth)
        {
            const auto lastWidth = getVertex(tr)->X - getVertex(tl)->X;

            drawOriginal();

            if (hasExtendedRight || lastWidth <= 0.0f)
                break;

            if ((flags & CSD_CHEVRON) != 0)
            {
                ///////////////////////////////////////////////////////////
                // Clone background arrows to recreate chevron animation //
                ///////////////////////////////////////////////////////////

                // Store current arrow animation progress.
                // These values are based off the animation in background.xncp.
                auto& rArrow = g_bgArrows[arrowIndex];
                rArrow.EndAlpha = static_cast<uint8_t>(std::lerp(10, 35, x / viewportWidth));
                rArrow.IntroDuration = CHEVRON_INTRO_DURATION;
                rArrow.IntroStartTime = (rArrow.IntroDuration / 2.0f) * static_cast<float>(arrowIndex + 1);
                rArrow.OutroDuration = CHEVRON_OUTRO_DURATION;
                rArrow.OutroStartTime = (g_bgArrowsEnd + rArrow.IntroStartTime) + 0.5f;

                // Animate arrow position and alpha.
                for (size_t i = 0; i < r5.u32; i++)
                {
                    getVertex(i)->X = (getVertex(i)->X + arrowWidth) + g_bgArrows[arrowIndex].CurrentOffsetX;
                    getVertex(i)->Color.A(g_bgArrows[arrowIndex].CurrentAlpha);
                }

                arrowIndex++;
            }
            else
            {
                // Move cloned cast to right edge of existing cast.
                for (size_t i = 0; i < r5.u32; i++)
                    getVertex(i)->X = getVertex(i)->X + lastWidth;
            }

            // Update loop condition.
            x = getVertex(tl)->X;

            applyModifiers(pRepeatVertexModifiers, repeatVertexModifierFlags);

            // Extend to the right of the screen.
            if ((pRepeatVertexModifiers->Flags & CSD_EXTEND_RIGHT) != 0)
            {
                for (size_t i = 0; i < r5.u32; i++)
                {
                    if (i == tr || i == br)
                        getVertex(i)->X = std::lerp(0.0f, std::max(getVertex(i)->X.get(), viewportWidth), pRepeatVertexModifiers->Extend.BottomRight.X);
                }

                hasExtendedRight = true;
            }
        }
    }

    if ((flags & CSD_REPEAT_UP) != 0)
    {
        auto y = getVertex(bl)->Y;

        bool hasExtendedUp{};

        while (y > 0.0f)
        {
            const auto lastHeight = getVertex(bl)->Y - getVertex(tl)->Y;

            drawOriginal();

            if (hasExtendedUp || lastHeight <= 0.0f)
                break;

            // Move cloned cast to top edge of existing cast.
            for (size_t i = 0; i < r5.u32; i++)
                getVertex(i)->Y = getVertex(i)->Y - lastHeight;

            // Update loop condition.
            y = getVertex(bl)->Y;

            applyModifiers(pRepeatVertexModifiers, repeatVertexModifierFlags);

            // Extend to the top of the screen.
            if ((pRepeatVertexModifiers->Flags & CSD_EXTEND_UP) != 0)
            {
                for (size_t i = 0; i < r5.u32; i++)
                {
                    if (i == tl || i == tr)
                        getVertex(i)->Y = std::lerp(viewportHeight, std::min(getVertex(i)->Y.get(), 0.0f), pRepeatVertexModifiers->Extend.TopLeft.Y);
                }

                hasExtendedUp = true;
            }
        }
    }

    if ((flags & CSD_REPEAT_DOWN) != 0)
    {
        auto y = getVertex(tl)->Y;

        bool hasExtendedDown{};

        while (y < viewportHeight)
        {
            const auto lastHeight = getVertex(bl)->Y - getVertex(tl)->Y;

            drawOriginal();

            if (hasExtendedDown || lastHeight <= 0.0f)
                break;

            // Move cloned cast to bottom edge of existing cast.
            for (size_t i = 0; i < r5.u32; i++)
                getVertex(i)->Y = getVertex(i)->Y + lastHeight;

            // Update loop condition.
            y = getVertex(tl)->Y;

            applyModifiers(pRepeatVertexModifiers, repeatVertexModifierFlags);

            // Extend to the bottom of the screen.
            if ((pRepeatVertexModifiers->Flags & CSD_EXTEND_DOWN) != 0)
            {
                for (size_t i = 0; i < r5.u32; i++)
                {
                    if (i == bl || i == br)
                        getVertex(i)->Y = std::lerp(0.0f, std::max(getVertex(i)->Y.get(), viewportHeight), pRepeatVertexModifiers->Extend.BottomRight.Y);
                }

                hasExtendedDown = true;
            }
        }
    }
    
    if ((flags & (CSD_REPEAT_LEFT | CSD_REPEAT_RIGHT | CSD_REPEAT_UP | CSD_REPEAT_DOWN)) == 0)
        drawOriginal();

    ctx.r1.u32 += (size + 0x0F) & ~0x0F;
}

// Sonicteam::CPlatformMarathon::Draw
PPC_FUNC_IMPL(__imp__sub_826315C8);
PPC_FUNC(sub_826315C8)
{
    // r3 = Sonicteam::CPlatformMarathon*
    // r4 = Vertex[r5]
    // r5 = Vertex Count

    Draw(ctx, base, __imp__sub_826315C8, 0x14);
}

// Sonicteam::CPlatformMarathon::DrawNoTex
PPC_FUNC_IMPL(__imp__sub_82631718);
PPC_FUNC(sub_82631718)
{
    // r3 = Sonicteam::CPlatformMarathon*
    // r4 = Vertex[r5]
    // r5 = Vertex Count

    Draw(ctx, base, __imp__sub_82631718, 0x0C);
}

// Set CSD scale.
PPC_FUNC_IMPL(__imp__sub_828C78E0);
PPC_FUNC(sub_828C78E0)
{
    ctx.f1.f64 = 1280.0;
    ctx.f2.f64 = 720.0;

    __imp__sub_828C78E0(ctx, base);
}

// Sonicteam::EventEntityTask::Update
PPC_FUNC_IMPL(__imp__sub_8264AC48);
PPC_FUNC(sub_8264AC48)
{
    if (Config::CutsceneAspectRatio == ECutsceneAspectRatio::Original)
        BlackBar::Show();

    __imp__sub_8264AC48(ctx, base);
}

// Sonicteam::EndingMode::Update
PPC_FUNC_IMPL(__imp__sub_824A4A40);
PPC_FUNC(sub_824A4A40)
{
    BlackBar::Show();

    __imp__sub_824A4A40(ctx, base);
}

// Sonicteam::HUDRaderMap::Update
PPC_FUNC_IMPL(__imp__sub_824F1538);
PPC_FUNC(sub_824F1538)
{
    const auto pHUDRaderMap = static_cast<Sonicteam::HUDRaderMap*>(reinterpret_cast<Sonicteam::SoX::Engine::Task*>(base + ctx.r3.u32));

    __imp__sub_824F1538(ctx, base);

    pHUDRaderMap->m_spMaskTexture->m_Width = g_radarMapScale;
    pHUDRaderMap->m_spMaskTexture->m_Height = g_radarMapScale;
    pHUDRaderMap->m_X = g_radarMapX - g_radarMapCoverWidth / 2;
    pHUDRaderMap->m_Y = g_radarMapY - g_radarMapCoverHeight / 2;
}

// Sonicteam::CObjBalloonIconDrawable::Draw
PPC_FUNC_IMPL(__imp__sub_82352220);
PPC_FUNC(sub_82352220)
{
    const auto pCObjBalloonIconDrawable = reinterpret_cast<Sonicteam::CObjBalloonIconDrawable*>(base + ctx.r3.u32);

    auto scaleX = 1.0f * g_aspectRatioGameplayScale;
    auto scaleY = g_aspectRatio * g_aspectRatioGameplayScale;

    if (g_aspectRatio > WIDE_ASPECT_RATIO)
    {
        const auto ratio = g_aspectRatio / WIDE_ASPECT_RATIO;

        scaleX /= ratio;
        scaleY /= ratio;
    }

    pCObjBalloonIconDrawable->m_Vertices[0].X = -scaleX;
    pCObjBalloonIconDrawable->m_Vertices[0].Y = 0.0f;

    pCObjBalloonIconDrawable->m_Vertices[1].X = -scaleX;
    pCObjBalloonIconDrawable->m_Vertices[1].Y = scaleY;

    pCObjBalloonIconDrawable->m_Vertices[2].X = scaleX;
    pCObjBalloonIconDrawable->m_Vertices[2].Y = 0.0f;

    pCObjBalloonIconDrawable->m_Vertices[3].X = scaleX;
    pCObjBalloonIconDrawable->m_Vertices[3].Y = scaleY;

    __imp__sub_82352220(ctx, base);
}

// Sonicteam::MovieObject::~MovieObject
PPC_FUNC_IMPL(__imp__sub_8264D3C8);
PPC_FUNC(sub_8264D3C8)
{
    g_isMoviePlaying = false;

    __imp__sub_8264D3C8(ctx, base);
}

// Sonicteam::MovieObjectWmv::Draw
PPC_FUNC_IMPL(__imp__sub_8264CC90);
PPC_FUNC(sub_8264CC90)
{
    const auto pMovieObjectWmv = reinterpret_cast<Sonicteam::MovieObjectWmv*>(base + ctx.r3.u32);

    g_isMoviePlaying = true;

    static XXH64_hash_t lastMovieNameHash{};
    static bool movieUsesCustomDimensions{};
    static float movieLeft{};
    static float movieRight{};
    static float movieTop{};
    static float movieBottom{};

    const auto movieNameHash = HashStr(pMovieObjectWmv->m_FilePath.c_str());

    if (movieNameHash != lastMovieNameHash)
    {
        lastMovieNameHash = movieNameHash;
        movieUsesCustomDimensions = pMovieObjectWmv->m_UseCustomDimensions;
        movieLeft = pMovieObjectWmv->m_Left;
        movieRight = pMovieObjectWmv->m_Right;
        movieTop = pMovieObjectWmv->m_Top;
        movieBottom = pMovieObjectWmv->m_Bottom;

        LOGFN_UTILITY("Movie: {} - {}x{}", pMovieObjectWmv->m_FilePath.c_str(), pMovieObjectWmv->m_Width.get(), pMovieObjectWmv->m_Height.get());
    }

    const auto aspectRatioMovie = static_cast<float>(pMovieObjectWmv->m_Width.get()) / static_cast<float>(pMovieObjectWmv->m_Height.get());

    float width{}, height{}, left{}, right{}, top{}, bottom{};

    MovieModifier movieModifier{};

    if (const auto pMovieModifier = FindHash(g_movieModifiers, movieNameHash))
        movieModifier = *pMovieModifier;

    if ((movieModifier.Flags & MOVIE_BGM) != 0)
    {
        if (const auto pAudioEngine = Sonicteam::AudioEngineXenon::GetInstance())
            SetMovieVolume(pMovieObjectWmv, pAudioEngine->m_MusicVolume);
    }

    if (movieUsesCustomDimensions)
    {
        auto movieRectLeft = movieLeft;
        auto movieRectRight = movieRight;
        auto movieRectTop = movieTop;
        auto movieRectBottom = movieBottom;

        if (g_aspectRatio > aspectRatioMovie)
        {
            // Scale width at wide aspect ratios.
            movieRectLeft = movieLeft / (g_aspectRatio / aspectRatioMovie);
            movieRectRight = movieRight / (g_aspectRatio / aspectRatioMovie);
        }
        else
        {
            // Scale height at narrow aspect ratios.
            movieRectTop = movieTop / (aspectRatioMovie / g_aspectRatio);
            movieRectBottom = movieBottom / (aspectRatioMovie / g_aspectRatio);
        }

        auto movieRectCentreX = (movieRectLeft + movieRectRight) / 2.0f;
        auto movieRectCentreY = (movieRectTop + movieRectBottom) / 2.0f;

        width = movieRectRight - movieRectLeft;
        height = movieRectTop - movieRectBottom;

        left = movieRectCentreX - (width / 2.0f);
        right = movieRectCentreX + (width / 2.0f);
        top = movieRectCentreY + (height / 2.0f);
        bottom = movieRectCentreY - (height / 2.0f);
    }
    else
    {
        width = 2.0f;
        height = 2.0f;

        if (g_aspectRatio > aspectRatioMovie)
        {
            if ((movieModifier.Flags & MOVIE_CROP_WIDE) != 0)
            {
                // Crop vertically at wide aspect ratios.
                height = 2.0f * (g_aspectRatio / aspectRatioMovie);
            }
            else
            {
                // Pillarbox at wide aspect ratios.
                width = 2.0f * (aspectRatioMovie / g_aspectRatio);
            }
        }
        else
        {
            if ((movieModifier.Flags & MOVIE_CROP_NARROW) != 0)
            {
                // Crop horizontally at narrow aspect ratios.
                width = 2.0f * (aspectRatioMovie / g_aspectRatio);
            }
            else
            {
                // Letterbox at narrow aspect ratios.
                height = 2.0f * (g_aspectRatio / aspectRatioMovie);
            }
        }

        left = -width / 2.0f;
        right = (width / 2.0f) * 2.0f;
        top = height / 2.0f;
        bottom = (-height / 2.0f) * 2.0f;
    }

    pMovieObjectWmv->m_UseCustomDimensions = true;
    pMovieObjectWmv->m_Left = left;
    pMovieObjectWmv->m_Right = right;
    pMovieObjectWmv->m_Top = top;
    pMovieObjectWmv->m_Bottom = bottom;

    __imp__sub_8264CC90(ctx, base);
}

static void ReplaceTextVariables(const Sonicteam::TextEntity* in_pTextEntity)
{
    if (!in_pTextEntity || !in_pTextEntity->m_VariableVertexCount)
        return;

    const auto& pftModifier = Config::GetPreferredControllerIcons() == EControllerIcons::PlayStation
        ? g_buttonCropsPS3
        : g_buttonCropsXenon;

    const auto variables = Sonicteam::TextCard::MapVariables(in_pTextEntity->m_pVariables);
    const auto relativeVariableCount = in_pTextEntity->GetRelativeVariableCount(in_pTextEntity->m_PageIndex);

    int pageVariableIndex{};
    int pagePictureCount{};

    for (int i = 0; i < in_pTextEntity->m_Page.size(); i++)
    {
        const auto c = ByteSwap(in_pTextEntity->m_Page.c_str()[i]);

        if (c != u'$')
            continue;

        const auto globalVariableIndex = relativeVariableCount + pageVariableIndex;

        // Some strings may have more placeholder
        // characters than variables in the map.
        if (globalVariableIndex >= variables.size())
            break;

        const auto& variable = variables[globalVariableIndex];

        if (variable.first == "picture")
        {
            const auto hash = HashStr(variable.second);
            const auto pBaseParams = FindHash(g_buttonCropsXenon, hash);
            const auto pNewParams = FindHash(pftModifier, hash);

            if (pBaseParams && pNewParams)
            {
                const auto vi = pagePictureCount * 6;

                auto& v0 = in_pTextEntity->m_pVariableVertices[vi + 0];
                auto& v1 = in_pTextEntity->m_pVariableVertices[vi + 1];
                auto& v2 = in_pTextEntity->m_pVariableVertices[vi + 2];
                auto& v3 = in_pTextEntity->m_pVariableVertices[vi + 3];
                auto& v4 = in_pTextEntity->m_pVariableVertices[vi + 4];
                auto& v5 = in_pTextEntity->m_pVariableVertices[vi + 5];

                const auto centreX = (v0.X + v2.X) / 2.0f;
                const auto widthAdjust = static_cast<float>(pNewParams->Width) / static_cast<float>(pBaseParams->Width);

                const auto adjust = [&](auto& in_rVertex)
                {
                    in_rVertex.X = centreX + (in_rVertex.X - centreX) * widthAdjust;
                };

                const auto& [rMin, rMax] = PIXELS_TO_UV_COORDS(g_fontPictureWidth, g_fontPictureHeight, pNewParams->X, pNewParams->Y, pNewParams->Width, pNewParams->Height);

                // Bottom Left (Triangle 1)
                adjust(v0);
                v0.U = rMin.x;
                v0.V = rMin.y;

                // Top Left (Triangle 1)
                adjust(v1);
                v1.U = rMin.x;
                v1.V = rMax.y;

                // Top Right (Triangle 1)
                adjust(v2);
                v2.U = rMax.x;
                v2.V = rMax.y;

                // Bottom Left (Triangle 2)
                adjust(v3);
                v3.U = rMin.x;
                v3.V = rMin.y;

                // Top Right (Triangle 2)
                adjust(v4);
                v4.U = rMax.x;
                v4.V = rMax.y;

                // Bottom Right (Triangle 2)
                adjust(v5);
                v5.U = rMax.x;
                v5.V = rMin.y;

                pagePictureCount++;
            }
        }

        pageVariableIndex++;
    }
}

void SetTextEntityModifier(Sonicteam::TextEntity* in_pTextEntity, const uint64_t in_flags)
{
    if (!in_pTextEntity)
        return;

    const auto pTextModifier = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uint8_t*>(in_pTextEntity) + sizeof(Sonicteam::TextEntity));

    *pTextModifier = in_flags;

    in_pTextEntity->m_FieldDD = true;
    in_pTextEntity->Update();
}

class TextEntityEx : public Sonicteam::TextEntity
{
public:
    uint64_t m_Modifier{};
};

void TextEntityAlloc(PPCRegister& r3)
{
    r3.u32 = sizeof(TextEntityEx);
}

// Sonicteam::TextEntity::TextEntity
PPC_FUNC_IMPL(__imp__sub_8262DC60);
PPC_FUNC(sub_8262DC60)
{
    const auto pTextEntity = reinterpret_cast<TextEntityEx*>(base + ctx.r3.u32);

    pTextEntity->m_Modifier = CSD_ALIGN_CENTER;

    __imp__sub_8262DC60(ctx, base);
}

// Sonicteam::TextEntity::Draw
PPC_FUNC_IMPL(__imp__sub_8262D868);
PPC_FUNC(sub_8262D868)
{
    const auto pTextEntity = reinterpret_cast<TextEntityEx*>(base + ctx.r3.u32);

    auto flags = pTextEntity->m_Modifier;

    if (!AppMarathonRecomp::ms_RenderUI || (flags & CSD_SKIP) != 0 || ((flags & CSD_LIFE_COUNTER) != 0 && Config::DisableLives))
    {
        for (size_t i = 0; i < pTextEntity->m_TextVertexCount; i++)
            pTextEntity->m_pTextVertices[i].Color.A(0);

        for (size_t i = 0; i < pTextEntity->m_VariableVertexCount; i++)
            pTextEntity->m_pVariableVertices[i].Color.A(0);

        return;
    }

    const auto x = pTextEntity->m_X;
    const auto y = pTextEntity->m_Y;
    const auto scaleX = pTextEntity->m_ScaleX;
    const auto scaleY = pTextEntity->m_ScaleY;

    auto offsetX = 0.0f;
    auto offsetY = 0.0f;
    auto scale = g_aspectRatioScale;

    if (Config::UIAlignmentMode == EUIAlignmentMode::Centre || BlackBar::IsVisible())
    {
        if (g_aspectRatio > WIDE_ASPECT_RATIO)
        {
            flags |= CSD_ALIGN_IGNORE_PREFERENCE_H;
        }
        else if (g_aspectRatio < WIDE_ASPECT_RATIO)
        {
            flags |= CSD_ALIGN_IGNORE_PREFERENCE_V;
        }
    }

    // Ensure subtitle text appears inside event viewport.
    if ((flags & CSD_EVENT) != 0)
    {
        if (g_isMoviePlaying || Config::CutsceneAspectRatio == ECutsceneAspectRatio::Original)
        {
            flags |= (CSD_ALIGN_IGNORE_PREFERENCE_H | CSD_ALIGN_IGNORE_PREFERENCE_V);
        }
        else
        {
            flags &= ~(CSD_ALIGN_IGNORE_PREFERENCE_H | CSD_ALIGN_IGNORE_PREFERENCE_V);
        }
    }

    if ((flags & CSD_ALIGN_IGNORE_PREFERENCE_H) != 0)
        flags &= ~(CSD_ALIGN_LEFT | CSD_ALIGN_RIGHT);

    if ((flags & CSD_ALIGN_IGNORE_PREFERENCE_V) != 0)
        flags &= ~(CSD_ALIGN_TOP | CSD_ALIGN_BOTTOM);

    if ((flags & CSD_ALIGN_RIGHT) != 0)
        offsetX = g_aspectRatioOffsetX * 2.0f;
    else if ((flags & CSD_ALIGN_LEFT) == 0)
        offsetX = g_aspectRatioOffsetX;

    if ((flags & CSD_ALIGN_BOTTOM) != 0)
        offsetY = g_aspectRatioOffsetY * 2.0f;
    else if ((flags & CSD_ALIGN_TOP) == 0)
        offsetY = g_aspectRatioOffsetY;

    const auto fitScale = std::min((static_cast<float>(Video::s_viewportWidth) / 1280.0f) / g_aspectRatioScale, 1.0f);

    scale *= fitScale;

    if ((flags & CSD_ALIGN_RIGHT) != 0)
        offsetX += 1280.0f * (1.0f - fitScale) * g_aspectRatioScale;
    else if ((flags & CSD_ALIGN_LEFT) == 0)
        offsetX += g_aspectRatioOffsetX + 640.0f * (1.0f - fitScale) * g_aspectRatioScale - g_aspectRatioOffsetX;

    if ((flags & CSD_ALIGN_BOTTOM) != 0)
        offsetY += 720.0f * (1.0f - fitScale) * g_aspectRatioScale;
    else if ((flags & CSD_ALIGN_TOP) == 0)
        offsetY += g_aspectRatioOffsetY + 360.0f * (1.0f - fitScale) * g_aspectRatioScale - g_aspectRatioOffsetY;

    pTextEntity->m_X = offsetX + pTextEntity->m_X * scale;
    pTextEntity->m_Y = offsetY + pTextEntity->m_Y * scale;
    pTextEntity->m_ScaleX = scale;
    pTextEntity->m_ScaleY = scale;

    __imp__sub_8262D868(ctx, base);

    pTextEntity->m_X = x;
    pTextEntity->m_Y = y;
    pTextEntity->m_ScaleX = scaleX;
    pTextEntity->m_ScaleY = scaleY;

    ReplaceTextVariables(pTextEntity);
}

// Sonicteam::HUDMainMenu::Destroy
PPC_FUNC_IMPL(__imp__sub_824E2978);
PPC_FUNC(sub_824E2978)
{
    g_bgArrows.clear();
    g_fgArrows.clear();

    __imp__sub_824E2978(ctx, base);
}

// Sonicteam::HUDMainMenu::Update
PPC_FUNC_IMPL(__imp__sub_824E11D0);
PPC_FUNC(sub_824E11D0)
{
    const auto pHUDMainMenu = reinterpret_cast<Sonicteam::HUDMainMenu*>(base + ctx.r3.u32 - 8);

    static constexpr double HIDE_TEXT_OFFSET = -100000.0f;

    const auto isTrialSelect = MainMenuTaskPatches::s_state >= 12 && MainMenuTaskPatches::s_state <= 15;

    const auto isTag = MainMenuTaskPatches::s_state == Sonicteam::MainMenuTask::MainMenuState_Tag ||
                       MainMenuTaskPatches::s_state == Sonicteam::MainMenuTask::MainMenuState_Tag1PSelect ||
                       MainMenuTaskPatches::s_state == Sonicteam::MainMenuTask::MainMenuState_ExitToStage;

    auto pHudTextRoot = pHUDMainMenu->m_spHudTextRoot;

    static bool preservedTextParams{};
    static float multiplayerTextOffsetY{};
    static float tagTextOffsetY{};
    static float battleTextOffsetY{};

    while (pHudTextRoot)
    {
        if (pHudTextRoot->m_SceneName == "main_menu")
        {
            if (pHudTextRoot->m_CastName == "multi_player")
            {
                if (!preservedTextParams)
                    multiplayerTextOffsetY = pHudTextRoot->m_OffsetY;

                pHudTextRoot->m_OffsetY = isTrialSelect ? HIDE_TEXT_OFFSET : multiplayerTextOffsetY;
            }
            else if (pHudTextRoot->m_CastName == "tag")
            {
                if (!preservedTextParams)
                    tagTextOffsetY = pHudTextRoot->m_OffsetY;

                pHudTextRoot->m_OffsetY = (isTrialSelect || isTag) ? HIDE_TEXT_OFFSET : tagTextOffsetY;
            }
            else if (pHudTextRoot->m_CastName == "battle")
            {
                if (!preservedTextParams)
                    battleTextOffsetY = pHudTextRoot->m_OffsetY;

                pHudTextRoot->m_OffsetY = isTrialSelect ? HIDE_TEXT_OFFSET : battleTextOffsetY;
            }
        }

        pHudTextRoot = pHudTextRoot->m_spNext;
    }

    preservedTextParams = true;

    // Draw faded letterbox at narrow aspect ratios.
    if (!OptionsMenu::s_isVisible && g_aspectRatio < NARROW_ASPECT_RATIO_MAIN_MENU)
    {
        BlackBar::Show(true);
        BlackBar::SetBorderMargin(Scale(BlackBar::ms_MenuBorderMargin, true));
    }

    __imp__sub_824E11D0(ctx, base);
}

// Sonicteam::Spanverse::_acmSubtitle::ExecCallingNow
PPC_FUNC_IMPL(__imp__sub_82666490);
PPC_FUNC(sub_82666490)
{
    const auto pAcmSubtitle = reinterpret_cast<Sonicteam::Spanverse::_acmSubtitle*>(base + ctx.r3.u32);

    SetTextEntityModifier(pAcmSubtitle->m_spTextEntity.get(), CSD_ALIGN_BOTTOM | CSD_EVENT);

    __imp__sub_82666490(ctx, base);
}

// Sonicteam::HUDMainDisplay::Update
PPC_FUNC_IMPL(__imp__sub_824DCF40);
PPC_FUNC(sub_824DCF40)
{
    const auto pHUDMainDisplay = reinterpret_cast<Sonicteam::HUDMainDisplay*>(base + ctx.r3.u32);

    SetTextEntityModifier(pHUDMainDisplay->m_Field184.get(), CSD_ALIGN_RIGHT);
    SetTextEntityModifier(pHUDMainDisplay->m_spTrickPointText.get(), CSD_ALIGN_RIGHT);
    SetTextEntityModifier(pHUDMainDisplay->m_Field194.get(), CSD_ALIGN_RIGHT);
    SetTextEntityModifier(pHUDMainDisplay->m_spSavePointTimeText.get(), CSD_ALIGN_BOTTOM);

    __imp__sub_824DCF40(ctx, base);
}

// Sonicteam::HintWindowTask::Update
PPC_FUNC_IMPL(__imp__sub_824D12F0);
PPC_FUNC(sub_824D12F0)
{
    const auto pHintWindowTask = reinterpret_cast<Sonicteam::HintWindowTask*>(base + ctx.r3.u32);

    SetTextEntityModifier(pHintWindowTask->m_Field8C.get(), CSD_ALIGN_BOTTOM);
    SetTextEntityModifier(pHintWindowTask->m_Field94.get(), CSD_ALIGN_BOTTOM);

    __imp__sub_824D12F0(ctx, base);
}

// Sonicteam::MessageWindowTask::Update
PPC_FUNC_IMPL(__imp__sub_82507E68);
PPC_FUNC(sub_82507E68)
{
    const auto pMessageWindowTask = reinterpret_cast<Sonicteam::MessageWindowTask*>(base + ctx.r3.u32);

    SetTextEntityModifier(pMessageWindowTask->m_Field90.get(), CSD_ALIGN_BOTTOM);
    SetTextEntityModifier(pMessageWindowTask->m_Field98.get(), CSD_ALIGN_BOTTOM);

    __imp__sub_82507E68(ctx, base);
}

// Sonicteam::TextFontPicture::LoadResource
PPC_FUNC_IMPL(__imp__sub_8263CC40);
PPC_FUNC(sub_8263CC40)
{
    const auto pTextFontPicture = reinterpret_cast<Sonicteam::TextFontPicture*>(base + ctx.r3.u32);

    __imp__sub_8263CC40(ctx, base);

    g_fontPictureWidth = pTextFontPicture->m_TextureWidth;
    g_fontPictureHeight = pTextFontPicture->m_TextureHeight;
}

// Sonicteam::HUDGoldMedal::Update
PPC_FUNC_IMPL(__imp__sub_824D5C08);
PPC_FUNC(sub_824D5C08)
{
    const auto pHUDGoldMedal = static_cast<Sonicteam::HUDGoldMedal*>(reinterpret_cast<Sonicteam::SoX::Engine::Task*>(base + ctx.r3.u32));

    for (auto& spTextEntity : pHUDGoldMedal->m_TextEntities)
    {
        uint64_t flags = CSD_ALIGN_CENTER;

        if (AchievementMenu::s_state == AchievementMenuState::Achievements)
            flags |= CSD_SKIP;

        SetTextEntityModifier(spTextEntity.get(), flags);
    }

    __imp__sub_824D5C08(ctx, base);
}

// Sonicteam::MainMenuExpositionTask::Update
PPC_FUNC_IMPL(__imp__sub_824FD868);
PPC_FUNC(sub_824FD868)
{
    const auto pMainMenuExpositionTask = static_cast<Sonicteam::MainMenuExpositionTask*>(reinterpret_cast<Sonicteam::SoX::Engine::Task*>(base + ctx.r3.u32));

    // Default fade speed is 15 frames at 60 FPS.
    pMainMenuExpositionTask->m_FadeSpeed = static_cast<float>((1.0 / 15.0) * (60.0 * AppMarathonRecomp::ms_DeltaTime));

    SetTextEntityModifier(pMainMenuExpositionTask->m_spDescriptionEntity.get(), CSD_ALIGN_CENTER);
    SetTextEntityModifier(pMainMenuExpositionTask->m_spPrevDescriptionEntity.get(), CSD_ALIGN_CENTER);

    __imp__sub_824FD868(ctx, base);
}

const xxHashMap<MovieModifier> g_movieModifiers =
{
    { HashStr("sound\\title_loop_GBn.wmv"), { MOVIE_CROP_NARROW | MOVIE_BGM } }
};
