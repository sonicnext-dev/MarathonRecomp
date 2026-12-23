#pragma once

#include <hid/peripheral/i_peripheral_observer.h>

namespace HID
{
    class IPeripheralManager : public IPeripheralObserver
    {
    public:
        virtual ~IPeripheralManager() = default;

        /// 
        /// Registers a peripheral to this manager.
        /// 
        /// @param in_spPeripheral The peripheral to register.
        /// 
        /// @returns `true` if the peripheral was registered successfully. Otherwise, `false`.
        /// 
        virtual bool Register(std::shared_ptr<IPeripheral> in_spPeripheral) = 0;

        /// 
        /// Unregisters a peripheral from this manager.
        /// 
        /// @param in_pPeripheral The peripheral to unregister.
        /// 
        /// @returns `true` if the peripheral was unregistered successfully. Otherwise, `false`.
        /// 
        virtual bool Unregister(IPeripheral* in_pPeripheral) = 0;
    };
}
