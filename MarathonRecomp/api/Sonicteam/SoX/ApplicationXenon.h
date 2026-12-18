#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/Engine/Application.h>
#include <Sonicteam/SoX/Array.h>
#include <d3dxb.h>

namespace Sonicteam::SoX
{
    class ApplicationXenon : public Engine::Application
    {
    public:
        struct DeviceInfo
        {
            be<uint32_t> DeviceState;
            xpointer<void> pDevice;
            D3DXBSURFACE_PARAMETERS SurfaceParamsA;
            D3DXBSURFACE_PARAMETERS SurfaceParamsB;
            D3DXBSURFACE_PARAMETERS SurfaceParamsC;
            xpointer<void> pColorTile2x;
            xpointer<void> pDepthTile2x;
            xpointer<void> pColorTile4x;
            xpointer<void> pDepthTile4x;
            D3DXBPRESENT_PARAMETERS PresentParameters;
        };

        enum SigninState : uint32_t
        {
            SigninState_None,
            SigninState_Local,
            SigninState_Live
        };

        be<uint64_t> m_FirstPerformanceCount;
        be<uint64_t> m_FirstPerformanceFrequency;
        be<uint32_t> m_DeviceState;
        xpointer<void> m_pDevice;
        DeviceInfo m_DeviceInfo;
        be<uint64_t> m_DeltaTimePreUpdate;
        be<uint64_t> m_DeltaTimePostUpdate;
        bool m_IsDeviceInitialized;
        MARATHON_INSERT_PADDING(0x07);
        xpointer<void> m_pFrontBufferTexture;
        xpointer<void> m_pBackBufferSurface;
        xpointer<void> m_pDepthStencilSurface;
        xpointer<void> m_pColorTile2x;
        xpointer<void> m_pDepthTile2x;
        xpointer<void> m_pColorTile4x;
        xpointer<void> m_pDepthTile4x;
        be<uint32_t> m_VertexShaderGPRCount;
        be<uint32_t> m_PixelShaderGPRCount;
        be<uint32_t> m_hNotification;
        Array<bool, 1> m_ProfileSettings;
        bool m_Field121;
        bool m_IsSystemUIOpen;
        bool m_IsReturningToTitle;
        bool m_IsSigninUIOpen;
        bool m_IsSigninChanged;
        bool m_IsDeviceSelectorUIOpen;
        be<SigninState> m_SigninState;
        XXOVERLAPPED m_DeviceSelectorUIOverlapped;
        be<uint32_t> m_DeviceSelectorUIStatus;
        be<uint32_t> m_RichPresenceStatus;
        Array<be<uint32_t>, 2> m_RichPresenceContexts;
        XXOVERLAPPED m_MessageBoxUIOverlapped;
        be<uint32_t> m_MessageBoxUIResult;
        MARATHON_INSERT_PADDING(0x04);
        be<uint32_t> m_MessageBoxUIStatus;

        double GetDeltaTime() const
        {
            return m_DeltaTimePreUpdate * 0.000001;
        }
    };

    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, DeviceState, 0x00);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, pDevice, 0x04);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, SurfaceParamsA, 0x08);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, SurfaceParamsB, 0x14);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, SurfaceParamsC, 0x20);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, pColorTile2x, 0x2C);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, pDepthTile2x, 0x30);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, pColorTile4x, 0x34);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, pDepthTile4x, 0x38);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon::DeviceInfo, PresentParameters, 0x3C);
    MARATHON_ASSERT_SIZEOF(ApplicationXenon::DeviceInfo, 0xB8);

    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_FirstPerformanceCount, 0x10);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_FirstPerformanceFrequency, 0x18);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeviceState, 0x20);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pDevice, 0x24);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeviceInfo, 0x28);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeltaTimePreUpdate, 0xE0);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeltaTimePostUpdate, 0xE8);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsDeviceInitialized, 0xF0);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pFrontBufferTexture, 0xF8);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pBackBufferSurface, 0xFC);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pDepthStencilSurface, 0x100);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pColorTile2x, 0x104);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pDepthTile2x, 0x108);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pColorTile4x, 0x10C);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_pDepthTile4x, 0x110);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_VertexShaderGPRCount, 0x114);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_PixelShaderGPRCount, 0x118);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_hNotification, 0x11C);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_ProfileSettings, 0x120);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_Field121, 0x121);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsSystemUIOpen, 0x122);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsReturningToTitle, 0x123);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsSigninUIOpen, 0x124);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsSigninChanged, 0x125);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_IsDeviceSelectorUIOpen, 0x126);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_SigninState, 0x128);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeviceSelectorUIOverlapped, 0x12C);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_DeviceSelectorUIStatus, 0x148);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_RichPresenceStatus, 0x14C);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_RichPresenceContexts, 0x150);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_MessageBoxUIOverlapped, 0x158);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_MessageBoxUIResult, 0x174);
    MARATHON_ASSERT_OFFSETOF(ApplicationXenon, m_MessageBoxUIStatus, 0x17C);
    MARATHON_ASSERT_SIZEOF(ApplicationXenon, 0x180);
}
