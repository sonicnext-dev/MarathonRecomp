#pragma once

#include <Marathon.inl>
#include <boost/shared_ptr.hpp>
#include <Sonicteam/SoX/Engine/Doc.h>
#include <Sonicteam/SoX/Engine/Task.h>
#include <Sonicteam/SoX/Array.h>
#include <Sonicteam/SoX/RefCountObject.h>
#include <Sonicteam/SoX/RefSharedPointer.h>
#include <Sonicteam/CsdObject.h>
#include <Sonicteam/HudTextParts.h>
#include <Sonicteam/TextCard.h>
#include <Sonicteam/TextEntity.h>

namespace Sonicteam
{
    class HUDGoldMedal : public SoX::RefCountObject, public SoX::Engine::Task
    {
    public:
        SoX::RefSharedPointer<CsdObject> m_spCsdObject;
        SoX::RefSharedPointer<HudTextParts> m_spMedalCountText;
        xpointer<SoX::Engine::Doc> m_pDoc;
        MARATHON_INSERT_PADDING(0x3C);
        be<uint32_t> m_EpisodeIndex;
        be<uint32_t> m_ScrollIndex;
        be<uint32_t> m_MedalCount;
        boost::shared_ptr<TextCard> m_spMedalCountTextCard;
        MARATHON_INSERT_PADDING(0x10);
        SoX::Array<boost::shared_ptr<TextCard>, 5> m_TextCards;
        SoX::Array<boost::shared_ptr<TextEntity>, 5> m_TextEntities;
    };

    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_spCsdObject, 0x54);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_spMedalCountText, 0x58);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_pDoc, 0x5C);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_EpisodeIndex, 0x9C);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_ScrollIndex, 0xA0);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_MedalCount, 0xA4);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_spMedalCountTextCard, 0xA8);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_TextCards, 0xC0);
    MARATHON_ASSERT_OFFSETOF(HUDGoldMedal, m_TextEntities, 0xE8);
    MARATHON_ASSERT_SIZEOF(HUDGoldMedal, 0x110);
}
