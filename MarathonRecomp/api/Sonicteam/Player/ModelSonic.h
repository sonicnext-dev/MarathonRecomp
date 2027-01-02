#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/PackageModel/Object.h>
#include <Sonicteam/Player/Item.h>
#include <Sonicteam/Player/ModelStandard.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Graphics/MaterialAnimationInstanceCommon.h>
#include <Sonicteam/SoX/Scenery/Clump.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyMaterialAnimation.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class ModelSonic : public ModelStandard
    {
    public:
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP1;
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP2;
        boost::shared_ptr<PackageModel::Object> m_spPackageModelObjectSonic;
        stdx::vector<be<uint32_t>> m_FieldDC;
        boost::shared_ptr<Item> m_spItem;
        MARATHON_INSERT_PADDING(0x3C);
        SoX::Array<SoX::RefSharedPointer<SoX::Scenery::Clump>, 4> m_Clumps;
        SoX::RefSharedPointer<MyMaterialAnimation> m_spMaterialAnimation;
        SoX::RefSharedPointer<SoX::Graphics::MaterialAnimationInstanceCommon> m_spMaterialAnimationInstance;
        be<uint32_t> m_Field148;
        uint8_t m_Field14C;
    };

    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spFrameGP1, 0xCC);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spFrameGP2, 0xD0);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spPackageModelObjectSonic, 0xD4);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_FieldDC, 0xDC);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spItem, 0xEC);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_Clumps, 0x130);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spMaterialAnimation, 0x140);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_spMaterialAnimationInstance, 0x144);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_Field148, 0x148);
    MARATHON_ASSERT_OFFSETOF(ModelSonic, m_Field14C, 0x14C);
    MARATHON_ASSERT_SIZEOF(ModelSonic, 0x150);
}
