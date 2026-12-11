#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Graphics/TechniqueFXL.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/ISceneParam.h>
#include <stdx/compare/string_compare.h>
#include <stdx/map.h>
#include <stdx/string.h>

namespace Sonicteam
{
    class SceneParamManager
    {
    public:
        xpointer<void> m_pVftable;
        xpointer<SoX::Engine::Doc> m_pDoc;
        stdx::map<stdx::string, SoX::RefSharedPointer<ISceneParam>, stdx::string_compare> m_SceneParams;
        MARATHON_INSERT_PADDING(0x0C); // stdx::map<?, ?>
        MARATHON_INSERT_PADDING(0x08);
        SoX::RefSharedPointer<SoX::Graphics::TechniqueFXL> m_spTechnique;
        MARATHON_INSERT_PADDING(0x1C);

        template <typename T = ISceneParam>
        T* FindSceneParam(const char* in_pName)
        {
            for (const auto& [rName, spSceneParam] : m_SceneParams)
            {
                if (rName == in_pName)
                    return spSceneParam.get();
            }

            return nullptr;
        }
    };

    MARATHON_ASSERT_OFFSETOF(SceneParamManager, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(SceneParamManager, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(SceneParamManager, m_SceneParams, 0x08);
    MARATHON_ASSERT_OFFSETOF(SceneParamManager, m_spTechnique, 0x28);
    MARATHON_ASSERT_SIZEOF(SceneParamManager, 0x48);
}
