#pragma once

#include <sstream>
#include <string>
#include <vector>
#include <Marathon.inl>
#include <Sonicteam/SoX/Component.h>
#include <stdx/string.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class StageMap : public SoX::Component
    {
    public:
        stdx::string m_Name;
        stdx::string m_Comment;
        stdx::vector<xpointer<StageMap>> m_Children;

        std::vector<std::string> GetStageHierarchy()
        {
            std::vector<std::string> result{};

            auto pStageMap = this;

            while (pStageMap)
            {
                if (pStageMap->m_Name.empty())
                    break;

                result.push_back(pStageMap->m_Name.c_str());

                pStageMap = pStageMap->GetParentComponent<Sonicteam::StageMap>();
            }

            std::reverse(result.begin(), result.end());

            return result;
        }

        std::string GetStagePath()
        {
            std::stringstream result{};

            const auto hierarchy = GetStageHierarchy();

            for (const auto& rName : hierarchy)
                result << "/" << rName;

            return result.str();
        }

        int GetTotalChildCount()
        {
            int result = m_Children.size();

            for (const auto& rChild : m_Children)
                result += rChild->m_Children.size();

            return result;
        }
    };

    MARATHON_ASSERT_OFFSETOF(StageMap, m_Name, 0x20);
    MARATHON_ASSERT_OFFSETOF(StageMap, m_Comment, 0x3C);
    MARATHON_ASSERT_OFFSETOF(StageMap, m_Children, 0x58);
    MARATHON_ASSERT_SIZEOF(StageMap, 0x68);
}
