#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/HairSimulator.h>
#include <Sonicteam/SoX/Graphics/AnimationHierarchyCommon.h>
#include <Sonicteam/SoX/Graphics/Node.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/vector.h>

namespace Sonicteam::Player
{
    class HairHierarchy : public SoX::Graphics::AnimationHierarchyCommon
    {
    public:
        stdx::vector<boost::shared_ptr<HairSimulator>> m_HairSimulators;
        SoX::RefSharedPointer<SoX::Graphics::Node> m_spNode;
    };

    MARATHON_ASSERT_OFFSETOF(HairHierarchy, m_HairSimulators, 0x6C);
    MARATHON_ASSERT_OFFSETOF(HairHierarchy, m_spNode, 0x7C);
    MARATHON_ASSERT_SIZEOF(HairHierarchy, 0x80);
}
