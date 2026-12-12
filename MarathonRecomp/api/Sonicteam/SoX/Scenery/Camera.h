#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Math/Vector2.h>

namespace Sonicteam::SoX::Scenery
{
    class Camera
    {
    public:
        struct Vftable
        {
            be<uint32_t> fpDtor;
            be<uint32_t> fpGetFar;
            be<uint32_t> fpGetFOV;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpGetNear;
            be<uint32_t> fpGetAspectRatio;
            MARATHON_INSERT_PADDING(0x24);
            be<uint32_t> fpSetFar;
            be<uint32_t> fpSetFOV;
            be<uint32_t> fpSetViewMatrix;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpSetAspectRatio;
            MARATHON_INSERT_PADDING(0x1C);
            be<uint32_t> fpSetWorldIntersectionCSM;
            MARATHON_INSERT_PADDING(0x1C);
            be<uint32_t> fpUpdate;
        };

        xpointer<Vftable> m_pVftable;

        void* Destroy(uint32_t in_flags = 1)
        {
            return GuestToHostFunction<void*>(m_pVftable->fpDtor, this, in_flags);
        }

        float GetFar()
        {
            return GuestToHostFunction<float>(m_pVftable->fpGetFar, this);
        }

        float GetFOV()
        {
            return GuestToHostFunction<float>(m_pVftable->fpGetFOV, this);
        }

        float GetNear()
        {
            return GuestToHostFunction<float>(m_pVftable->fpGetNear, this);
        }

        Math::Vector2 GetAspectRatio()
        {
            const auto result = guest_stack_var<Math::Vector2>();

            GuestToHostFunction<Math::Vector2*>(m_pVftable->fpGetAspectRatio, result.get(), this);

            return *result;
        }

        int SetFar(double in_far)
        {
            return GuestToHostFunction<int>(m_pVftable->fpSetFar, this, in_far);
        }

        int SetFOV(double in_fov)
        {
            return GuestToHostFunction<int>(m_pVftable->fpSetFOV, this, in_fov);
        }

        int SetAspectRatio(float in_width, float in_height)
        {
            const auto aspectRatio = guest_stack_var<Math::Vector2>(in_width, in_height);

            return GuestToHostFunction<int>(m_pVftable->fpSetAspectRatio, this, aspectRatio.get());
        }

        int Update()
        {
            struct Unknown
            {
                MARATHON_INSERT_PADDING(0x40);
            };

            guest_stack_var<Unknown> unknown;

            return GuestToHostFunction<int>(m_pVftable->fpUpdate, unknown.get(), this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpSetFar, 0x3C);
    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpSetFOV, 0x40);
    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpSetViewMatrix, 0x44);
    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpSetAspectRatio, 0x4C);
    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpSetWorldIntersectionCSM, 0x6C);
    MARATHON_ASSERT_OFFSETOF(Camera::Vftable, fpUpdate, 0x8C);
    MARATHON_ASSERT_SIZEOF(Camera::Vftable, 0x90);

    MARATHON_ASSERT_OFFSETOF(Camera, m_pVftable, 0x00);
    MARATHON_ASSERT_SIZEOF(Camera, 0x04);
}
