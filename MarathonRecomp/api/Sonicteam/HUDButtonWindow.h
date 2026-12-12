#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Chao/CSD/Manager/csdmSceneObserver.h>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/CsdResource.h>
#include <Sonicteam/HudTextParts.h>
#include <Sonicteam/TextBook.h>
#include <Sonicteam/TextCard.h>
#include <Sonicteam/TextEntity.h>

namespace Sonicteam
{
    class HUDButtonWindow;

    class HUDButtonWindowNextObserver : public SoX::RefCountObject, public Chao::CSD::CSceneObserver
    {
    public:
        SoX::RefSharedPointer<HUDButtonWindow> m_spOwner;
        MARATHON_INSERT_PADDING(0x04);
    };

    class HUDButtonWindow : public SoX::RefCountObject, public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<TextBook> m_spTextBook;
        SoX::RefSharedPointer<CsdResource> m_spCsdResource;
        HUDButtonWindowNextObserver m_NextObserver;
        be<float> m_Field80;
        boost::shared_ptr<TextCard> m_spTextCard;
        boost::shared_ptr<TextEntity> m_spTextEntity;
        SoX::RefSharedPointer<HudTextParts> m_spHudTextParts;
        be<float> m_Field98;
        bool m_IsIntroAnimStarted;
    };

    MARATHON_ASSERT_OFFSETOF(HUDButtonWindowNextObserver, m_spOwner, 0x1C);
    MARATHON_ASSERT_SIZEOF(HUDButtonWindowNextObserver, 0x24);

    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_spTextBook, 0x54);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_spCsdResource, 0x58);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_NextObserver, 0x5C);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_Field80, 0x80);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_spTextCard, 0x84);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_spTextEntity, 0x8C);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_spHudTextParts, 0x94);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_Field98, 0x98);
    MARATHON_ASSERT_OFFSETOF(HUDButtonWindow, m_IsIntroAnimStarted, 0x9C);
    MARATHON_ASSERT_SIZEOF(HUDButtonWindow, 0xA0);
}
