#pragma once

#include <Marathon.inl>
#include <Sonicteam/Player/Sound/Base.h>
#include <Sonicteam/Player/Sound/Material.h>
#include <Sonicteam/Player/INotification.h>
#include <Sonicteam/SoX/Audio/Sound.h>
#include <Sonicteam/SoX/Array.h>

namespace Sonicteam::Player::Sound
{
    class Standard : public Base, public INotification
    {
    public:
        struct Vftable : Base::IPlugIn::Vftable
        {
            be<uint32_t> fpPlayFootSound;
            be<uint32_t> fpPlayLandSound;
        };

        MARATHON_INSERT_PADDING(0x20);
        SoX::Array<SoX::Audio::Sound, 53> m_CommonSounds;
        be<uint32_t> m_Field130;
        uint8_t m_Field134;
        be<uint32_t> m_Field138;
        be<Material> m_MaterialType;
        be<uint32_t> m_Field140;
        be<uint32_t> m_Field144;
        MARATHON_INSERT_PADDING(0x08);

        void PlayFootSound(const Material in_materialType)
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Base::IPlugIn::m_pVftable.get())->fpPlayFootSound, this, in_materialType);
        }

        void PlayLandSound()
        {
            GuestToHostFunction<void>(static_cast<Vftable*>(Base::IPlugIn::m_pVftable.get())->fpPlayLandSound, this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(Standard, m_CommonSounds, 0x5C);
    MARATHON_ASSERT_OFFSETOF(Standard, m_Field130, 0x130);
    MARATHON_ASSERT_OFFSETOF(Standard, m_Field134, 0x134);
    MARATHON_ASSERT_OFFSETOF(Standard, m_Field138, 0x138);
    MARATHON_ASSERT_OFFSETOF(Standard, m_MaterialType, 0x13C);
    MARATHON_ASSERT_OFFSETOF(Standard, m_Field140, 0x140);
    MARATHON_ASSERT_OFFSETOF(Standard, m_Field144, 0x144);
    MARATHON_ASSERT_SIZEOF(Standard, 0x150);
}
