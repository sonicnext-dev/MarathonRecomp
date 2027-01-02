#pragma once

#include <hid/peripheral/peripheral_observer.h>
#include <xbox.h>

namespace HID
{
    class PeripheralUser : public PeripheralObserver
    {
    private:
        XAMINPUT_GAMEPAD m_LastState{};
        XAMINPUT_VIBRATION m_LastVibration{};
        bool m_IsLocked{};

    public:
        uint32_t ID{};

        explicit PeripheralUser(const uint32_t in_id) : ID(in_id) {}

        /// @copydoc IPeripheralObserver::Attach(std::shared_ptr<IPeripheral>)
        virtual bool Attach(std::shared_ptr<IPeripheral> in_spPeripheral) override;

        /// @copydoc IPeripheralObserver::Detach(IPeripheral*)
        virtual bool Detach(IPeripheral* in_pPeripheral) override;

        /// 
        /// Gets the combined gamepad state simulated by all peripherals for this user.
        /// 
        XAMINPUT_GAMEPAD GetState();

        /// 
        /// Gets the last vibration state for this user.
        /// 
        XAMINPUT_VIBRATION GetVibration();

        /// 
        /// Sets the vibration state of all peripherals for this user.
        /// 
        /// @param in_rVibration The vibration state to use.
        /// @param in_duration   The duration the vibration lasts for.
        /// 
        /// @returns `true` if the vibration state was set successfully. Otherwise, `false`.
        /// 
        bool SetVibration(const XAMINPUT_VIBRATION& in_rVibration, const uint32_t in_duration = 5000);

        /// 
        /// Locks this user to prohibit newly registered peripherals being attached to them.
        /// 
        void Lock();

        /// 
        /// Unlocks this user to allow newly registered peripherals to be attached to them.
        /// 
        void Unlock();

        /// 
        /// Determines whether this user is free to attach newly registered peripherals to.
        /// 
        /// @returns `true` if the user is free. Otherwise, `false`.
        /// 
        bool IsFree() const;

        virtual bool OnBroadcastMessage(IMessage& io_rMessage) override;
        virtual bool OnProcessMessage(IMessage& io_rMessage) override;
    };
}
