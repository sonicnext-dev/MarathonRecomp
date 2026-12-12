#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Graphics/Vertex.h>
#include <Sonicteam/SoX/Scenery/Drawable.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/MyGraphicsDevice.h>

namespace Sonicteam
{
    class CObjBalloonIconDrawable : public SoX::Scenery::Drawable
    {
    public:
        xpointer<MyGraphicsDevice> m_pMyGraphicsDevice;
        MARATHON_INSERT_PADDING(0x24);
        SoX::Array<SoX::Graphics::Vertex, 4> m_Vertices; // BL, TL, BR, TR
        MARATHON_INSERT_PADDING(0x18);
    };

    MARATHON_ASSERT_OFFSETOF(CObjBalloonIconDrawable, m_pMyGraphicsDevice, 0x70);
    MARATHON_ASSERT_OFFSETOF(CObjBalloonIconDrawable, m_Vertices, 0x98);
    MARATHON_ASSERT_SIZEOF(CObjBalloonIconDrawable, 0x1A0);
}
