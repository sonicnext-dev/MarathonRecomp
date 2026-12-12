#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/RenderProcess.h>
#include <Sonicteam/SoX/Math/Matrix.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/MessageReceiver.h>
#include <stdx/compare/string_compare.h>
#include <stdx/map.h>
#include <stdx/string.h>

namespace Sonicteam
{
    struct SFXMatrixArray;

    struct SFXMatrixNode
    {
        SoX::Array<xpointer<SoX::Math::Matrix4x4>, 4> Matrices;

        SFXMatrixArray* GetArray()
        {
            return reinterpret_cast<SFXMatrixArray*>(reinterpret_cast<uint8_t*>(this) - 4);
        }
    };

    struct SFXMatrixArray
    {
        be<uint32_t> Length;
        SFXMatrixNode First;
    };

    class SFXAgent : public SoX::MessageReceiver
    {
    public:
        struct Vftable : MessageReceiver::Vftable
        {
            be<uint32_t> fpReload;
            be<uint32_t> fpField0C;
            be<uint32_t> fpField10;
        };

        xpointer<SoX::Engine::Doc> m_pDoc;
        xpointer<SFXMatrixNode> m_pSFXMatricesA;
        xpointer<SFXMatrixNode> m_pSFXMatricesB;
        stdx::map<stdx::string, boost::shared_ptr<SoX::Engine::RenderProcess>, stdx::string_compare> m_RenderProcesses;
        MARATHON_INSERT_PADDING(0x08);

        void Reload()
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpReload, this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(SFXMatrixNode, Matrices, 0x00);
    MARATHON_ASSERT_SIZEOF(SFXMatrixNode, 0x10);

    MARATHON_ASSERT_OFFSETOF(SFXMatrixArray, Length, 0x00);
    MARATHON_ASSERT_OFFSETOF(SFXMatrixArray, First, 0x04);
    MARATHON_ASSERT_SIZEOF(SFXMatrixArray, 0x14);

    MARATHON_ASSERT_OFFSETOF(SFXAgent, m_pDoc, 0x04);
    MARATHON_ASSERT_OFFSETOF(SFXAgent, m_pSFXMatricesA, 0x08);
    MARATHON_ASSERT_OFFSETOF(SFXAgent, m_pSFXMatricesB, 0x0C);
    MARATHON_ASSERT_OFFSETOF(SFXAgent, m_RenderProcesses, 0x10);
    MARATHON_ASSERT_SIZEOF(SFXAgent, 0x24);
}
