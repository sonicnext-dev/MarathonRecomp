#include <os/media.h>
#include <os/logger.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Media.Control.h>

using namespace winrt;
using namespace winrt::Windows::Foundation;
using namespace winrt::Windows::Media::Control;

static GlobalSystemMediaTransportControlsSessionManager GetSessionManager()
{
    static GlobalSystemMediaTransportControlsSessionManager sessionManager = nullptr;

    if (sessionManager)
        return sessionManager;

    try
    {
        init_apartment();
        return sessionManager = GlobalSystemMediaTransportControlsSessionManager::RequestAsync().get();
    }
    catch (...)
    {
        LOGF_ERROR("Failed to acquire GSMTC session manager: 0x{:X}", to_hresult().value);
    }

    return nullptr;
}

static GlobalSystemMediaTransportControlsSession GetCurrentSession()
{
    const auto sessionManager = GetSessionManager();

    if (!sessionManager)
        return nullptr;

    try
    {
        return sessionManager.GetCurrentSession();
    }
    catch (...)
    {
        LOGF_ERROR("Failed to acquire current GSMTC session: 0x{:X}", to_hresult().value);
    }

    return nullptr;
}

static GlobalSystemMediaTransportControlsSessionPlaybackInfo GetPlaybackInfo()
{
    const auto session = GetCurrentSession();

    if (!session)
        return nullptr;

    try
    {
        return session.GetPlaybackInfo();
    }
    catch (...)
    {
        LOGF_ERROR("Failed to acquire GSMTC playback info: 0x{:X}", to_hresult().value);
    }

    return nullptr;
}

os::media::MediaPlaybackStatus os::media::GetExternalMediaPlaybackStatus()
{
    if (const auto playbackInfo = GetPlaybackInfo())
    {
        try
        {
            switch (playbackInfo.PlaybackStatus())
            {
                case GlobalSystemMediaTransportControlsSessionPlaybackStatus::Changing:
                case GlobalSystemMediaTransportControlsSessionPlaybackStatus::Playing:
                    return os::media::MediaPlaybackStatus::Playing;

                case GlobalSystemMediaTransportControlsSessionPlaybackStatus::Paused:
                    return os::media::MediaPlaybackStatus::Paused;

                default:
                    return os::media::MediaPlaybackStatus::Stopped;
            }
        }
        catch (...)
        {
            LOGF_ERROR("Failed to get GSMTC playback status: 0x{:X}", to_hresult().value);
        }
    }

    return os::media::MediaPlaybackStatus::Stopped;
}

void os::media::SetExternalMediaPlaybackStatus(const os::media::MediaPlaybackStatus in_status)
{
    const auto session = GetCurrentSession();

    if (!session)
        return;

    try
    {
        switch (in_status)
        {
            case os::media::MediaPlaybackStatus::Stopped:
                session.TryStopAsync();
                break;

            case os::media::MediaPlaybackStatus::Playing:
                session.TryPlayAsync();
                break;

            case os::media::MediaPlaybackStatus::Paused:
                session.TryPauseAsync();
                break;
        }
    }
    catch (...)
    {
        LOGF_ERROR("Failed to set GSMTC playback status: 0x{:X}", to_hresult().value);
    }
}
