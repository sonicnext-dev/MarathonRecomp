#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/ArcHandle.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/Package.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class PackageBinary : public Package
    {
    public:
        be<uint32_t> m_Field64;
        xpointer<uint8_t> m_pResource;
        stdx::vector<SoX::RefSharedPointer<SoX::ArcHandle>> m_ArcHandles;
    };

    MARATHON_ASSERT_OFFSETOF(PackageBinary, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(PackageBinary, m_pResource, 0x68);
    MARATHON_ASSERT_OFFSETOF(PackageBinary, m_ArcHandles, 0x6C);
    MARATHON_ASSERT_SIZEOF(PackageBinary, 0x7C);
}
