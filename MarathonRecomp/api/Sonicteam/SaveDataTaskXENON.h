#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/AlertWindowTask.h>
#include <Sonicteam/TextBook.h>

namespace Sonicteam
{
    class SaveDataTaskXENON : public SaveDataTask
    {
    public:
        enum Operation : uint32_t
        {
            Operation_AlertOverwrite,
            Operation_AlertNoSaveData,
            Operation_AlertSelectDevice,
            Operation_SelectStorageDevice,
            Operation_WriteSaveData,
            Operation_ReadSaveData,
            Operation_AlertSaveFailed,
            Operation_AlertLoadFailed,
            Operation_8,
            Operation_9
        };

        xpointer<AlertWindowTask> m_pAlertWindowTask;
        MARATHON_INSERT_PADDING(0x08);
        bool m_IsAccessSuccess;
        SoX::RefSharedPointer<TextBook> m_spSystemTextBook;
        be<Operation> m_Operation;
        MARATHON_INSERT_PADDING(0x04);
    };

    MARATHON_ASSERT_OFFSETOF(SaveDataTaskXENON, m_pAlertWindowTask, 0x7C);
    MARATHON_ASSERT_OFFSETOF(SaveDataTaskXENON, m_IsAccessSuccess, 0x88);
    MARATHON_ASSERT_OFFSETOF(SaveDataTaskXENON, m_spSystemTextBook, 0x8C);
    MARATHON_ASSERT_OFFSETOF(SaveDataTaskXENON, m_Operation, 0x90);
    MARATHON_ASSERT_SIZEOF(SaveDataTaskXENON, 0x98);
}
