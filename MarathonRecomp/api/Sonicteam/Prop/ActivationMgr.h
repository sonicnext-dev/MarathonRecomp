#pragma once

#include <Marathon.inl>
#include <Sonicteam/Prop/ActivationObject.h>
#include <Sonicteam/Prop/ActiveArea.h>
#include <Sonicteam/Prop/ObjectActivationListener.h>
#include <Sonicteam/SoX/Scenery/VoxelSpace.h>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <stdx/vector.h>

namespace Sonicteam::Prop
{
    class ActivationMgr
    {
    public:
        xpointer<void> m_pVftable;
        be<uint32_t> m_Field04;
        SoX::LinkedList<ActivationObject> m_Field08;
        SoX::LinkedList<ActivationObject> m_Field14;
        SoX::LinkedList<ActiveArea> m_ActiveAreas;
        stdx::vector<SoX::RefSharedPointer<ObjectActivationListener>> m_ObjectActivationListeners;
        SoX::RefSharedPointer<SoX::Scenery::VoxelSpace> m_spVoxelSpace;
        be<uint32_t> m_ActivationObjectCount;
        be<uint32_t> m_Field44;
        be<uint32_t> m_Field48;
        xpointer<void> m_Field4C;
        be<uint32_t> m_Field50;
        be<uint32_t> m_Field54;
        be<uint32_t> m_Field58;
        be<uint32_t> m_Field5C;
        xpointer<SoX::RefSharedPointer<ActivationObject>> m_pActivationObjects;
    };

    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field04, 0x04);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field08, 0x08);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field14, 0x14);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_ActiveAreas, 0x20);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_ObjectActivationListeners, 0x2C);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_spVoxelSpace, 0x3C);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_ActivationObjectCount, 0x40);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field44, 0x44);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field48, 0x48);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field4C, 0x4C);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field50, 0x50);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field54, 0x54);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field58, 0x58);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_Field5C, 0x5C);
    MARATHON_ASSERT_OFFSETOF(ActivationMgr, m_pActivationObjects, 0x60);
    MARATHON_ASSERT_SIZEOF(ActivationMgr, 0x64);
}
