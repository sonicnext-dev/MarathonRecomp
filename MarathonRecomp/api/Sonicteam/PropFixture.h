#pragma once

#include <Marathon.inl>
#include <Sonicteam/Prop/EntityHandle.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/Fixture.h>

namespace Sonicteam
{
    class PropFixture : public Fixture
    {
    public:
        SoX::RefSharedPointer<Prop::EntityHandle> m_spEntityHandle;
        MARATHON_INSERT_PADDING(0x0C);
    };

    MARATHON_ASSERT_OFFSETOF(PropFixture, m_spEntityHandle, 0x170);
    MARATHON_ASSERT_SIZEOF(PropFixture, 0x180);
}
