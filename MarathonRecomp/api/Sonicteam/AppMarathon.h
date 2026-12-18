#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/ApplicationXenon.h>
#include <Sonicteam/DocMarathonState.h>
#include <Sonicteam/GameImp.h>
#include <Sonicteam/GameMode.h>

namespace Sonicteam
{
    class AppMarathon : public SoX::ApplicationXenon
    {
    public:
        xpointer<DocMarathonState> m_pDoc;

        static inline AppMarathon* GetInstance()
        {
            return *reinterpret_cast<xpointer<AppMarathon>*>(MmGetHostAddress(0x82D3B348));
        }

        GameImp* GetGame() const
        {
            if (const auto pGameMode = m_pDoc->GetDocMode<GameMode>("GameMode"))
                return pGameMode->GetGame();

            return nullptr;
        }
    };

    MARATHON_ASSERT_OFFSETOF(AppMarathon, m_pDoc, 0x180);
    MARATHON_ASSERT_SIZEOF(AppMarathon, 0x188);
}
