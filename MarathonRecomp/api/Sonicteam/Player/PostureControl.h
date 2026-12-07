#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/IImpulseManager.h>
#include <Sonicteam/Player/IPostureControl.h>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/IPostureSupportSphere.h>
#include <Sonicteam/Player/IPostureSupportOttoto.h>
#include <Sonicteam/Player/IPostureSupportEdge.h>
#include <Sonicteam/Player/IPostureSupportInput.h>
#include <Sonicteam/Player/IPostureSupportRayTemplate.h>
#include <Sonicteam/Player/GroundRayListener.h>

namespace Sonicteam::Player
{
    class PostureControl : public IPostureControl, public IPostureSupportSphere, public IPostureSupportOttoto, public IPostureSupportEdge, public IPostureSupportInput, public IPostureSupportRayTemplate<GroundRayListener>
    {
    public:
        MARATHON_INSERT_PADDING(0x34);
        xpointer<IPosturePlugIn> m_pPathGuidePlugIn;
        MARATHON_INSERT_PADDING(0x1C);
        xpointer<IImpulseManager> m_pImpulseManager;
        MARATHON_INSERT_PADDING(0x90);
    };

    MARATHON_ASSERT_OFFSETOF(PostureControl, m_pPathGuidePlugIn, 0x348);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_pImpulseManager, 0x368);
    MARATHON_ASSERT_SIZEOF(PostureControl, 0x400);
}
