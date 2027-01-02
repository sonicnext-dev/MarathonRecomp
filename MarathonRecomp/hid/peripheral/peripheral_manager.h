#pragma once

#include <hid/peripheral/i_peripheral_manager.h>
#include <hid/peripheral/i_peripheral.h>
#include <hid/peripheral/peripheral_user.h>

namespace HID
{
    class PeripheralManager : public IPeripheralManager
    {
    protected:
        IPeripheral* m_LastMutator{};

    public:
        /// 
        /// Initialises the peripheral manager.
        /// 
        /// @returns `true` if initialisation was successful. Otherwise, `false`.
        /// 
        virtual bool Init();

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

        /// @copydoc IPeripheralObserver::Walk(IPeripheralManager::PeripheralWalker&)
        virtual bool WalkPeripherals(const IPeripheralManager::PeripheralWalker& in_rVisitor) override;

        /// @copydoc IPeripheralManager::Register(std::shared_ptr<IPeripheral>)
        virtual bool Register(std::shared_ptr<IPeripheral> in_spPeripheral) override;

        /// @copydoc IPeripheralManager::Unregister(IPeripheral*)
        virtual bool Unregister(IPeripheral* in_pPeripheral) override;

        virtual bool OnBroadcastMessage(IMessage& io_rMessage) override;
        virtual bool OnProcessMessage(IMessage& io_rMessage) override;

        /// 
        /// Finds a user by their ID.
        /// 
        /// @param in_userId The ID of the user to find.
        /// 
        /// @returns If found, a pointer to the user. Otherwise, `nullptr`.
        /// 
        PeripheralUser* FindUser(uint32_t in_userId);

        /// 
        /// Finds all users of the specified peripheral.
        /// 
        /// @param in_pPeripheral The peripheral to search for in each user.
        /// 
        /// @returns A collection of users that the specified peripheral is attached to.
        /// 
        std::vector<PeripheralUser*> FindUsers(const IPeripheral* in_pPeripheral);
    };
}
