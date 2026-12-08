#include <stdafx.h>
#include "memory.h"
#include "xdm.h"

constexpr size_t DEFAULT_HOST_MEMORY_BEGIN = 0x100000000;

Memory::Memory()
{
#ifdef _WIN32
    base = (uint8_t*)VirtualAlloc((void*)DEFAULT_HOST_MEMORY_BEGIN, PPC_MEMORY_SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (base == nullptr)
        base = (uint8_t*)VirtualAlloc(nullptr, PPC_MEMORY_SIZE, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (base == nullptr)
        return;

    DWORD oldProtect;
    VirtualProtect(base, PPC_VIRTUAL_MEMORY_BEGIN, PAGE_NOACCESS, &oldProtect);
#else
    base = (uint8_t*)mmap((void*)DEFAULT_HOST_MEMORY_BEGIN, PPC_MEMORY_SIZE, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

    if (base == (uint8_t*)MAP_FAILED)
        base = (uint8_t*)mmap(nullptr, PPC_MEMORY_SIZE, PROT_READ | PROT_WRITE, MAP_ANON | MAP_PRIVATE, -1, 0);

    if (base == nullptr)
        return;

    mprotect(base, PPC_VIRTUAL_MEMORY_BEGIN, PROT_NONE);
#endif

    for (size_t i = 0; PPCFuncMappings[i].guest != 0; i++)
    {
        if (PPCFuncMappings[i].host != nullptr)
            InsertFunction(PPCFuncMappings[i].guest, PPCFuncMappings[i].host);
    }

    physicalHeap = o1heapInit(Translate(PPC_PHYSICAL_MEMORY_BEGIN), PPC_PHYSICAL_MEMORY_END - PPC_PHYSICAL_MEMORY_BEGIN);
}

uint32_t Memory::GetVirtualUsage()
{
    std::lock_guard lock(pageMutex);
    return committedPageCount * PPC_SMALL_PAGE_SIZE;
}

uint32_t Memory::GetPhysicalUsage()
{
    std::lock_guard physicalHeapLock(physicalMutex);
    return o1heapGetDiagnostics(physicalHeap).allocated;
}

void* Memory::AllocPhysical(size_t size, size_t alignment)
{
    size = std::max<size_t>(1, size);
    alignment = alignment == 0 ? 0x1000 : std::max<size_t>(16, alignment);

    std::lock_guard lock(physicalMutex);

    void* ptr = o1heapAllocate(physicalHeap, size + alignment);
    size_t aligned = ((size_t)ptr + alignment) & ~(alignment - 1);

    *((void**)aligned - 1) = ptr;
    *((size_t*)aligned - 2) = size + O1HEAP_ALIGNMENT;

    return (void*)aligned;
}

void Memory::FreePhysical(void* ptr)
{
    std::lock_guard lock(physicalMutex);
    o1heapFree(physicalHeap, *((void**)ptr - 1));
}

uint32_t Memory::AllocateVirtual(uint32_t& address, uint32_t& size, uint32_t type)
{
    // Page size is a property of the region, as on hardware
    bool large = address != 0 ? address >= PPC_LARGE_PAGE_MEMORY_BEGIN : (type & X_MEM_LARGE_PAGES) != 0;
    uint32_t pageSize = large ? PPC_LARGE_PAGE_SIZE : PPC_SMALL_PAGE_SIZE;

    uint64_t end = (uint64_t(address) + size + pageSize - 1) & ~uint64_t(pageSize - 1);
    uint32_t begin = address & ~(pageSize - 1);
    uint32_t regionSize = uint32_t(end - begin);

    if (regionSize == 0)
        return STATUS_INVALID_PARAMETER;

    std::lock_guard lock(virtualMutex);

    if (begin == 0)
    {
        uint32_t rangeBegin = large ? PPC_LARGE_PAGE_MEMORY_BEGIN : PPC_VIRTUAL_MEMORY_BEGIN;
        uint32_t rangeEnd = large ? PPC_VIRTUAL_MEMORY_END : PPC_LARGE_PAGE_MEMORY_BEGIN;

        // First fit, bottom up
        begin = rangeBegin;

        for (auto it = reservations.lower_bound(rangeBegin); it != reservations.end() && it->first < rangeEnd; ++it)
        {
            if (it->first - begin >= regionSize)
                break;

            begin = it->first + it->second;
        }

        if (rangeEnd - begin < regionSize)
            return STATUS_NO_MEMORY;

        end = begin + regionSize;
        reservations.emplace(begin, regionSize);
    }
    else
    {
        // Reserving at a fixed address isn't supported
        assert((type & X_MEM_RESERVE) == 0);

        auto reservation = reservations.upper_bound(begin);
        if (reservation == reservations.begin() || end > std::prev(reservation)->first + std::prev(reservation)->second)
            return STATUS_CONFLICTING_ADDRESSES;
    }

    if ((type & X_MEM_COMMIT) != 0)
        UpdatePages<true>(begin, uint32_t(end), (type & X_MEM_NOZERO) == 0);

    address = begin;
    size = regionSize;

    return STATUS_SUCCESS;
}

uint32_t Memory::FreeVirtual(uint32_t& address, uint32_t& size, uint32_t type)
{
    std::lock_guard lock(virtualMutex);

    auto reservation = reservations.upper_bound(address);
    if (reservation == reservations.begin())
        return STATUS_MEMORY_NOT_ALLOCATED;

    --reservation;

    uint32_t begin = reservation->first;
    uint32_t end = reservation->first + reservation->second;

    if (address >= end)
        return STATUS_MEMORY_NOT_ALLOCATED;

    if ((type & X_MEM_RELEASE) != 0)
    {
        if (address != begin)
            return STATUS_FREE_VM_NOT_AT_BASE;

        reservations.erase(reservation);
    }
    else
    {
        uint32_t pageSize = begin >= PPC_LARGE_PAGE_MEMORY_BEGIN ? PPC_LARGE_PAGE_SIZE : PPC_SMALL_PAGE_SIZE;
        begin = address & ~(pageSize - 1);

        // A size of zero decommits to the end of the reservation
        if (size != 0)
            end = uint32_t(std::min<uint64_t>((uint64_t(address) + size + pageSize - 1) & ~uint64_t(pageSize - 1), end));
    }

    UpdatePages<false>(begin, end);

    address = begin;
    size = end - begin;

    return STATUS_SUCCESS;
}

template <bool Commit>
void Memory::UpdatePages(uint32_t begin, uint32_t end, bool zero)
{
    std::lock_guard lock(pageMutex);

    // Only pages that weren't already committed are zeroed, as on hardware
    for (uint32_t page = (begin - PPC_VIRTUAL_MEMORY_BEGIN) / PPC_SMALL_PAGE_SIZE; page < (end - PPC_VIRTUAL_MEMORY_BEGIN) / PPC_SMALL_PAGE_SIZE; page++)
    {
        if (committedPages[page] == Commit)
            continue;

        committedPages[page] = Commit;
        committedPageCount += Commit ? 1 : -1;

        if (Commit && zero)
            memset(Translate(PPC_VIRTUAL_MEMORY_BEGIN + page * PPC_SMALL_PAGE_SIZE), 0, PPC_SMALL_PAGE_SIZE);
    }
}

void* MmGetHostAddress(uint32_t ptr)
{
    return g_memory.Translate(ptr);
}
