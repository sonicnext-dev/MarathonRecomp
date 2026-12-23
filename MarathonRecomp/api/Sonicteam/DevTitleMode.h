#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/DocMode.h>
#include <Sonicteam/SoX/Graphics/FrameGP.h>
#include <Sonicteam/SoX/Scenery/Camera.h>
#include <Sonicteam/SoX/Scenery/World.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MenuListener.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class DevTitleMode : public SoX::Engine::DocMode
    {
    public:
        struct Mode
        {
            xpointer<const char> pName;
            xpointer<DocState> pState;
        };

        be<int> m_SelectedIndex;
        MARATHON_INSERT_PADDING(0x04);
        stdx::vector<Mode> m_Modes;
        xpointer<MenuListener> m_pMenuListener;
        MARATHON_INSERT_PADDING(0x0C);
        SoX::RefSharedPointer<SoX::Graphics::FrameGP> m_spFrameGP;
        MARATHON_INSERT_PADDING(0x08);
        boost::shared_ptr<SoX::Scenery::World> m_spWorld;
        boost::shared_ptr<SoX::Scenery::Camera> m_spCamera;
    };

    MARATHON_ASSERT_OFFSETOF(DevTitleMode::Mode, pName, 0x00);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode::Mode, pState, 0x04);
    MARATHON_ASSERT_SIZEOF(DevTitleMode::Mode, 0x08);

    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_SelectedIndex, 0x50);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_Modes, 0x58);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_pMenuListener, 0x68);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_spFrameGP, 0x78);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_spWorld, 0x84);
    MARATHON_ASSERT_OFFSETOF(DevTitleMode, m_spCamera, 0x8C);
    MARATHON_ASSERT_SIZEOF(DevTitleMode, 0x94);
}
