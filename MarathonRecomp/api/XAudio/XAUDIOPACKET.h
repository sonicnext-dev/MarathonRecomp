#pragma once

#include <Marathon.inl>

struct XAUDIOPACKET
{
    xpointer<void> pBuffer;
    be<uint32_t> BufferSize;
    MARATHON_INSERT_PADDING(0x4C);
    xpointer<void> pContext;
};

MARATHON_ASSERT_OFFSETOF(XAUDIOPACKET, pBuffer, 0x00);
MARATHON_ASSERT_OFFSETOF(XAUDIOPACKET, BufferSize, 0x04);
MARATHON_ASSERT_OFFSETOF(XAUDIOPACKET, pContext, 0x54);
MARATHON_ASSERT_SIZEOF(XAUDIOPACKET, 0x58);
