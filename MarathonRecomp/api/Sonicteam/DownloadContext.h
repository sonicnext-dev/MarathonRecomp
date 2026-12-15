#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector.h>
#include <Sonicteam/SoX/ArcHandle.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/TextBook.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class DocMarathonState;

    class DownloadContext
    {
    public:
        enum EpisodeType : uint32_t
        {
            EpisodeType_Sonic,
            EpisodeType_Shadow,
            EpisodeType_Silver
        };

        enum MissionType : uint32_t
        {
            MissionType_Normal,
            MissionType_Hard,
            MissionType_VeryHard,
            MissionType_SuperHard,
            MissionType_Extra
        };

        struct Episode
        {
            char DownloadPath[512];
            char SelectCharacter[128];
            char MissionFile[128];
            char Name[32];
            SoX::Math::Vector Translation;
            SoX::Math::Vector Translation2;
            SoX::Math::Vector Rotation;
            SoX::Math::Vector Rotation2;
            SoX::RefSharedPointer<TextBook> spTextBook;
            be<uint32_t> Field364;
            be<uint32_t> Field368;
            be<uint32_t> SaveCategory;
        };

        struct ActTrial
        {
            char DownloadPath[512];
            char MissionFile[128];
            be<uint32_t> Field280;
            be<EpisodeType> Episode;
            be<uint32_t> Field288;
            be<uint32_t> ActType;
            be<uint32_t> StageType;
            be<MissionType> MissionType;
            be<uint32_t> ActID;
        };

        struct TownTrial
        {
            char DownloadPath[512];
            char MissionFile[128];
            char Name[48];
            be<uint32_t> ActID;
        };

        xpointer<void> m_pVftable;
        xpointer<DocMarathonState> m_pDoc;
        stdx::vector<SoX::RefSharedPointer<SoX::ArcHandle>> m_ArcHandles;
        stdx::vector<Episode> m_Episodes;
        stdx::vector<ActTrial> m_ActTrials;
        stdx::vector<TownTrial> m_TownTrials;
    };

    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, DownloadPath, 0x000);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, SelectCharacter, 0x200);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, MissionFile, 0x280);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Name, 0x300);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Translation, 0x320);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Translation2, 0x330);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Rotation, 0x340);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Rotation2, 0x350);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, spTextBook, 0x360);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Field364, 0x364);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, Field368, 0x368);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::Episode, SaveCategory, 0x36C);
    MARATHON_ASSERT_SIZEOF(DownloadContext::Episode, 0x370);

    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, DownloadPath, 0x000);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, MissionFile, 0x200);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, Field280, 0x280);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, Episode, 0x284);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, Field288, 0x288);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, ActType, 0x28C);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, StageType, 0x290);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, MissionType, 0x294);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::ActTrial, ActID, 0x298);
    MARATHON_ASSERT_SIZEOF(DownloadContext::ActTrial, 0x29C);

    MARATHON_ASSERT_OFFSETOF(DownloadContext::TownTrial, DownloadPath, 0x000);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::TownTrial, MissionFile, 0x200);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::TownTrial, Name, 0x280);
    MARATHON_ASSERT_OFFSETOF(DownloadContext::TownTrial, ActID, 0x2B0);
    MARATHON_ASSERT_SIZEOF(DownloadContext::TownTrial, 0x2B4);

    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_ArcHandles, 0x08);
    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_Episodes, 0x18);
    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_ActTrials, 0x28);
    MARATHON_ASSERT_OFFSETOF(DownloadContext, m_TownTrials, 0x38);
    MARATHON_ASSERT_SIZEOF(DownloadContext, 0x48);
}
