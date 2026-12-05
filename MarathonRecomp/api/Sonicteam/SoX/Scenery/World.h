#pragma once

#include <Marathon.inl>
#include <boost/noncopyable.hpp>

namespace Sonicteam::SoX::Scenery
{
    class World : public boost::noncopyable
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            MARATHON_INSERT_PADDING(0x74);
        };

        xpointer<Vftable> m_pVftable;
    };

    MARATHON_ASSERT_SIZEOF(World, 0x04);
}
