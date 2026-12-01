#pragma once

#include <Marathon.inl>
#include <Cal/CCalRenderer.h>
#include <XAudio/XAudioSourceVoice.h>

class CCalAudioRenderer : public CCalRenderer
{
public:
    xpointer<XAudioSourceVoice> m_pSourceVoice;
    MARATHON_INSERT_PADDING(0x584);
    be<uint32_t> m_ulBusyPackets;
    MARATHON_INSERT_PADDING(0xC);
};

struct CCalAudioRendererParameters
{
    be<uint32_t> Field00;
    be<uint32_t> Category;
    be<uint32_t> QueueLength;
    xpointer<void> pEffectChain;
};

MARATHON_ASSERT_OFFSETOF(CCalAudioRenderer, m_pSourceVoice, 0x38);
MARATHON_ASSERT_OFFSETOF(CCalAudioRenderer, m_ulBusyPackets, 0x5C0);
MARATHON_ASSERT_SIZEOF(CCalAudioRenderer, 0x5D0);

MARATHON_ASSERT_OFFSETOF(CCalAudioRendererParameters, Field00, 0x00);
MARATHON_ASSERT_OFFSETOF(CCalAudioRendererParameters, Category, 0x04);
MARATHON_ASSERT_OFFSETOF(CCalAudioRendererParameters, QueueLength, 0x08);
MARATHON_ASSERT_OFFSETOF(CCalAudioRendererParameters, pEffectChain, 0x0C);
