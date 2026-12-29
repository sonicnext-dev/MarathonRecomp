#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/AnimationStateInfo.h>
#include <Sonicteam/SoX/Audio/SoundBankInfo.h>
#include <Sonicteam/SoX/Audio/SoundInfo.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/ShadowMapConfig.h>
#include <stdx/list.h>
#include <stdx/string.h>

namespace Sonicteam
{
    enum Character : uint32_t
    {
        Character_Sonic,
        Character_Shadow,
        Character_Silver,
        Character_Tails,
        Character_Amy,
        Character_Knuckles,
        Character_Omega,
        Character_Rouge,
        Character_Blaze
    };

    struct Globals
    {
        static inline stdx::string* ms_pCurrentRenderScript{};

        static inline SoX::Array<SoX::Audio::SoundBankInfo, 84>* ms_pSoundBankIDs{};
        static inline SoX::Array<SoX::Audio::SoundInfo, 53>* ms_pCommonSounds{};

        static inline SoX::Array<be<float>, 9>* ms_pMainDisplayColors{};

        static inline SoX::Array<Player::AnimationStateInfo, 4>* ms_pAnimationStateInfos{};

        static inline SoX::Array<be<float>, 4>* ms_pShadowCascadePlaneDistances{};
        static inline ShadowMapConfig* ms_pShadowMapConfigDefault{};
        static inline ShadowMapConfig* ms_pShadowMapConfig{};
        static inline ShadowMapConfig* ms_pShadowMapConfigAlt{};
        static inline bool* ms_pIsShadowMapConfigAlt{};

        static inline uint32_t* ms_pDeviceID{};
        static inline int8_t* ms_pUserID{};

        static void Init()
        {
            ms_pCurrentRenderScript = reinterpret_cast<stdx::string*>(MmGetHostAddress(0x82B814F8));
            ms_pSoundBankIDs = reinterpret_cast<SoX::Array<SoX::Audio::SoundBankInfo, 84>*>(MmGetHostAddress(0x8204A738));
            ms_pCommonSounds = reinterpret_cast<SoX::Array<SoX::Audio::SoundInfo, 53>*>(MmGetHostAddress(0x8200EB78));
            ms_pMainDisplayColors = reinterpret_cast<SoX::Array<be<float>, 9>*>(MmGetHostAddress(0x82036BE4));
            ms_pAnimationStateInfos = reinterpret_cast<SoX::Array<Player::AnimationStateInfo, 4>*>(MmGetHostAddress(0x820032C0));
            ms_pShadowCascadePlaneDistances = reinterpret_cast<SoX::Array<be<float>, 4>*>(MmGetHostAddress(0x8204D228));
            ms_pShadowMapConfigDefault = reinterpret_cast<ShadowMapConfig*>(MmGetHostAddress(0x82B84B20));
            ms_pShadowMapConfig = reinterpret_cast<ShadowMapConfig*>(MmGetHostAddress(0x82B84B30));
            ms_pShadowMapConfigAlt = reinterpret_cast<ShadowMapConfig*>(MmGetHostAddress(0x82B84B50));
            ms_pIsShadowMapConfigAlt = reinterpret_cast<bool*>(MmGetHostAddress(0x82D3C070));
            ms_pDeviceID = reinterpret_cast<uint32_t*>(MmGetHostAddress(0x82D3B344));
            ms_pUserID = reinterpret_cast<int8_t*>(MmGetHostAddress(0x82B7D6C8));
        }
    };
}
