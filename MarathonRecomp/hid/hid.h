#pragma once

#include <hid/peripheral/peripheral_manager.h>
#include <xbox.h>

namespace HID
{
    /// 
    /// Gets the main peripheral manager instance.
    /// 
    /// @returns A pointer to an instance of `HID::PeripheralManager`.
    /// 
    extern PeripheralManager* GetManager();

    /// 
    /// Gets the state of the specified user's gamepad.
    /// 
    /// @param in_userIndex The index of the user.
    /// @param out_pState   A pointer to a struct to assign the gamepad state to.
    /// 
    /// @returns `true` if the state was acquired successfully. Otherwise, `false`.
    /// 
    bool GetState(uint32_t in_userIndex, XAMINPUT_STATE* out_pState);

    /// 
    /// Sets the state of the specified user's gamepad.
    /// 
    /// @param in_userIndex  The index of the user.
    /// @param in_pVibration A pointer to a struct that stores the gamepad vibration state to set.
    /// 
    /// @returns `true` if the state was set successfully. Otherwise, `false`.
    /// 
    bool SetState(uint32_t in_userIndex, XAMINPUT_VIBRATION* in_pVibration);

    /// 
    /// Gets the capabilities of the specified user's gamepad.
    /// 
    /// @param in_userIndex      The index of the user.
    /// @param out_pCapabilities A pointer to a struct to assign the gamepad capabilities to.
    /// 
    /// @returns `true` if the capabilities were acquired successfully. Otherwise, `false`.
    /// 
    bool GetCapabilities(uint32_t in_userIndex, XAMINPUT_CAPABILITIES* out_pCapabilities);

    /// 
    /// Determines whether inputs from any user are allowed.
    /// 
    /// @returns `true` if inputs are allowed. Otherwise, `false`.
    /// 
    bool IsInputAllowed();
}
