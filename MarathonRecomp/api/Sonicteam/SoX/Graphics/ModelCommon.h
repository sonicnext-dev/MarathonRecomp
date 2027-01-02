#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Model.h>
#include <stdx/compare/string_compare.h>
#include <stdx/map.h>
#include <stdx/string.h>

namespace Sonicteam::SoX::Graphics
{
    class ModelCommon : public Model
    {
    public:
        xpointer<void> m_Field64;
        stdx::map<stdx::string, be<int>, stdx::string_compare> m_NodeIDs;
        stdx::map<stdx::string, be<int>, stdx::string_compare> m_MaterialIDs;
    };

    MARATHON_ASSERT_OFFSETOF(ModelCommon, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(ModelCommon, m_NodeIDs, 0x68);
    MARATHON_ASSERT_OFFSETOF(ModelCommon, m_MaterialIDs, 0x74);
    MARATHON_ASSERT_SIZEOF(ModelCommon, 0x80);
}
