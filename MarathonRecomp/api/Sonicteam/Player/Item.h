#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/EquipFlags.h>
#include <Sonicteam/Player/IDynamicLink.h>
#include <Sonicteam/Player/IFlagCommunicator.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/Player/IStepable.h>
#include <Sonicteam/Player/IVariable.h>
#include <Sonicteam/Player/Load.h>
#include <Sonicteam/Player/RootFrame.h>
#include <Sonicteam/SoX/Graphics/InstanceModelCommon.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/string.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class Item : public IPlugIn, public IDynamicLink, public IStepable, public IFlagCommunicator, public IVariable
    {
    public:
        struct ItemInfo
        {
            be<EquipFlags> EquipFlags;
            stdx::string NodeName;
            uint8_t Field20;
            SoX::RefSharedPointer<SoX::Graphics::InstanceModelCommon> spInstanceModel;
            SoX::RefSharedPointer<SoX::Scenery::Clump> spClumpA;
            SoX::RefSharedPointer<SoX::Scenery::Clump> spClumpB;
        };

        xpointer<Load> m_pLoad;
        SoX::RefSharedPointer<RootFrame> m_spRootFrame;
        stdx::vector<ItemInfo> m_ItemInfos;
        be<uint32_t> m_Flags;
    };

    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, EquipFlags, 0x00);
    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, NodeName, 0x04);
    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, Field20, 0x20);
    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, spInstanceModel, 0x24);
    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, spClumpA, 0x28);
    MARATHON_ASSERT_OFFSETOF(Item::ItemInfo, spClumpB, 0x2C);
    MARATHON_ASSERT_SIZEOF(Item::ItemInfo, 0x30);

    MARATHON_ASSERT_OFFSETOF(Item, m_pLoad, 0x30);
    MARATHON_ASSERT_OFFSETOF(Item, m_spRootFrame, 0x34);
    MARATHON_ASSERT_OFFSETOF(Item, m_ItemInfos, 0x38);
    MARATHON_ASSERT_OFFSETOF(Item, m_Flags, 0x48);
    MARATHON_ASSERT_SIZEOF(Item, 0x4C);
}
