#include <api/Marathon.h>
#include <cpu/guest_stack_var.h>
#include <hid/message/messages.h>
#include <hid/hid.h>
#include <os/logger.h>
#include <user/config.h>
#include <app.h>

void OnRegisterPlayerActor(PPCRegister& r25)
{
    const auto pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(g_memory.Translate(r25.u32));

    if (const auto pUser = HID::GetManager()->GetUser(pPlayer->GetPlayerIndex()))
        pUser->BroadcastMessage<HID::MsgSetCharacterLED>(pPlayer->m_Name.c_str());
}

// Sonicteam::Player::Object::Object
// The constructor zeroes +0x200..+0x20C and +0x218 but not +0x214, then loads the first package,
// which passes that word to the plug-ins as flags; only the restart (vtable slot 2, sub_82195500)
// clears it. Heap garbage with bit 0x8 made AmigoChange push a FixCamera that was never popped,
// leaving the camera detached until the player died.
PPC_FUNC_IMPL(__imp__sub_82194D88);
PPC_FUNC(sub_82194D88)
{
    *reinterpret_cast<be<uint32_t>*>(base + ctx.r3.u32 + 0x214) = 0;
    __imp__sub_82194D88(ctx, base);
}

// Sonicteam::Player::State::TailsContext::Update
PPC_FUNC_IMPL(__imp__sub_8221A7D8);
PPC_FUNC(sub_8221A7D8)
{
    if (!Config::TailsGauge)
    {
        __imp__sub_8221A7D8(ctx, base);
        return;
    }

    const auto pTailsContext = reinterpret_cast<Sonicteam::Player::State::TailsContext*>(base + ctx.r3.u32);
    const auto pPlayer = pTailsContext->m_spScore->m_pPlayer;

    if (const auto pGauge = pPlayer->GetGauge<Sonicteam::Player::SonicGauge>())
    {
        pGauge->m_Max = 100.0f;
        pGauge->m_Value = (100.0f / pTailsContext->m_FlightDuration) * pTailsContext->m_FlightTime;
    }

    const auto pTailsFlight = pPlayer->GetStateMachine<Sonicteam::Player::State::Machine2>()->GetState<Sonicteam::Player::State::TailsFlight>();
    const auto pGame = pPlayer->m_pDoc->GetDocMode<Sonicteam::GameMode>("GameMode")->GetGame();

    auto maturityValue = 1.0f;

    // Set maturity value if the current state is Sonicteam::Player::State::TailsFlight.
    // TODO: use RTTI for type checking.
    if (pTailsFlight->m_pVftable.ptr == 0x82005404)
        maturityValue = (1.0f / pTailsContext->m_FlightLimit) * pTailsFlight->m_FlightTime;

    for (int i = 0; i < 4; i++)
    {
        if (pGame->m_PlayerData[i].ActorID == pPlayer->m_ActorID.get())
            pGame->m_PlayerData[i].MaturityValue = maturityValue;
    }

    __imp__sub_8221A7D8(ctx, base);
}

// Sonicteam::Player::Score::Score
PPC_FUNC_IMPL(__imp__sub_821E8C48);
PPC_FUNC(sub_821E8C48)
{
    if (!Config::TailsGauge)
    {
        __imp__sub_821E8C48(ctx, base);
        return;
    }

    const auto pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(base + ctx.r4.u32);

    if (pPlayer->m_LuaFile == "player/tails.lua")
    {
        auto pSonicGauge = GuestToHostFunction<Sonicteam::Player::SonicGauge*>(sub_8223F208, Guest_New(sizeof(Sonicteam::Player::SonicGauge)));

        guest_stack_var<boost::shared_ptr<Sonicteam::Player::IGauge>> spSonicGauge;

        // Make shared pointer.
        GuestToHostFunction<void>(sub_821BEAB0, spSonicGauge.get(), pSonicGauge);

        // Add gauge plugin to player.
        GuestToHostFunction<void>(sub_821BECE0, pPlayer, spSonicGauge.get(), 1);

        pPlayer->m_spGauge = *spSonicGauge.get();
    }

    __imp__sub_821E8C48(ctx, base);
}

// Sonicteam::Player::Object::ProcMsgAmigoChange
PPC_FUNC_IMPL(__imp__sub_8219A5B0);
PPC_FUNC(sub_8219A5B0)
{
    const auto pAmigo = reinterpret_cast<Sonicteam::Player::Object*>(base + ctx.r3.u32);
    const auto pMsgAmigoChange = static_cast<Sonicteam::Message::Player::MsgAmigoChange*>(reinterpret_cast<Sonicteam::SoX::IMessage*>(base + ctx.r4.u32));

    if (const auto pPlayer = static_cast<Sonicteam::Player::Object*>(pMsgAmigoChange->pPlayer.get()))
    {
        if (const auto pUser = HID::GetManager()->GetUser(pPlayer->GetPlayerIndex()))
            pUser->BroadcastMessage<HID::MsgSetCharacterLED>(pAmigo->m_Name.c_str());
    }

    __imp__sub_8219A5B0(ctx, base);
}

bool AlwaysExitVehicles()
{
    return Config::AlwaysExitVehicles;
}

bool AlwaysHaveHighSpeed()
{
    return Config::AlwaysHaveHighSpeed;
}

bool AlwaysHaveInvincibility()
{
    return Config::AlwaysHaveInvincibility;
}

bool ControllableBoundAttack()
{
    return Config::ControllableBoundAttack;
}

bool ControllableBoundAttack2(PPCCRRegister& cmp)
{
    if (Config::ControllableBoundAttack)
        return !cmp.eq;

    return cmp.eq;
}

bool ControllableHammerAttack()
{
    return Config::ControllableHammerAttack;
}

bool ControllableOmegaLauncher()
{
    return Config::ControllableOmegaLauncher;
}

bool ControllableOmegaLockOnShot()
{
    return Config::ControllableOmegaLockOnShot;
}

bool ControllablePsychoShock()
{
    return Config::ControllablePsychoShock;
}

bool ControllableSpinKick()
{
    return Config::ControllableSpinKick;
}

bool ControllableTeleportDash()
{
    return Config::ControllableTeleportDash;
}

// Sonicteam::Player::Sound::Sonic::Sonic
PPC_FUNC_IMPL(__imp__sub_8226A478);
PPC_FUNC(sub_8226A478)
{
    if (Config::ControllableTornadoAttack)
    {
        // Redirect unused air tornado sound to ground tornado sound.
        // No need to recover this, as the cue is mute.
        *reinterpret_cast<be<uint32_t>*>(base + 0x8200FCEC) = 0x8200E474; // "tornado_move" -> "tornado"
    }

    __imp__sub_8226A478(ctx, base);
}

PPC_FUNC_IMPL(__imp__sub_821A3118); // Sonicteam::Player::State::SonicTornadoAir::SonicTornadoAir
PPC_FUNC_IMPL(__imp__sub_821A2F98); // Sonicteam::Player::State::SonicTornadoGround::SonicTornadoGround
PPC_FUNC(sub_821A2F98)
{
    // Redirect ground state to air state.
    if (Config::ControllableTornadoAttack)
    {
        __imp__sub_821A3118(ctx, base);
        return;
    }

    __imp__sub_821A2F98(ctx, base);
}

bool ControllableTornadoAttack()
{
    return Config::ControllableTornadoAttack;
}

// Sonicteam::Player::State::CommonAmigo::Update
PPC_FUNC_IMPL(__imp__sub_821A1B20);
PPC_FUNC(sub_821A1B20)
{
    if (Config::DisableAmigoChangeCutscenes)
        reinterpret_cast<Sonicteam::Player::State::CommonAmigo*>(base + ctx.r3.u32)->m_Time = 0.0f;

    __imp__sub_821A1B20(ctx, base);
}

bool DisableAmigoChangeCutscenes()
{
    return Config::DisableAmigoChangeCutscenes;
}

PPC_FUNC_IMPL(__imp__sub_821B6B20); // Sonicteam::Player::State::ShadowHoming<1>::Update
PPC_FUNC_IMPL(__imp__sub_821B66E8); // Sonicteam::Player::State::ShadowHoming<0>::Update
PPC_FUNC(sub_821B66E8)
{
    // Redirect state update with attacks to one without.
    if (Config::DisableChaosAttack)
    {
        __imp__sub_821B6B20(ctx, base);
        return;
    }

    __imp__sub_821B66E8(ctx, base);
}

bool DisableClimbFromJump()
{
    return Config::DisableClimbFromJump;
}

bool DisableMidairSpinningClaw()
{
    return Config::DisableMidairSpinningClaw;
}

bool DisablePushState()
{
    return Config::DisablePushState;
}

bool DisableSandJump()
{
    return Config::DisableSandJump;
}

bool DisableSuperSwitchDelay()
{
    return Config::DisableSuperSwitchDelay;
}

void DisableSuperSwitchDelay2(PPCRegister& r11, PPCRegister& r4)
{
    if (!Config::DisableSuperSwitchDelay)
        return;

    r11.u64 = 0;
    r4.u64 = 0x69;
}

void E3ChainJumpSpeed_SetJumpSpeed(PPCRegister& f0)
{
    if (!Config::E3ChainJumpSpeed)
        return;

    f0.f64 = 8000.0;
}

void E3ChainJumpSpeed_SetWaitTime(PPCRegister& f12)
{
    if (!Config::E3ChainJumpSpeed)
        return;

    f12.f64 = 0.0;
}

void E3RespawnTime(PPCRegister& f0)
{
    if (!Config::E3RespawnTime)
        return;

    f0.f64 = 1.5;
}

void FixOmegaShotCollision(PPCRegister& r6)
{
    if (!Config::FixOmegaShotCollision)
        return;

    r6.u32 = 0x1C80;
}

void IncreasedChaosBlastRange(PPCRegister& f0)
{
    if (!Config::IncreasedChaosBlastRange)
        return;

    f0.f64 = 2500.0;
}

void IncreasedHeatKnuckleRange(PPCRegister& f0)
{
    if (!Config::IncreasedHeatKnuckleRange)
        return;

    f0.f64 = 800.0;
}

bool MidairControlForMachSpeed()
{
    return Config::MidairControlForMachSpeed;
}

bool MidairControlForSnowboards()
{
    return Config::MidairControlForSnowboards;
}

void RestoreChaosBoostJump(PPCRegister& r10, PPCRegister& r11)
{
    if (!Config::RestoreChaosBoostJump)
        return;

    r10.u32 = 1;
    r11.u32 = 2;
}

void RestoreChainJumpFlips(PPCRegister& r31, PPCRegister& r30, PPCRegister& r11, PPCRegister& f1, PPCRegister& f2, PPCRegister& f3)
{
    if (!Config::RestoreChainJumpFlips)
        return;

    struct Message
    {
        be<uint32_t> ID;
        Sonicteam::SoX::Math::Quaternion Rotation;
        Sonicteam::SoX::Math::Vector Position;
        be<uint32_t> ActorID;
    };

    const auto pPlayer = reinterpret_cast<Sonicteam::Player::Object*>(g_memory.Translate(r31.u32));
    const auto pMessage = reinterpret_cast<Message*>(g_memory.Translate(r30.u32));
    const auto pPlayerContext = reinterpret_cast<Sonicteam::Player::State::ICommonContext*>(g_memory.Translate(r11.u32));
    const auto pActorManager = pPlayer->m_pDoc->GetDocMode<Sonicteam::GameMode>()->GetGame()->m_spActorManager.get();

    auto target = pMessage->Position;

    if (pMessage->ActorID != -1)
    {
        const auto pFixture = GuestToHostFunction<Sonicteam::Fixture*>(sub_821609D0, pActorManager, &pMessage->ActorID);

        auto msgGetNextPoint = guest_stack_var<Sonicteam::Message::ObjJump123::MsgGetNextPoint>();
        msgGetNextPoint->Rotation = { 0, 0, 0, 1 };
        msgGetNextPoint->Position = { 0, 0, 0, 1 };

        if (pFixture->ProcessMessage(msgGetNextPoint.get()))
            target = msgGetNextPoint->Position;
    }

    const auto magnitudeHorz = f1.f64;
    const auto magnitudeForward = f2.f64;
    const auto distance = pPlayer->m_spRootFrame->m_Position.Distance(target);
    const auto magnitude = std::sqrt(magnitudeHorz * magnitudeHorz + magnitudeForward * magnitudeForward);

    auto time = 1.0;

    if (distance > 0.0 && magnitude > 0.0)
        time = distance / magnitude;

    // CommonContext has a slightly different algorithm to process chain flips.
    if (static_cast<Sonicteam::Player::IPlugIn*>(pPlayerContext)->m_pVftable.ptr != 0x8200A728)
        time *= 0.35;

    f3.f64 = time;
}

bool RestoreChaosSpearFlips()
{
    return Config::RestoreChaosSpearFlips;
}

bool RestoreHomingFlips(PPCCRRegister& cr6)
{
    return Config::RestoreHomingFlips
        ? !cr6.gt
        : !cr6.eq;
}

bool RestoreHomingGravity(PPCRegister& r1, PPCRegister& r4, PPCRegister& r5)
{
    if (!Config::RestoreHomingGravity)
        return false;

    const auto pResult = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r1.u32 + 0x80));
    const auto pVectorA = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r4.u32));
    const auto pVectorB = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r5.u32));

    *pResult = *pVectorA + *pVectorB;

    return true;
}

void RestoreRingExplosionPhysics(PPCRegister& vec)
{
    if (!Config::RestoreRingExplosionPhysics)
        return;

    const auto pRingSpreadVector = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(vec.u32));

    pRingSpreadVector->Y = 50.0f;
    pRingSpreadVector->Z = 100.0f;
}

bool RestoreRotationInterpolation(PPCRegister& r31, PPCRegister& r1, PPCRegister& r26)
{
    if (!Config::RestoreRotationInterpolation)
        return false;

    const auto pPostureControl = reinterpret_cast<Sonicteam::Player::PostureControl*>(g_memory.Translate(r31.u32));

    // Allow rotation interpolation for chain jumps as fast Sonic.
    if ((pPostureControl->m_CommonContextIFFlags.get() & Sonicteam::Player::CommonContextIFFlags_ChainJump) == 0)
    {
        // We're very lucky they create a homing plugin for fast Sonic,
        // otherwise this would've been a lot more expensive to do...
        if (const auto pHoming = pPostureControl->GetHoming())
        {
            // Ensure we're looking at Sonicteam::Player::Homing.
            // TODO: use RTTI for type checking.
            if (pHoming->Sonicteam::Player::IPlugIn::m_pVftable.ptr == 0x82008C18)
            {
                // Don't apply rotation interpolation for super speed sections, as moving too fast
                // often causes the interpolation to stick the player to the ground when jumping.
                if (pHoming->GetPlayer()->GetPlayerType() == Sonicteam::Player::Object::PlayerType_Fast)
                    return false;
            }
        }
    }

    const auto isPathGuideActive = pPostureControl->m_spPathGuidePlugIn->IsActive();
    const auto isImpulseManagerActive = pPostureControl->m_spImpulseManager->IsActive();
    const auto isOutOfControl = (pPostureControl->m_CommonContextIFFlags.get() & Sonicteam::Player::CommonContextIFFlags_OutOfControl) != 0;

    if (isPathGuideActive || isImpulseManagerActive || isOutOfControl)
    {
        // Prevent the player's rotation from interpolating when interacting with gimmicks
        // whilst grounded, as this can result in automated sections breaking in some scenarios.
        if ((pPostureControl->m_PostureFlags.get() & Sonicteam::Player::PostureControlFlags_Grounded) != 0)
        {
            const auto pSurfaceNormal = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r1.u32 + 0xB0));
            const auto pSurfaceNormalInterp = reinterpret_cast<Sonicteam::SoX::Math::Vector*>(g_memory.Translate(r26.u32));

            // Skip surface normal interpolation.
            *pSurfaceNormal = *pSurfaceNormalInterp;

            return false;
        }
    }

    return true;
}

void RestoreSilverBossThrow(PPCRegister& r12)
{
    if (!Config::RestoreSilverBossThrow)
        return;

    r12.u64 = 0;
}

bool SlidingAttackRetainsSpeed()
{
    return Config::SlidingAttackRetainsSpeed;
}

bool UnlimitedSlidingAttack()
{
    return Config::UnlimitedSlidingAttack;
}

bool UnlimitedSpinningClaw()
{
    return Config::UnlimitedSpinningClaw;
}

bool UnlockSnowboardControl(PPCRegister& r3)
{
    if (!Config::UnlockSnowboardControl)
        return false;

    r3.u32 = 1;

    return true;
}

PPC_FUNC_IMPL(__imp__sub_82217FC0);
PPC_FUNC(sub_82217FC0)
{
    if (!Config::RestoreSonicActionGauge)
    {
        __imp__sub_82217FC0(ctx, base);
        return;
    }

    const auto pSonicContext = reinterpret_cast<Sonicteam::Player::State::SonicContext*>(base + ctx.r3.u32);
    const auto pSonicGauge = pSonicContext->m_spGauge.get();

    using enum Sonicteam::Player::State::SonicContext::Gem;
    const auto gemIndex = static_cast<Sonicteam::Player::State::SonicContext::Gem>(ctx.r4.u32);

    switch (gemIndex)
    {
        case Gem_Yellow:
        {
            // Prevent Yellow Gem spam.
            if (pSonicContext->m_IsThunderGuard)
                break;
        }

        case Gem_Blue:
        case Gem_Green:
        case Gem_Sky:
        case Gem_White:
        case Gem_Super:
        {
            const auto spriteIndex = Sonicteam::Player::State::SonicContext::ms_GemSpriteConversionTable[gemIndex - 1] - 1;

            if (pSonicGauge->m_Value >= (&pSonicGauge->m_Green)[spriteIndex].get())
            {
                ctx.r3.u64 = 1;
                return;
            }

            break;
        }

        case Gem_Red:
        case Gem_Purple:
        {
            if (pSonicContext->m_Field24A == 0)
            {
                ctx.r3.u64 = 1;
                return;
            }

            break;
        }
    }

    ctx.r3.u64 = 0;
}

PPC_FUNC_IMPL(__imp__sub_82218068);
PPC_FUNC(sub_82218068)
{
    if (!Config::RestoreSonicActionGauge)
    {
        __imp__sub_82218068(ctx, base);
        return;
    }

    const auto pSonicContext = reinterpret_cast<Sonicteam::Player::State::SonicContext*>(base + ctx.r3.u32);
    const auto pSonicGauge = pSonicContext->m_spGauge.get();
    const auto deltaTime = ctx.f1.f64;

    using enum Sonicteam::Player::State::SonicContext::Gem;
    const auto gemIndex = static_cast<Sonicteam::Player::State::SonicContext::Gem>(ctx.r4.u32);
    const auto spriteIndex = Sonicteam::Player::State::SonicContext::ms_GemSpriteConversionTable[gemIndex - 1] - 1;

    switch (gemIndex)
    {
        case Gem_Blue:
        case Gem_Green:
        case Gem_Yellow:
        case Gem_Sky:
        case Gem_White:
        case Gem_Super:
        {
            pSonicGauge->m_Value = pSonicGauge->m_Value.get() - (&pSonicGauge->m_Green)[spriteIndex].get();
            pSonicGauge->m_GroundedTime = 0.0;
            break;
        }

        case Gem_Red:
        case Gem_Purple:
        {
            pSonicGauge->m_Value = pSonicGauge->m_Value.get() - (&pSonicGauge->m_Green)[spriteIndex].get() * deltaTime;
            pSonicGauge->m_GroundedTime = 0.0;

            if (pSonicGauge->m_Value <= 0)
            {
                pSonicGauge->m_Value = 0.0;
                pSonicContext->m_IsPurpleGem = 0;
                pSonicContext->m_IsRedGem = 0;
                pSonicContext->m_Field24A = 1;
            }

            break;
        }
    }
}

// Sonicteam::Player::SonicGauge::IVariable::Init
// This hook redirects the incorrectly named Lua variables to the ones actually used in the scripts.
PPC_FUNC_IMPL(__imp__sub_8223F360);
PPC_FUNC(sub_8223F360)
{
    const auto pSonicGauge = static_cast<Sonicteam::Player::SonicGauge*>(reinterpret_cast<Sonicteam::Player::IVariable*>(base + ctx.r3.u32));
    const auto pLuaSystem = *reinterpret_cast<xpointer<Sonicteam::LuaSystem>*>(base + ctx.r4.u32);

    __imp__sub_8223F360(ctx, base);

    if (!Config::RestoreSonicActionGauge)
        return;

    if (pSonicGauge->m_Green == 0.0f)
        pSonicGauge->m_Green = pLuaSystem->GetReal("c_gauge_green");

    if (pSonicGauge->m_Red == 0.0f)
        pSonicGauge->m_Red = pLuaSystem->GetReal("c_gauge_red");

    if (pSonicGauge->m_Blue == 0.0f)
        pSonicGauge->m_Blue = pLuaSystem->GetReal("c_gauge_blue");

    if (pSonicGauge->m_White == 0.0f)
        pSonicGauge->m_White = pLuaSystem->GetReal("c_gauge_white");

    if (pSonicGauge->m_Sky == 0.0f)
        pSonicGauge->m_Sky = pLuaSystem->GetReal("c_gauge_sky");

    if (pSonicGauge->m_Yellow == 0.0f)
        pSonicGauge->m_Yellow = pLuaSystem->GetReal("c_gauge_yellow");

    if (pSonicGauge->m_Purple == 0.0f)
        pSonicGauge->m_Purple = pLuaSystem->GetReal("c_gauge_purple");
    
    if (pSonicGauge->m_Super == 0.0f)
        pSonicGauge->m_Super = pLuaSystem->GetReal("c_gauge_super");
}
 
void SonicGauge_FixGemSprite(PPCRegister& r)
{
    const auto pGame = reinterpret_cast<Sonicteam::GameImp*>(g_memory.Translate(r.u32));

    for (auto& rPlayer : pGame->m_PlayerData)
        rPlayer.GemIndex = 0;
}

void SonicGauge_FixFlags(PPCRegister& r3, PPCRegister& r31)
{
    if (!Config::RestoreSonicActionGauge || !r3.u32)
        return;

    const auto pSonicGauge = reinterpret_cast<Sonicteam::Player::SonicGauge*>(g_memory.Translate(r3.u32));

    // Ensure this is SonicGauge.
    // TODO: use RTTI for type checking.
    if (pSonicGauge->Sonicteam::Player::IPlugIn::m_pVftable.ptr != 0x8200D4D8)
        return;

    const auto pSonicContext = reinterpret_cast<Sonicteam::Player::State::SonicContext*>(g_memory.Translate(r31.u32));
    const auto pSonicWeapons = pSonicContext->m_spScore->m_pPlayer->FindPlugIn<Sonicteam::Player::Weapon::SonicWeapons>("sonic_weapons");

    static constexpr uint8_t groundedAnims[4] = { 0xCB, 0xCC, 0x46, 0xCE };

    for (auto i = 0; i < 4; i++)
    {
        if (pSonicContext->m_AnimationID == groundedAnims[i])
            pSonicGauge->m_GroundedFlags = 1;
    }

    if (pSonicContext->m_IsTornado != 0 || pSonicWeapons->m_rGunDrive.m_pOwner)
    {
        pSonicGauge->m_GroundedFlags = 1;
    }
    else
    {
        using enum Sonicteam::Player::State::SonicContext::Gem;

        if ((pSonicContext->m_Buttons.get() & 0x10000) != 0)
            pSonicContext->m_Field24A = 0;

        if ((pSonicContext->m_Buttons.get() & 0x20000) != 0 && (pSonicContext->m_CurrentGem == Gem_Red || pSonicContext->m_CurrentGem == Gem_Purple))
        {
            pSonicGauge->m_GroundedFlags = 1;

            if (pSonicContext->m_Field24A)
            {
                pSonicGauge->m_GroundedFlags = 0;
                pSonicContext->m_IsPurpleGem = 0;
                pSonicContext->m_IsRedGem = 0;
            }
        }
        else if ((pSonicContext->m_PostureFlags.get() & Sonicteam::Player::PostureControlFlags_Grounded) != 0 || pSonicContext->m_Field24A)
        {
            pSonicGauge->m_GroundedFlags = 0;
        }
    }
}

bool DisableLives()
{
    return Config::DisableLives;
}

bool AlwaysHoldPhysicsObjects()
{
    return Config::AlwaysHoldPhysicsObjects;
}

bool ControllableHomingRecovery()
{
    return Config::ControllableHomingRecovery;
}

bool RestoreHomingSpam()
{
    return Config::RestoreHomingSpam;
}
