#pragma once

#include <Marathon.inl>
#include <Sonicteam/Prop/Instance.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/PropFixture.h>
#include <Sonicteam/SavePointObjInfo.h>

namespace Sonicteam
{
    class ObjSavePoint : public PropFixture
    {
    public:
        SoX::RefSharedPointer<SavePointObjInfo> m_spObjInfo;
        MARATHON_INSERT_PADDING(0x60);
        SoX::RefSharedPointer<Prop::Instance> m_spPropInstance;
        MARATHON_INSERT_PADDING(0x08);
    };

    MARATHON_ASSERT_OFFSETOF(ObjSavePoint, m_spObjInfo, 0x180);
    MARATHON_ASSERT_OFFSETOF(ObjSavePoint, m_spPropInstance, 0x1E4);
    MARATHON_ASSERT_SIZEOF(ObjSavePoint, 0x1F0);
}
