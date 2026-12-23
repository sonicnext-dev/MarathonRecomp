#pragma once

#include <string>
#include <hid/peripheral/peripheral_type.h>
#include <hid/peripheral/peripheral_vendor.h>
#include <message_receiver.h>
#include <xbox.h>

namespace HID
{
    class IPeripheral : public IMessageReceiver
    {
    public:
        virtual ~IPeripheral() = default;

        /// 
        /// Gets the ID of this peripheral.
        /// 
        /// @returns The ID of this peripheral acquired by the driver.
        /// 
        virtual uint32_t GetID() const = 0;

        /// 
        /// Gets the name of this peripheral.
        /// 
        /// @returns The name of this peripheral acquired by the driver.
        /// 
        virtual std::string GetName() const = 0;

        /// 
        /// Gets the type of this peripheral.
        /// 
        /// @returns The type of this peripheral determined by its implementation.
        /// 
        virtual PeripheralType GetType() const = 0;

        /// 
        /// Gets the vendor of this peripheral.
        /// 
        /// @returns The vendor of this peripheral acquired by the driver.
        /// 
        virtual PeripheralVendor GetVendor() const = 0;

        /// 
        /// Gets the gamepad state simulated by this peripheral.
        /// 
        virtual XAMINPUT_GAMEPAD GetState() = 0;

        /// 
        /// Gets the last vibration state of this peripheral.
        /// 
        virtual const XAMINPUT_VIBRATION& GetVibration() const = 0;

        /// 
        /// Sets the vibration state of this peripheral.
        /// 
        /// @param in_rVibration The vibration state to use.
        /// @param in_duration   The duration the vibration lasts for.
        /// 
        /// @returns `true` if the vibration state was set successfully. Otherwise, `false`.
        /// 
        virtual bool SetVibration(const XAMINPUT_VIBRATION& in_rVibration, const uint32_t in_duration = 5000) = 0;

        /// 
        /// Gets the active state of this peripheral.
        /// 
        /// @returns `true` if this peripheral is active and accepting inputs. Otherwise, `false`.
        /// 
        virtual bool GetActive() const = 0;

        /// 
        /// Sets the active state of this peripheral.
        /// 
        /// @param in_isActive Determines whether this peripheral is active and accepting inputs.
        /// 
        virtual void SetActive(bool in_isActive) = 0;

        /// 
        /// Determines whether this peripheral is actively mutating the gamepad state.
        /// 
        /// @param in_deadzone The deadzone at which analog sticks are detected.
        /// 
        /// @returns `true` if this peripheral mutated the gamepad state. Otherwise, `false`.
        /// 
        virtual bool IsMutator(const float in_deadzone = 0.12f) const = 0;
    };
}
