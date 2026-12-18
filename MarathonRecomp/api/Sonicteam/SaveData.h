#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Array.h>

namespace Sonicteam
{
    struct SaveData
    {
        struct Episode
        {
            char MissionFile[256];
            SoX::Array<be<uint32_t>, 32> TemporaryFlags;
            char MissionString[256];
            char MissionArea[256];
            char MissionTerrain[256];
            char MissionSetDefault[256];
            char MissionPathDefault[256];
            MARATHON_INSERT_PADDING(0x500);
            char MissionText[256];
            MARATHON_INSERT_PADDING(0x24C);
            be<int32_t> Progress;
            be<int16_t> Year;
            int8_t Month;
            int8_t Day;
            int8_t Hour;
            int8_t Minute;
            char MissionAreaText[64];
        };

        struct Trial
        {
            be<int> ID;
            be<int> Rank;
            be<int> Time;
            be<int> Score;
            be<int> Rings;
        };

        enum OptionsFlags : uint32_t
        {
            OptionsFlags_None = (0 << 0),
            OptionsFlags_Subtitles = (1 << 0)
        };

        be<uint32_t> Signature;
        SoX::Array<be<uint32_t>, 32> Lives;
        SoX::Array<be<uint32_t>, 32> Rings;
        SoX::Array<be<uint32_t>, 0x2800> GlobalFlags;
        SoX::Array<Episode, 32> Episodes;
        SoX::Array<Trial, 512> Trials;
        be<OptionsFlags> OptionsFlags;
        be<float> MusicVolume;
        be<float> EffectsVolume;
    };

    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionFile, 0x00);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, TemporaryFlags, 0x100);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionString, 0x180);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionArea, 0x280);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionTerrain, 0x380);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionSetDefault, 0x480);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionPathDefault, 0x580);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionText, 0xB80);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Progress, 0xECC);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Year, 0xED0);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Month, 0xED2);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Day, 0xED3);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Hour, 0xED4);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, Minute, 0xED5);
    MARATHON_ASSERT_OFFSETOF(SaveData::Episode, MissionAreaText, 0xED6);
    MARATHON_ASSERT_SIZEOF(SaveData::Episode, 0xF18);

    MARATHON_ASSERT_OFFSETOF(SaveData::Trial, ID, 0x00);
    MARATHON_ASSERT_OFFSETOF(SaveData::Trial, Rank, 0x04);
    MARATHON_ASSERT_OFFSETOF(SaveData::Trial, Time, 0x08);
    MARATHON_ASSERT_OFFSETOF(SaveData::Trial, Score, 0x0C);
    MARATHON_ASSERT_OFFSETOF(SaveData::Trial, Rings, 0x10);
    MARATHON_ASSERT_SIZEOF(SaveData::Trial, 0x14);

    MARATHON_ASSERT_OFFSETOF(SaveData, Signature, 0x00);
    MARATHON_ASSERT_OFFSETOF(SaveData, Lives, 0x04);
    MARATHON_ASSERT_OFFSETOF(SaveData, Rings, 0x84);
    MARATHON_ASSERT_OFFSETOF(SaveData, GlobalFlags, 0x104);
    MARATHON_ASSERT_OFFSETOF(SaveData, Episodes, 0xA104);
    MARATHON_ASSERT_OFFSETOF(SaveData, Trials, 0x28404);
    MARATHON_ASSERT_OFFSETOF(SaveData, OptionsFlags, 0x2AC04);
    MARATHON_ASSERT_OFFSETOF(SaveData, MusicVolume, 0x2AC08);
    MARATHON_ASSERT_OFFSETOF(SaveData, EffectsVolume, 0x2AC0C);
    MARATHON_ASSERT_SIZEOF(SaveData, 0x2AC10);
}
