#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResource2.h>
#include <Sonicteam/PackageMgr.h>

namespace Sonicteam
{
    class Package : public SoX::IResource2<Package, PackageMgr>
    {
    public:
        struct Vftable : SoX::IResource2<Package, PackageMgr>::Vftable
        {
            be<uint32_t> fpFunc14;
            be<uint32_t> fpFunc18;
            be<uint32_t> fpFunc1C;
            be<uint32_t> fpFunc20;
            be<uint32_t> fpFunc24;
            be<uint32_t> fpFunc28;
            be<uint32_t> fpFunc2C;
            be<uint32_t> fpFunc30;
        };
    };

    MARATHON_ASSERT_SIZEOF(Package, 0x64);
}
