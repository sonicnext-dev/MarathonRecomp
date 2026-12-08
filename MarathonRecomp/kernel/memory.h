#pragma once

#include <bitset>
#include <map>

constexpr size_t PPC_VIRTUAL_MEMORY_BEGIN = 0x20000;
constexpr size_t PPC_LARGE_PAGE_MEMORY_BEGIN = 0x40000000;
constexpr size_t PPC_VIRTUAL_MEMORY_END = 0x70000000;
constexpr size_t PPC_PHYSICAL_MEMORY_BEGIN = 0xA0000000;
constexpr size_t PPC_PHYSICAL_MEMORY_END = PPC_MEMORY_SIZE;

// This implementation supports small pages, but since this game always uses large pages, define
// the page sizes the same so we don't bother tracking with more granularity than we need.
constexpr size_t PPC_SMALL_PAGE_SIZE = 0x10000; // 0x1000;
constexpr size_t PPC_LARGE_PAGE_SIZE = 0x10000;

struct Memory
{
    uint8_t* base{};

    Memory();

    uint32_t GetVirtualUsage();
    uint32_t GetPhysicalUsage();

    void* AllocPhysical(size_t size, size_t alignment = 0);
    void FreePhysical(void* ptr);

    uint32_t AllocateVirtual(uint32_t& address, uint32_t& size, uint32_t type);
    uint32_t FreeVirtual(uint32_t& address, uint32_t& size, uint32_t type);

    template<typename T, typename... Args>
    T* AllocPhysical(Args&&... args)
    {
        T* obj = static_cast<T*>(AllocPhysical(sizeof(T), alignof(T)));
        new (obj) T(std::forward<Args>(args)...);
        return obj;
    }

    bool IsInMemoryRange(const void* host) const noexcept
    {
        return host >= base && host < (base + PPC_MEMORY_SIZE);
    }

    void* Translate(size_t offset) const noexcept
    {
        if (offset)
        {
            assert(offset < PPC_MEMORY_SIZE);
        }
        else
        {
            return nullptr;
        }

        return base + offset;
    }

    uint32_t MapVirtual(const void* host) const noexcept
    {
        if (host)
            assert(IsInMemoryRange(host));

        return static_cast<uint32_t>(static_cast<const uint8_t*>(host) - base);
    }

    PPCFunc* FindFunction(uint32_t guest) const noexcept
    {
        return PPC_LOOKUP_FUNC(base, guest);
    }

    void InsertFunction(uint32_t guest, PPCFunc* host)
    {
        PPC_LOOKUP_FUNC(base, guest) = host;
    }

private:
    Mutex physicalMutex;
    O1HeapInstance* physicalHeap;

    Mutex pageMutex;
    std::bitset<(PPC_VIRTUAL_MEMORY_END - PPC_VIRTUAL_MEMORY_BEGIN) / PPC_SMALL_PAGE_SIZE> committedPages;
    uint32_t committedPageCount{};
    Mutex virtualMutex;
    std::map<uint32_t, uint32_t> reservations;

    template <bool Commit>
    void UpdatePages(uint32_t begin, uint32_t end, bool zero = false);
};

extern "C" void* MmGetHostAddress(uint32_t ptr);
extern Memory g_memory;
