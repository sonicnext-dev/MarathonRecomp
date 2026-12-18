#pragma once

#include <Marathon.inl>
#include <Sonicteam/SoX/RefCountObject.h>
#include <stdx/string.h>

namespace Sonicteam::SoX
{
    class IResource : public RefCountObject
    {
    public:
        struct Vftable : RefCountObject::Vftable
        {
            be<uint32_t> fpLoadResource;
            MARATHON_INSERT_PADDING(0x04);
            be<uint32_t> fpGetFullPath;
            be<uint32_t> fpIsPackedResource;
        };

        be<uint32_t> m_MgrRegistryIndex; // Used to free resource.
        stdx::string m_MgrResourceName;
        stdx::string m_ResourceNameInitial;
        stdx::string m_ResourceName;
        bool m_IsManagedResource;

        bool LoadResource(void* in_pFile, uint32_t in_length)
        {
            return GuestToHostFunction<bool>(static_cast<Vftable*>(m_pVftable.get())->fpLoadResource, this, in_pFile, in_length);
        }

        stdx::string GetFullPath(stdx::string* in_pRelativePath)
        {
            auto result = guest_stack_var<stdx::string>();

            GuestToHostFunction<void>(static_cast<Vftable*>(m_pVftable.get())->fpGetFullPath, result.get(), this, in_pRelativePath);

            return *result;
        }

        bool IsPackedResource()
        {
            return GuestToHostFunction<bool>(static_cast<Vftable*>(m_pVftable.get())->fpIsPackedResource, this);
        }
    };

    MARATHON_ASSERT_OFFSETOF(IResource, m_MgrRegistryIndex, 0x08);
    MARATHON_ASSERT_OFFSETOF(IResource, m_MgrResourceName, 0x0C);
    MARATHON_ASSERT_OFFSETOF(IResource, m_ResourceNameInitial, 0x28);
    MARATHON_ASSERT_OFFSETOF(IResource, m_ResourceName, 0x44);
    MARATHON_ASSERT_OFFSETOF(IResource, m_IsManagedResource, 0x60);
    MARATHON_ASSERT_SIZEOF(IResource, 0x64);
}
