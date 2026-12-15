#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/ArcFile.h>
#include <Sonicteam/SoX/ArcHandleMgr.h>
#include <Sonicteam/SoX/IResource2.h>
#include <Sonicteam/SoX/LinkNode.h>
#include <stdx/string.h>

namespace Sonicteam::SoX
{
    class ArcHandle : public IResource2<ArcHandle, ArcHandleMgr>
    {
    public:
        LinkNode<ArcHandle> m_Siblings;
        ArcFile m_ArcFile;
        xpointer<uint8_t> m_pBuffer;
        be<uint32_t> m_Field8C;
        uint8_t m_Field90;
        uint8_t m_Field91;
        stdx::string m_Name;
        be<uint32_t> m_hFile;
    };

    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_Siblings, 0x64);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_ArcFile, 0x70);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_pBuffer, 0x88);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_Field8C, 0x8C);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_Field90, 0x90);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_Field91, 0x91);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_Name, 0x94);
    MARATHON_ASSERT_OFFSETOF(ArcHandle, m_hFile, 0xB0);
    MARATHON_ASSERT_SIZEOF(ArcHandle, 0xB4);
}
