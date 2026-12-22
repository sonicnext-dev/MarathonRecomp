#pragma once

#include <functional>
#include <hid/peripheral/i_peripheral.h>
#include <message_receiver.h>

namespace HID
{
    class IPeripheralObserver : public IMessageReceiver
    {
    public:
        using PeripheralWalker = std::function<bool(IPeripheral*)>;

        virtual ~IPeripheralObserver() = default;

        /// 
        /// Attaches a peripheral to this observer.
        /// 
        /// @param in_spPeripheral The peripheral to attach.
        /// 
        /// @returns `true` if the peripheral was attached successfully. Otherwise, `false`.
        /// 
        virtual bool Attach(std::shared_ptr<IPeripheral> in_spPeripheral) = 0;

        /// 
        /// Detaches a peripheral from this observer.
        /// 
        /// @param in_pPeripheral The peripheral to detach.
        /// 
        /// @returns `true` if the peripheral was detached successfully. Otherwise, `false`.
        /// 
        virtual bool Detach(IPeripheral* in_pPeripheral) = 0;

        /// 
        /// Detaches all peripherals from this observer.
        /// 
        /// @returns `true` if the peripherals were detached successfully. Otherwise, `false`.
        /// 
        virtual bool DetachAll() = 0;

        /// 
        /// Gets the peripheral that mutated the simulated gamepad state.
        /// 
        /// @returns A pointer to the peripheral.
        /// 
        virtual IPeripheral* GetMutator() = 0;

        /// 
        /// Gets the last peripheral that mutated the simulated gamepad state before the
        /// current peripheral was in use.
        /// 
        /// @returns A pointer to the peripheral.
        /// 
        virtual IPeripheral* GetLastMutator() = 0;

        /// 
        /// Finds a peripheral in this observer by its ID.
        /// 
        /// @param in_id The ID of the peripheral to find.
        /// 
        /// @returns If found, a pointer to the peripheral. Otherwise, `nullptr`.
        /// 
        virtual IPeripheral* FindPeripheral(uint32_t in_id) = 0;

        /// 
        /// Walks across all peripherals in this observer.
        /// 
        /// If the lambda returns `true`, iterating may continue. Otherwise, iterating will be cancelled.
        /// 
        /// @param in_rVisitor The lambda called on each peripheral.
        /// 
        virtual bool WalkPeripherals(const PeripheralWalker& in_rVisitor) = 0;
    };
}
