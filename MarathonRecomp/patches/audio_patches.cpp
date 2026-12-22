#include <api/Marathon.h>
#include <kernel/function.h>
#include <os/media.h>
#include <os/version.h>
#include <patches/audio_patches.h>
#include <user/config.h>
#include <app.h>

static int g_IsAttenuationSupported = -1;

bool AudioPatches::CanAttenuate()
{
#if _WIN32
    if (g_IsAttenuationSupported >= 0)
        return g_IsAttenuationSupported;

    auto version = os::version::GetOSVersion();

    g_IsAttenuationSupported = version.Major >= 10 && version.Build >= 17763;

    return g_IsAttenuationSupported;
#elif __linux__
    return true;
#else
    return false;
#endif
}

void AudioPatches::Update(float deltaTime)
{
    const auto pAudioEngine = Sonicteam::AudioEngineXenon::GetInstance();

    if (!pAudioEngine)
        return;

    const float musicVolume = Config::MusicVolume;

    if (Config::MusicAttenuation && CanAttenuate())
    {
        auto time = 1.0f - expf(2.5f * -deltaTime);

        if (os::media::GetExternalMediaPlaybackStatus() == os::media::MediaPlaybackStatus::Playing)
        {
            pAudioEngine->m_MusicVolume = std::lerp(pAudioEngine->m_MusicVolume, 0.0f, time);
        }
        else
        {
            pAudioEngine->m_MusicVolume = std::lerp(pAudioEngine->m_MusicVolume, musicVolume, time);
        }
    }
    else
    {
        pAudioEngine->m_MusicVolume = musicVolume;
    }

    pAudioEngine->m_EffectsVolume = Config::EffectsVolume;
}

static os::media::MediaPlaybackStatus g_LastExternalMediaPlaybackStatus{};

// Sonicteam::SoX::ApplicationXenon::ProcMsgOverrideBGM
// This is used by the game on real hardware to pause the Xbox media player
// upon starting pre-rendered cutscenes specifically, as the BGM in them is
// part of the main audio track and cannot be changed.
PPC_FUNC(sub_82827610)
{
    if (!Config::MusicAttenuation)
        return;

    g_LastExternalMediaPlaybackStatus = os::media::GetExternalMediaPlaybackStatus();

    os::media::SetExternalMediaPlaybackStatus(os::media::MediaPlaybackStatus::Paused);
}

// Sonicteam::SoX::ApplicationXenon::ProcMsgRestoreBGM
PPC_FUNC(sub_828276E8)
{
    if (!Config::MusicAttenuation)
        return;

    // Don't attempt to restore the last playback status if it has since changed.
    if (os::media::GetExternalMediaPlaybackStatus() != os::media::MediaPlaybackStatus::Paused)
        return;

    os::media::SetExternalMediaPlaybackStatus(g_LastExternalMediaPlaybackStatus);
}

void PowerUpJingleDurationFix(PPCRegister& duration)
{
    if (!Config::FixPowerUpJingleDuration)
        return;

    duration.f64 = 20.0;
}

void XmvPlayerLang(PPCRegister& r11)
{
    r11.u32 = 1;

    if (Config::VoiceLanguage == EVoiceLanguage::Japanese)
        r11.u32++;
}

void CsbSbkLang(PPCRegister& r8)
{
    r8.u32 = Config::VoiceLanguage == EVoiceLanguage::Japanese ? 0 : 1;
}

void MovieVoiceLang(PPCRegister& r19)
{
    r19.u32 = Config::VoiceLanguage == EVoiceLanguage::Japanese ? 0x80000000 : 0x40000000;
}

// OpenSound callback
PPC_FUNC_IMPL(__imp__sub_8219DD88);
PPC_FUNC(sub_8219DD88)
{
    if (!Config::FixWaterSliderSound && Config::GetPreferredControllerIcons() != EControllerIcons::PlayStation)
    {
        __imp__sub_8219DD88(ctx, base);
        return;
    }

    const auto L = reinterpret_cast<lua50::lua_State*>(base + ctx.r3.u32);
    const auto pPlayer = reinterpret_cast<xpointer<Sonicteam::Player::Object>*>(lua50::lua_topointer(L, 1))->get();
    const auto moduleType = static_cast<Sonicteam::Player::Sound::Module>(lua50::lua_tonumber(L, 2));
    const auto pSoundBankName = lua50::lua_tostring(L, 3);

    __imp__sub_8219DD88(ctx, base);

    const auto pSound = pPlayer->FindPlugIn<Sonicteam::Player::Sound::Standard>("sound");

    if (!pSound)
        return;

    if (Config::FixWaterSliderSound)
    {
        // Skip modules that don't inherit Sonicteam::Player::Sound::Standard.
        if (moduleType != Sonicteam::Player::Sound::Module_SnowBoard &&
            moduleType != Sonicteam::Player::Sound::Module_Fast)
        {
            const auto soundBankId = pSound->m_spAudioPlayer->FindSoundBank("player_common");

            if (soundBankId != -1)
            {
                const auto seaspray = pSound->m_spAudioPlayer->FindSound(soundBankId, "seaspray");

                if (seaspray.ID != -1)
                {
                    const auto& rCommonSounds = *Sonicteam::Globals::ms_pCommonSounds;

                    int i{};
                    bool found{};

                    // Find "seaspray " index.
                    // We cant search for it in the class array, as it's -1.
                    // The index *should* be a fixed position, but just being safe.
                    for (; i < rCommonSounds.Capacity(); i++)
                    {
                        if (strcmp(rCommonSounds[i].pSoundName.get(), "seaspray ") == 0)
                        {
                            found = true;
                            break;
                        }
                    }

                    if (found && i < pSound->m_CommonSounds.Capacity())
                        pSound->m_CommonSounds[i].ID = seaspray.ID;
                }
            }
        }
    }

    if (strcmp(pSoundBankName, "player_super3") == 0)
    {
        const auto redirectSound = [&](Sonicteam::Player::Sound::Base* in_pBase, auto& in_rSounds, const char* in_src, const char* in_dst)
        {
            const auto soundBankId = in_pBase->m_spAudioPlayer->FindSoundBank(pSoundBankName);

            if (soundBankId == -1)
                return;

            const auto srcSound = in_pBase->m_spAudioPlayer->FindSound(soundBankId, in_src);
            const auto dstSound = in_pBase->m_spAudioPlayer->FindSound(soundBankId, in_dst);

            if (srcSound.ID == -1 || dstSound.ID == -1)
                return;

            for (auto& rSound : in_rSounds)
            {
                if (rSound.SoundID == srcSound.SoundID)
                    rSound.SoundID = dstSound.SoundID;
            }
        };

        switch (moduleType)
        {
            case Sonicteam::Player::Sound::Module_SuperSonic:
            {
                const auto pSuperSonicSound = static_cast<Sonicteam::Player::Sound::SuperSonic*>(pSound);
                redirectSound(pSuperSonicSound, pSuperSonicSound->m_PlayerSounds, "change_request_shadow_360", "change_request_shadow_ps3");
                break;
            }

            case Sonicteam::Player::Sound::Module_SuperShadow:
            {
                const auto pSuperShadowSound = static_cast<Sonicteam::Player::Sound::SuperShadow*>(pSound);
                redirectSound(pSuperShadowSound, pSuperShadowSound->m_PlayerSounds, "change_request_silver_360", "change_request_silver_ps3");
                break;
            }

            case Sonicteam::Player::Sound::Module_SuperSilver:
            {
                const auto pSuperSilverSound = static_cast<Sonicteam::Player::Sound::SuperSilver*>(pSound);
                redirectSound(pSuperSilverSound, pSuperSilverSound->m_PlayerSounds, "change_request_sonic_360", "change_request_sonic_ps3");
                break;
            }

            default:
                break;
        }
    }
}
