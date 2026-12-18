#pragma once

#include <Marathon.inl>

namespace Sonicteam::SoX
{
    class ArcFile
    {
    public:
        xpointer<void> m_pVftable;
        xpointer<void> m_pArchiveStart;
        xpointer<void> m_pFileSystemStart;

        union
        {
            be<uint32_t> m_NextEntryOffset;
            be<uint32_t> m_CompressedSize;
        };

        xpointer<void> m_pStringTableStart;
        be<uint32_t> m_CurrentDirectory;
    };

    MARATHON_ASSERT_OFFSETOF(ArcFile, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_pArchiveStart, 0x04);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_pFileSystemStart, 0x08);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_NextEntryOffset, 0x0C);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_CompressedSize, 0x0C);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_pStringTableStart, 0x10);
    MARATHON_ASSERT_OFFSETOF(ArcFile, m_CurrentDirectory, 0x14);
    MARATHON_ASSERT_SIZEOF(ArcFile, 0x18);
}
