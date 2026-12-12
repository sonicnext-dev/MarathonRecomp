#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/LinkedList.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/MyTexture.h>
#include <Sonicteam/Postprocess.h>
#include <stdx/vector.h>

namespace Sonicteam
{
    class PostprocessController
    {
    public:
        xpointer<void> m_pVftable;
        xpointer<SoX::Engine::Doc> m_pDoc;
        SoX::LinkedList<Postprocess> m_Postprocesses;
        stdx::vector<SoX::RefSharedPointer<MyTexture>> m_RenderTargetTextures;
        stdx::vector<SoX::RefSharedPointer<MyTexture>> m_DepthStencilTextures;
        MARATHON_INSERT_PADDING(0x04);
        SoX::RefSharedPointer<MyTexture> m_spFrameBufferTexture;
    };

    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_pVftable, 0x00);
    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_Postprocesses, 0x08);
    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_RenderTargetTextures, 0x14);
    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_DepthStencilTextures, 0x24);
    MARATHON_ASSERT_OFFSETOF(PostprocessController, m_spFrameBufferTexture, 0x38);
    MARATHON_ASSERT_SIZEOF(PostprocessController, 0x3C);
}
