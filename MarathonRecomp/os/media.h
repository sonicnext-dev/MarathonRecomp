#pragma once

namespace os::media
{
    enum class MediaPlaybackStatus
    {
        Stopped,
        Playing,
        Paused
    };

    MediaPlaybackStatus GetExternalMediaPlaybackStatus();
    void SetExternalMediaPlaybackStatus(MediaPlaybackStatus in_status);
}
