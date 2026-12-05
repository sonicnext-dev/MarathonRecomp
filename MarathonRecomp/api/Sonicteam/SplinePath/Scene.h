#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/IResource2.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/SplinePath/SceneMgr.h>
#include <stdx/compare/string_compare.h>
#include <stdx/map.h>
#include <stdx/string.h>
#include <stdx/vector.h>

namespace Sonicteam::SplinePath
{
    class Instance;

    class Scene : public SoX::IResource2<Scene, SceneMgr>
    {
    public:
        stdx::map<stdx::string, uint32_t, stdx::string_compare> m_InstanceIDs;
        stdx::vector<SoX::RefSharedPointer<Instance>> m_Instances;
        stdx::vector<stdx::string> m_InstanceNames;

        SoX::RefSharedPointer<Instance> Find(const char* in_pName)
        {
            if (m_InstanceIDs.empty())
                return nullptr;

            const auto it = m_InstanceIDs.find(in_pName);

            if (it == m_InstanceIDs.end())
                return nullptr;

            return m_Instances[it->second];
        }
    };

    MARATHON_ASSERT_OFFSETOF(Scene, m_InstanceIDs, 0x64);
    MARATHON_ASSERT_OFFSETOF(Scene, m_Instances, 0x70);
    MARATHON_ASSERT_OFFSETOF(Scene, m_InstanceNames, 0x80);
    MARATHON_ASSERT_SIZEOF(Scene, 0x90);
}
