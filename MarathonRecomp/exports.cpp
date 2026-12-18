#include "exports.h"
#include <apu/embedded_player.h>
#include <kernel/function.h>
#include <app.h>

void Game_PlaySound(const char* in_pName)
{
     if (EmbeddedPlayer::s_isActive)
     {
         EmbeddedPlayer::Play(in_pName);
     }
     else
     {
         Game_PlaySound("system", in_pName);
     }
}

void Game_PlaySound(const char* in_pSoundBankName, const char* in_pSoundName)
{
    const auto pApp = AppMarathonRecomp::GetInstance();

    if (!pApp || !pApp->m_pDoc)
        return;

    const auto pAudioPlayer = pApp->m_pDoc->m_spAudioPlayer.get();

    if (!pAudioPlayer)
        return;

    const auto soundBankId = pAudioPlayer->FindSoundBank(in_pSoundBankName);

    if (soundBankId == -1)
        return;

    const auto sound = pAudioPlayer->FindSound(soundBankId, in_pSoundName);

    if (sound.ID == -1)
        return;

    pAudioPlayer->CreateCue(sound);
}
