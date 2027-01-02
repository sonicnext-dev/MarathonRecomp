#pragma once

#include <Marathon.inl>
#include <Sonicteam/MyGraphicsDevice.h>
#include <Sonicteam/MyModelStrategy.h>
#include <stdx/string.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class MyModel;

    class MyModelStrategyNN : public MyModelStrategy
    {
    public:
        xpointer<MyGraphicsDevice> m_pGraphicsDevice;
        xpointer<MyModel> m_pModel;
        MARATHON_INSERT_PADDING(0x04);
        MARATHON_INSERT_PADDING(0xE0);
        xpointer<void> m_FieldF0;
        be<uint32_t> m_FieldF4;
        be<uint32_t> m_FieldF8;
        xpointer<void> m_FieldFC;
        stdx::string m_FilePath;
        stdx::vector<stdx::string> m_MaterialNames;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_pGraphicsDevice, 0x04);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_pModel, 0x08);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_FieldF0, 0xF0);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_FieldF4, 0xF4);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_FieldF8, 0xF8);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_FieldFC, 0xFC);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_FilePath, 0x100);
    MARATHON_ASSERT_OFFSETOF(MyModelStrategyNN, m_MaterialNames, 0x11C);
    MARATHON_ASSERT_SIZEOF(MyModelStrategyNN, 0x130);
}
