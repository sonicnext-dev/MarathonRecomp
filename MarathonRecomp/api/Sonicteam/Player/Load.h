#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/AnimationScript.h>
#include <Sonicteam/Player/IPlugIn.h>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/Package.h>
#include <stdx/compare/string_compare.h>
#include <stdx/map.h>
#include <stdx/string.h>

namespace Sonicteam::Player
{
    class Load : public IPlugIn
    {
    public:
        stdx::map<stdx::string, SoX::RefSharedPointer<Package>, stdx::string_compare> m_Packages;
        stdx::map<stdx::string, boost::shared_ptr<AnimationScript>, stdx::string_compare> m_AnimationScripts;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_Field3C;
        be<uint32_t> m_Field40;
        be<uint32_t> m_Field44;
        be<uint32_t> m_Field48;
        xpointer<SoX::Engine::Doc> m_pDoc;
    };

    MARATHON_ASSERT_OFFSETOF(Load, m_Packages, 0x20);
    MARATHON_ASSERT_OFFSETOF(Load, m_AnimationScripts, 0x2C);
    MARATHON_ASSERT_OFFSETOF(Load, m_Field3C, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Load, m_Field40, 0x40);
    MARATHON_ASSERT_OFFSETOF(Load, m_Field44, 0x44);
    MARATHON_ASSERT_OFFSETOF(Load, m_Field48, 0x48);
    MARATHON_ASSERT_OFFSETOF(Load, m_pDoc, 0x4C);
    MARATHON_ASSERT_SIZEOF(Load, 0x50);
}
