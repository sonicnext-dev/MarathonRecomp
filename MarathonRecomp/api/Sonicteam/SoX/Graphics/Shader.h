#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Graphics/ShaderMgr.h>
#include <Sonicteam/SoX/IResource2.h>

namespace Sonicteam::SoX::Graphics
{
    class Shader : public IResource2<Shader, ShaderMgr>
    {
    public:
        be<uint32_t> m_Field64;
        boost::shared_ptr<void> m_Field68;
    };

    MARATHON_ASSERT_OFFSETOF(Shader, m_Field64, 0x64);
    MARATHON_ASSERT_OFFSETOF(Shader, m_Field68, 0x68);
    MARATHON_ASSERT_SIZEOF(Shader, 0x70);
}
