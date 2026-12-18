#pragma once

namespace Sonicteam::SoX
{
    enum ApplicationMessageXenon : uint32_t
    {
        /// Acquires thread ownership for the graphics device.
        ApplicationMessageXenon_AcquireThreadOwnership,

        /// Releases thread ownership for the graphics device.
        ApplicationMessageXenon_ReleaseThreadOwnership,

        /// Checks if the primary user's sign-in state has changed.
        ApplicationMessageXenon_CheckSigninState,

        /// Overrides the playback state of the music player.
        ApplicationMessageXenon_OverrideBackgroundMusic,

        /// Restores the playback state of the music player.
        ApplicationMessageXenon_RestoreBackgroundMusic,

        /// 
        /// Checks if the specified user is signed in.
        /// 
        /// @param in_param0 The index of the user to check.
        /// 
        /// @returns `true` if the user is signed in. Otherwise, `false`.
        /// 
        ApplicationMessageXenon_GetSigninState,

        /// 
        /// Shows the sign-in UI.
        ///
        /// @returns `true` if the dialog was opened. Otherwise, `false`.
        /// 
        ApplicationMessageXenon_ShowSigninUI,

        /// 
        /// Reads the specified user's settings.
        /// 
        /// @param in_param0 The index of the user to read from.
        /// 
        ApplicationMessageXenon_ReadProfileSettings,

        ///
        /// Shows the storage device selector UI.
        /// 
        /// @param in_param0 The total size in bytes required for storage.
        /// 
        /// @returns `true` if the dialog was opened.
        ///          If the message is processed again whilst the dialog is already open, it returns `false`.
        /// 
        ApplicationMessageXenon_ShowDeviceSelectorUI,

        /// 
        /// Checks if the opened storage device is connected.
        /// 
        /// @returns `true` if the opened storage device is connected. Otherwise, `false`.
        /// 
        ApplicationMessageXenon_GetDeviceState,

        /// 
        /// Writes the specified achievement.
        /// 
        /// @param in_param0 The ID of the achievement to write.
        /// 
        /// @returns `true` if the achievement was written successfully. Otherwise, `false`.
        /// 
        ApplicationMessageXenon_WriteAchievement,

        /// 
        /// Sets the rich presence status for all users.
        /// 
        /// @param in_param0 The ID of the status to display.
        /// 
        ApplicationMessageXenon_SetRichPresenceStatus,

        /// 
        /// Sets the rich presence context for all users.
        /// 
        /// @param in_param0 The ID of the context to change.
        ///                  Use the `Sonicteam::SoX::RichPresenceContextXenon` enum for available contexts.
        /// @param in_param1 The ID of the status to display.
        /// 
        ApplicationMessageXenon_SetRichPresenceContext,

        /// 
        /// Gets a profile setting loaded from the primary user.
        /// 
        /// @param in_param0 The index of the setting to get.
        ///                  Use the `Sonicteam::SoX::ApplicationConfigXenon` enum for available settings.
        /// 
        /// @returns `true` if the setting is enabled. Otherwise, `false`.
        /// 
        ApplicationMessageXenon_GetProfileSetting,

        /// Resets the user and storage device IDs.
        ApplicationMessageXenon_ResetUser
    };
}
