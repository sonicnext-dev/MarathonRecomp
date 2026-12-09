#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/Player/GroundRayListener.h>
#include <Sonicteam/Player/Homing.h>
#include <Sonicteam/Player/IImpulseManager.h>
#include <Sonicteam/Player/IPostureControl.h>
#include <Sonicteam/Player/IPosturePlugIn.h>
#include <Sonicteam/Player/IPostureSupportSphere.h>
#include <Sonicteam/Player/IPostureSupportOttoto.h>
#include <Sonicteam/Player/IPostureSupportEdge.h>
#include <Sonicteam/Player/IPostureSupportInput.h>
#include <Sonicteam/Player/IPostureSupportRayTemplate.h>
#include <Sonicteam/Player/MovableBody.h>
#include <Sonicteam/Player/Path.h>
#include <Sonicteam/Player/PathCollision.h>
#include <Sonicteam/Player/PathGuide.h>
#include <Sonicteam/Player/PathLightDash.h>
#include <Sonicteam/Player/PathWaterSlider.h>
#include <Sonicteam/Player/PhysicsBodyList.h>
#include <Sonicteam/Player/PostureEdge.h>
#include <Sonicteam/Player/PostureRodeo.h>
#include <Sonicteam/Player/RotationGravityAxis.h>
#include <Sonicteam/SoX/Math/Vector.h>

namespace Sonicteam::Player
{
    class PostureControl : public IPostureControl, public IPostureSupportSphere, public IPostureSupportOttoto, public IPostureSupportEdge, public IPostureSupportInput, public IPostureSupportRayTemplate<GroundRayListener>
    {
    public:
        boost::shared_ptr<PhysicsBodyList> m_spPhysicsBodyList;
        be<float> m_Field31C;
        be<float> m_Field320;
        be<float> m_Field324;
        be<float> m_Field328;
        be<float> m_Field32C;
        be<uint32_t> m_Field330;
        be<float> m_Field334;
        be<uint32_t> m_Field338;
        be<float> m_Field33C;
        boost::shared_ptr<IPosturePlugIn> m_spPathPlugIn;
        boost::shared_ptr<IPosturePlugIn> m_spPathGuidePlugIn;
        boost::shared_ptr<IPosturePlugIn> m_spPathWaterSliderPlugIn;
        boost::shared_ptr<IPosturePlugIn> m_spPathLightDashPlugIn;
        boost::shared_ptr<IPosturePlugIn> m_spPathCollisionPlugIn;
        boost::shared_ptr<IImpulseManager> m_spImpulseManager;
        boost::shared_ptr<MovableBody> m_spMovableBody;
        boost::shared_ptr<RotationGravityAxis> m_spRotationGravityAxis;
        boost::shared_ptr<IPosturePlugIn> m_spHomingPlugIn;
        boost::shared_ptr<IPosturePlugIn> m_spPostureEdgePlugIn;
        MARATHON_INSERT_PADDING(0x08);
        boost::shared_ptr<IPosturePlugIn> m_spPostureRodeoPlugIn;
        SoX::Math::Vector m_Field3A0;
        SoX::Math::Vector m_Field3B0;
        uint8_t m_Field3C0;
        MARATHON_INSERT_PADDING(0x2C);
        be<uint32_t> m_Field3F0;

        Path* GetPath() const
        {
            return static_cast<Path*>(m_spPathPlugIn.get());
        }

        PathGuide* GetPathGuide() const
        {
            return static_cast<PathGuide*>(m_spPathGuidePlugIn.get());
        }

        PathWaterSlider* GetPathWaterSlider() const
        {
            return static_cast<PathWaterSlider*>(m_spPathWaterSliderPlugIn.get());
        }

        PathLightDash* GetPathLightDash() const
        {
            return static_cast<PathLightDash*>(m_spPathLightDashPlugIn.get());
        }

        PathCollision* GetPathCollision() const
        {
            return static_cast<PathCollision*>(m_spPathCollisionPlugIn.get());
        }

        template <typename T = IImpulseManager>
        T* GetImpulseManager() const
        {
            return static_cast<T*>(m_spImpulseManager.get());
        }

        Homing* GetHoming() const
        {
            return static_cast<Homing*>(m_spHomingPlugIn.get());
        }

        PostureEdge* GetPostureEdge() const
        {
            return static_cast<PostureEdge*>(m_spPostureEdgePlugIn.get());
        }

        PostureRodeo* GetPostureRodeo() const
        {
            return static_cast<PostureRodeo*>(m_spPostureRodeoPlugIn.get());
        }
    };

    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPhysicsBodyList, 0x314);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field31C, 0x31C);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field320, 0x320);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field324, 0x324);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field328, 0x328);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field32C, 0x32C);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field330, 0x330);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field334, 0x334);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field338, 0x338);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field33C, 0x33C);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPathPlugIn, 0x340);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPathGuidePlugIn, 0x348);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPathWaterSliderPlugIn, 0x350);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPathLightDashPlugIn, 0x358);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPathCollisionPlugIn, 0x360);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spImpulseManager, 0x368);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spMovableBody, 0x370);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spRotationGravityAxis, 0x378);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spHomingPlugIn, 0x380);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPostureEdgePlugIn, 0x388);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_spPostureRodeoPlugIn, 0x398);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field3A0, 0x3A0);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field3B0, 0x3B0);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field3C0, 0x3C0);
    MARATHON_ASSERT_OFFSETOF(PostureControl, m_Field3F0, 0x3F0);
    MARATHON_ASSERT_SIZEOF(PostureControl, 0x400);
}
