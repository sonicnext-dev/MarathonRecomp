#include <os/media.h>

os::media::MediaPlaybackStatus os::media::GetExternalMediaPlaybackStatus()
{
    // This functionality is not supported in macOS.
    return os::media::MediaPlaybackStatus::Stopped;
}

void os::media::SetExternalMediaPlaybackStatus(const os::media::MediaPlaybackStatus in_status)
{
    // This functionality is not supported in macOS.
}
