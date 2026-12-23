#include "camera_patches.h"
#include <api/Marathon.h>
#include <hid/peripheral/gamepad.h>
#include <hid/peripheral/keyboard.h>
#include <hid/peripheral/mouse.h>
#include <hid/hid.h>
#include <patches/aspect_ratio_patches.h>
#include <patches/MainMenuTask_patches.h>
#include <user/config.h>
#include <app.h>

static class MainMenuCameraUpdateEvent : public ContextHookEvent<Sonicteam::MainMenuTask>
{
public:
    void Update(Sonicteam::MainMenuTask* pThis, float deltaTime) override
    {
        auto pMainMode = pThis->GetParentTask<Sonicteam::MainMode>();

        if (!pMainMode)
            return;

        pMainMode->m_spSelectCamera->Update();
    }
}
g_mainMenuCameraUpdateEvent{};

void CameraPatches::Init()
{
    MainMenuTaskPatches::s_events.push_back(&g_mainMenuCameraUpdateEvent);
}

void CameraImp_SetFOV(PPCRegister& f1)
{
    if (g_aspectRatio >= WIDE_ASPECT_RATIO)
        return;

    f1.f64 = 2.0 * atan(tan(0.5 * f1.f64) / g_aspectRatio * WIDE_ASPECT_RATIO);
}

void SonicCamera_InvertAzDrive(PPCRegister& f12)
{
    // X is inverted by default.
    if (Config::HorizontalCamera == ECameraRotationMode::Reverse)
        return;
    
    f12.f64 = -f12.f64;
}

void SonicCamera_InvertAltDrive(PPCRegister& f12)
{
    // Y is not inverted by default.
    if (Config::VerticalCamera == ECameraRotationMode::Normal)
        return;
    
    f12.f64 = -f12.f64;
}

void DemoGMCamera_InvertYaw(PPCRegister& f0)
{
    // X is inverted by default.
    if (Config::HorizontalCamera == ECameraRotationMode::Reverse)
        return;

    f0.f64 = -f0.f64;
}

void DemoGMCamera_InvertPitch(PPCRegister& f0)
{
    // Y is inverted by default.
    if (Config::VerticalCamera == ECameraRotationMode::Reverse)
        return;

    f0.f64 = -f0.f64;
}

// Tuned for 50% sensitivity to be a solid middle ground for the default.
static constexpr float k_mouseSensitivityBase = 0.00345f;

static bool GetRelativeMouseForPlayer(const uint32_t in_playerIndex, float* out_x, float* out_y)
{
    bool result{};
    float x{}, y{};

    const auto pUser = HID::GetManager()->FindUser(in_playerIndex);

    if (pUser)
    {
        if (const auto pMouse = static_cast<HID::Mouse*>(pUser->FindPeripheral(HID::Mouse::ID)))
        {
            // Scale sensitivity exponentially to make increments a little less egregious in the upper half.
            const auto sensitivity = std::lerp(0.01f, 1.0f, std::powf(Config::MouseSensitivity, 3.0f));

            x = pMouse->RelativeX * sensitivity;
            y = pMouse->RelativeY * sensitivity;

            if (Config::HorizontalCamera == ECameraRotationMode::Reverse)
                x = -x;

            if (Config::VerticalCamera == ECameraRotationMode::Reverse)
                y = -y;

            result = true;
        }
    }

    if (out_x)
        *out_x = x;

    if (out_y)
        *out_y = y;

    return result;
}

class SonicCameraEx : public Sonicteam::Camera::SonicCamera
{
public:
    enum MouseState : uint8_t
    {
        MouseState_Disabled,
        MouseState_Resetting,
        MouseState_Enabled
    };

    enum MouseOrbitAxis : uint8_t
    {
        MouseOrbitAxis_Distance = (0 << 0),
        MouseOrbitAxis_Yaw = (1 << 0),
        MouseOrbitAxis_Pitch = (1 << 1)
    };

    static constexpr float k_MouseOrbitDistanceInSpeed = 15.0f;
    static constexpr float k_MouseOrbitDistanceOutSpeed = 5.0f;

    MouseState m_MouseState;
    Sonicteam::SoX::Math::Vector m_MouseTransitionPosition;
    float m_MouseTransitionTime;
    float m_MouseInactiveTime;
    Sonicteam::SoX::Math::Vector m_MouseOrbit;
    float m_MouseOrbitDistanceInterp;

    void ConfigureMouse()
    {
        m_MouseState = SonicCameraEx::MouseState_Disabled;
        m_MouseTransitionPosition = m_Position;
        m_MouseTransitionTime = 0.0f;
        m_MouseInactiveTime = Config::MouseAutoCenterTime;
        m_MouseOrbit = m_Orbit;
        m_MouseOrbitDistanceInterp = m_Orbit.X;
    }

    void ResetMouseOrbit(std::underlying_type_t<MouseOrbitAxis> in_resetAxes)
    {
        if (in_resetAxes)
        {
            const auto dx = m_Position.X - m_Target.X;
            const auto dy = m_Position.Y - m_Target.Y;
            const auto dz = m_Position.Z - m_Target.Z;

            if ((in_resetAxes & MouseOrbitAxis_Yaw) != 0)
                m_MouseOrbit.Y = std::atan2(dx, dz);

            if ((in_resetAxes & MouseOrbitAxis_Pitch) != 0)
            {
                m_MouseOrbit.Z = Sonicteam::SoX::Math::ToRadians(-10.0f);
            }
            else
            {
                m_MouseOrbit.Z = -std::atan2(dy, std::sqrt(dx * dx + dz * dz));
            }
        }

        StartMouseTransition(m_Position);
    }

    void SyncMouseToOrbit()
    {
        m_MouseOrbit.Y = m_Orbit.Y;
        m_MouseOrbit.Z = m_Orbit.Z;
    }

    void StartMouseTransition(const Sonicteam::SoX::Math::Vector& in_rStart)
    {
        m_MouseTransitionPosition = in_rStart - m_Target;
        m_MouseTransitionTime = 0.0f;
    }

    Sonicteam::Player::Object* GetPlayer()
    {
        const auto pGame = static_cast<Sonicteam::GameImp*>(m_spGame.get());
        const auto playerIndex = pGame->GetPlayerIndexFromActorID(m_TargetActorID);

        return pGame->GetPlayer(playerIndex);
    }

    bool IsTransitioning()
    {
        return m_TransitionTime < m_TransitionDuration;
    }

    bool IsFreeCamera()
    {
        const auto pPlayer = GetPlayer();

        if (!pPlayer)
            return true;

        // TODO: use RTTI for type checking.
        if (pPlayer->GetPostureControlType() == Sonicteam::Player::Object::PostureControlType_Normal)
        {
            if (const auto pPostureControl = static_cast<Sonicteam::Player::PostureControl*>(pPlayer->m_spPostureControl.get()))
            {
                // Disable free camera when using guide paths, as it causes problems with
                // the camera getting too close to the player when intersecting loops.
                if (pPostureControl->GetPathGuide()->IsActive())
                    return false;
            }
        }

        const auto pStateMachine = pPlayer->GetStateMachine<Sonicteam::Player::State::Machine2>();

        if (!pStateMachine)
            return true;

        const auto pStateMachineContext = pStateMachine->GetContext<Sonicteam::Player::State::CommonContext>();
        
        if (!pStateMachineContext)
            return true;

        // HACK: These classes don't inherit CommonContext, so we can't access
        // the flags we need to determine the player's state. In these cases,
        // we'll just fall back to acceleration-based mouse look.
        static std::array<uint32_t, 2> commonContextNonDerivatives =
        {
            0x8200A728, // Sonicteam::Player::State::FastContext
            0x8200ADD8  // Sonicteam::Player::State::SnowBoardContext
        };

        for (const auto& rVftable : commonContextNonDerivatives)
        {
            if (rVftable == pStateMachineContext->Sonicteam::Player::IPlugIn::m_pVftable.ptr)
                return false;
        }

        static std::array<int, 2> allowedStates =
        {
            Sonicteam::Player::State::State_CommonWideSpring,
            Sonicteam::Player::State::State_CommonBalancer
        };

        for (const auto& rStateId : allowedStates)
        {
            if (pStateMachine->m_StateID == rStateId)
                return true;
        }

        // TODO: figure out the true source of these flags, pulling them from a
        // random plugin that happens to store a copy of them feels a bit wrong.
        if (const auto pGravity = pPlayer->m_spGravity.get())
        {
            if ((pGravity->m_Flags.get() & Sonicteam::Player::PostureControlFlags_Rope) != 0)
                return true;

            if ((pGravity->m_Flags.get() & Sonicteam::Player::PostureControlFlags_LightDash) != 0)
                return false;
        }

        const auto flags = pStateMachineContext->m_CommonContextIFFlags3.get();

        const auto miscFlags = pStateMachineContext->GetMiscFlags(Sonicteam::Player::State::CommonMiscFlagsSlot_100) &&
                               pStateMachineContext->GetMiscFlags(Sonicteam::Player::State::CommonMiscFlagsSlot_10C);

        return (flags & Sonicteam::Player::CommonContextIFFlags_OutOfControl) == 0 && !miscFlags;
    }
};

void SonicCamera_Alloc(PPCRegister& r3)
{
    r3.u32 = sizeof(SonicCameraEx);
}

// Sonicteam::Camera::SonicCamera::LoadParams
PPC_FUNC_IMPL(__imp__sub_82192218);
PPC_FUNC(sub_82192218)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(base + ctx.r3.u32);

    __imp__sub_82192218(ctx, base);

    pSonicCamera->ConfigureMouse();
}

void SonicCamera_RedirectOrbitToMouse(PPCRegister& r31, PPCRegister& r4)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(g_memory.Translate(r31.u32));

    if (pSonicCamera->m_MouseState != SonicCameraEx::MouseState_Enabled)
        return;

    // Use original camera orbit to allow
    // acceleration-based mouse look to work.
    if (!pSonicCamera->IsFreeCamera())
        return;

    r4.u32 = g_memory.MapVirtual(&pSonicCamera->m_MouseOrbit);
}

bool SonicCamera_SkipCollisionFallback(PPCRegister& r31)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(g_memory.Translate(r31.u32));

    return !pSonicCamera->IsTransitioning() && pSonicCamera->m_MouseState == SonicCameraEx::MouseState_Enabled;
}

void SonicCamera_MouseLook(PPCRegister& r31, PPCRegister& r5, PPCRegister& in_deltaTime)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(g_memory.Translate(r31.u32));
    const auto pDoc = reinterpret_cast<Sonicteam::DocMarathonState*>(pSonicCamera->m_pDoc.get());

    if ((pDoc->m_UpdateFlags.get() & Sonicteam::DocMarathonImp::UpdateFlags_Pause) != 0)
        return;

    // Only enable mouse look for the standard camera.
    if (pSonicCamera->m_Type != Sonicteam::Camera::CameraMode::CameraType_CameraTargetAtPosition)
        return;

    const auto pOutput = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r5.u32));

    const auto pGame = static_cast<Sonicteam::GameImp*>(pSonicCamera->m_spGame.get());
    const auto playerIndex = pGame->GetPlayerIndexFromActorID(pSonicCamera->m_TargetActorID);

    float x{}, y{};
    const auto hasMouse = GetRelativeMouseForPlayer(playerIndex, &x, &y);

    // Yaw and pitch are inverted for this camera.
    x = -x;
    y = -y;

    if (!hasMouse)
        return;

    switch (pSonicCamera->m_MouseState)
    {
        case SonicCameraEx::MouseState_Disabled:
        {
            if (std::fabsf(x) > 0.0f || std::fabsf(y) > 0.0f)
            {
                // Sync current camera orbit to mouse orbit.
                pSonicCamera->SyncMouseToOrbit();
                pSonicCamera->StartMouseTransition(*pOutput);
                pSonicCamera->m_MouseState = SonicCameraEx::MouseState_Enabled;
            }

            return;
        }

        case SonicCameraEx::MouseState_Resetting:
            pSonicCamera->ResetMouseOrbit(SonicCameraEx::MouseOrbitAxis_Yaw);
            pSonicCamera->m_MouseState = SonicCameraEx::MouseState_Disabled;
            return;

        case SonicCameraEx::MouseState_Enabled:
        {
            const auto pMutator = HID::GetManager()->FindUser(playerIndex)->GetMutator();

            if (pMutator && pMutator->GetType() == HID::PeripheralType::Gamepad)
            {
                const auto padState = pMutator->GetState();

                // Right stick moved beyond threshold, reset back to original camera behaviour.
                if (std::abs(padState.sThumbRX) >= 8000 || std::abs(padState.sThumbRY) >= 8000)
                {
                    pSonicCamera->m_MouseState = SonicCameraEx::MouseState_Resetting;
                    return;
                }
            }

            if (Config::MouseAutoCenter)
            {
                if (std::fabsf(x) > 0.0f || std::fabsf(y) > 0.0f)
                {
                    pSonicCamera->m_MouseInactiveTime = 0.0f;
                }
                else
                {
                    pSonicCamera->m_MouseInactiveTime += AppMarathonRecomp::ms_DeltaTime;
                }

                if (pSonicCamera->m_MouseInactiveTime >= Config::MouseAutoCenterTime)
                {
                    pSonicCamera->m_MouseState = SonicCameraEx::MouseState_Resetting;
                    return;
                }
            }
            else
            {
                pSonicCamera->m_MouseInactiveTime = 0.0f;
            }

            // Fall back to acceleration-based mouse look.
            if (!pSonicCamera->IsFreeCamera())
            {
                pSonicCamera->m_Acceleration.X = x;
                pSonicCamera->m_Acceleration.Y = y;
            
                pSonicCamera->ResetMouseOrbit(SonicCameraEx::MouseOrbitAxis_Yaw);
                pSonicCamera->StartMouseTransition(*pOutput);
            
                return;
            }

            break;
        }
    }

    static constexpr float maxPitch = Sonicteam::SoX::Math::ToRadians(45.0f);

    // Maps relative mouse X/Y to expected values for the orbit vector.
    // X = Distance, Y = Yaw (wrapped pi squared), Z = Pitch (45 degrees clamped in radians).
    // This vector is usually used for interpolating the camera position to look ahead of the player.
    pSonicCamera->m_MouseOrbit.X = pSonicCamera->m_Orbit.X;
    pSonicCamera->m_MouseOrbit.Y = Sonicteam::SoX::Math::WrapAngle(pSonicCamera->m_MouseOrbit.Y + (x * k_mouseSensitivityBase));
    pSonicCamera->m_MouseOrbit.Z = std::clamp(pSonicCamera->m_MouseOrbit.Z + (y * k_mouseSensitivityBase), -maxPitch, maxPitch);

    auto normalisedOrbit = guest_stack_var<Sonicteam::SoX::Math::Vector>();

    GuestToHostFunction<Sonicteam::SoX::Math::Vector*>(sub_8218C4F0, normalisedOrbit.get(), &pSonicCamera->m_MouseOrbit);

    // Defines the shape cast distance to be from the player to the orbit position at max distance.
    auto distance = guest_stack_var<Sonicteam::SoX::Math::Distance>(pSonicCamera->m_Target, pSonicCamera->m_Target + *normalisedOrbit);
    auto context = guest_stack_var<Sonicteam::Camera::SonicCamera::MoveShapeCastListener::MoveShapeCastContext>();
    auto listener = guest_stack_var<Sonicteam::Camera::SonicCamera::MoveShapeCastListener>(context.get());

    auto targetDistance = pSonicCamera->m_Orbit.X.get();

    // Scales the distance of the camera to the player based on the shape cast hit position.
    if (pSonicCamera->m_spShapeCastA->CastShape(distance.get(), listener.get()))
        targetDistance = std::min(context->HitPosition.Distance(pSonicCamera->m_Target), targetDistance);

    const auto interpSpeed = targetDistance < pSonicCamera->m_MouseOrbitDistanceInterp
        ? SonicCameraEx::k_MouseOrbitDistanceInSpeed
        : SonicCameraEx::k_MouseOrbitDistanceOutSpeed;

    pSonicCamera->m_MouseOrbitDistanceInterp = std::lerp(pSonicCamera->m_MouseOrbitDistanceInterp, targetDistance, 1.0f - std::exp(-interpSpeed * in_deltaTime.f64));
    pSonicCamera->m_MouseOrbit.X = pSonicCamera->m_MouseOrbitDistanceInterp;

    GuestToHostFunction<Sonicteam::SoX::Math::Vector*>(sub_8218C4F0, normalisedOrbit.get(), &pSonicCamera->m_MouseOrbit);

    const auto offset = Sonicteam::SoX::Math::Hermite(pSonicCamera->m_MouseTransitionPosition, *normalisedOrbit, pSonicCamera->m_MouseTransitionTime, 2.75f, in_deltaTime.f64);

    *pOutput = pSonicCamera->m_Target + offset;
}

// Sonicteam::Camera::SonicCamera::Reset
PPC_FUNC_IMPL(__imp__sub_82191200);
PPC_FUNC(sub_82191200)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(base + ctx.r3.u32);

    __imp__sub_82191200(ctx, base);

    pSonicCamera->ResetMouseOrbit(SonicCameraEx::MouseOrbitAxis_Yaw | SonicCameraEx::MouseOrbitAxis_Pitch);
}

// Sonicteam::Camera::SonicCamera::EndInterpolate
PPC_FUNC_IMPL(__imp__sub_82190710);
PPC_FUNC(sub_82190710)
{
    const auto pSonicCamera = reinterpret_cast<SonicCameraEx*>(base + ctx.r3.u32);

    __imp__sub_82190710(ctx, base);

    pSonicCamera->ResetMouseOrbit(SonicCameraEx::MouseOrbitAxis_Yaw);
}

// Sonicteam::Camera::DemoGMCamera::Update
PPC_FUNC_IMPL(__imp__sub_8218CAC0);
PPC_FUNC(sub_8218CAC0)
{
    const auto pDemoGMCamera = reinterpret_cast<Sonicteam::Camera::DemoGMCamera*>(base + ctx.r3.u32);
    const auto pDoc = reinterpret_cast<Sonicteam::DocMarathonState*>(pDemoGMCamera->m_pDoc.get());

    if ((pDoc->m_UpdateFlags.get() & Sonicteam::DocMarathonImp::UpdateFlags_Pause) != 0)
    {
        __imp__sub_8218CAC0(ctx, base);
        return;
    }

    const auto pGame = static_cast<Sonicteam::GameImp*>(pDemoGMCamera->m_spGame.get());

    float x{}, y{};
    GetRelativeMouseForPlayer(pGame->GetPlayerIndexFromActorID(pDemoGMCamera->m_TargetActorID), &x, &y);

    pDemoGMCamera->m_Yaw = pDemoGMCamera->m_Yaw + (x * k_mouseSensitivityBase);
    pDemoGMCamera->m_Pitch = pDemoGMCamera->m_Pitch + (y * k_mouseSensitivityBase);

    __imp__sub_8218CAC0(ctx, base);
}

// Sonicteam::Camera::SnipeCamera::Update
PPC_FUNC_IMPL(__imp__sub_8218EEB8);
PPC_FUNC(sub_8218EEB8)
{
    const auto pSnipeCamera = reinterpret_cast<Sonicteam::Camera::SnipeCamera*>(base + ctx.r3.u32);
    const auto pDoc = reinterpret_cast<Sonicteam::DocMarathonState*>(pSnipeCamera->m_pDoc.get());

    if ((pDoc->m_UpdateFlags.get() & Sonicteam::DocMarathonImp::UpdateFlags_Pause) != 0)
    {
        __imp__sub_8218EEB8(ctx, base);
        return;
    }

    // do you think god stays in heaven,
    // because he, too, lives in fear of what he's created?
    const auto pPlayer = pSnipeCamera->m_rPlayer.m_Node.m_pOwner->m_pOwner;

    float x{}, y{};
    GetRelativeMouseForPlayer(pPlayer->GetPlayerIndex(), &x, &y);

    pSnipeCamera->m_Yaw = pSnipeCamera->m_Yaw + (-x * k_mouseSensitivityBase);
    pSnipeCamera->m_Pitch = pSnipeCamera->m_Pitch + (y * k_mouseSensitivityBase);

    __imp__sub_8218EEB8(ctx, base);
}
