#pragma once

#include <Marathon.inl>

namespace Sonicteam::Player
{
    class IPosturePlugIn
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpFunc04;
            be<uint32_t> fpFunc08;
            be<uint32_t> fpIsActive;
            be<uint32_t> fpIsInactive;
            be<uint32_t> fpFunc14;
            be<uint32_t> fpFunc18;
            be<uint32_t> fpFunc1C;
            be<uint32_t> fpFunc20;
            be<uint32_t> fpFunc24;
            be<uint32_t> fpFunc28;
        };

        xpointer<Vftable> m_pVftable;

        bool IsActive()
        {
            return GuestToHostFunction<bool>(m_pVftable->fpIsActive, this);
        }

        bool IsInactive()
        {
            return GuestToHostFunction<bool>(m_pVftable->fpIsInactive, this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpDtor, 0x00);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc04, 0x04);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc08, 0x08);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpIsActive, 0x0C);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpIsInactive, 0x10);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc14, 0x14);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc18, 0x18);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc1C, 0x1C);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc20, 0x20);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc24, 0x24);
    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn::Vftable, fpFunc28, 0x28);
    MARATHON_ASSERT_SIZEOF(IPosturePlugIn::Vftable, 0x2C);

    MARATHON_ASSERT_OFFSETOF(IPosturePlugIn, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(IPosturePlugIn, 0x04);
}
