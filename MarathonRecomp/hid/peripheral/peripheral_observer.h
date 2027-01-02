#pragma once

#include <vector>
#include <hid/peripheral/i_peripheral_observer.h>
#include <hid/peripheral/i_peripheral.h>

namespace HID
{
    class PeripheralObserver : public IPeripheralObserver
    {
    protected:
        std::vector<std::weak_ptr<IPeripheral>> m_Observees{};
        IPeripheral* m_LastMutator{};

    public:
        /// @copydoc IPeripheralObserver::Attach(std::shared_ptr<IPeripheral>)
        virtual bool Attach(std::shared_ptr<IPeripheral> in_spPeripheral) override;

        /// @copydoc IPeripheralObserver::Detach(IPeripheral*)
        virtual bool Detach(IPeripheral* in_pPeripheral) override;

        /// @copydoc IPeripheralObserver::DetachAll()
        virtual bool DetachAll() override;

        /// @copydoc IPeripheralObserver::GetMutator()
        virtual IPeripheral* GetMutator() override;

        /// @copydoc IPeripheralObserver::GetLastMutator()
        virtual IPeripheral* GetLastMutator() override;

        /// @copydoc IPeripheralObserver::Find(uint32_t)
        virtual IPeripheral* FindPeripheral(uint32_t in_id) override;

        /// @copydoc IPeripheralObserver::Walk(PeripheralWalker&)
        virtual bool WalkPeripherals(const PeripheralWalker& in_rVisitor) override;
    };
}
