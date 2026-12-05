#pragma once

#include <Marathon.inl>
#include <Acroarts/kine/SpkHeapStatus.h>
#include <Acroarts/kine/SpkTypes.h>

class SpkHeap
{
public:
    struct Vftable
    {
        be<uint32_t> fpDtor;
        be<uint32_t> fpAlloc;
        be<uint32_t> fpFree;
        be<uint32_t> fpGetStatus;
        be<uint32_t> fpGetSize;
        be<uint32_t> fpGetAlign;
        be<uint32_t> fpCheckConsistency;
        be<uint32_t> fpFindFirstFreeBlock;
        be<uint32_t> fpFindFirstUseBlock;
        be<uint32_t> fpGetTop;
        be<uint32_t> fpCollectGarbage;
    };

    xpointer<Vftable> _vptr_SpkHeap;
    xpointer<void> _pTop;
    be<uint32_t> _FillMode;
    be<uint32_t> _spk_fill_random_seed;
    uint8_t _spk_fill_pattern;
    uint8_t _spk_fill_random_mask;

    void* Alloc(uint32_t size, SpAddr from)
    {
        return GuestToHostFunction<void*>(_vptr_SpkHeap->fpAlloc, this, size, from);
    }

    void Free(void* ptr, SpAddr from)
    {
        GuestToHostFunction<void>(_vptr_SpkHeap->fpFree, this, ptr, from);
    }

    void GetStatus(SpkHeapStatus* stat, SpAddr from)
    {
        auto result = guest_stack_var<SpkHeapStatus>();

        GuestToHostFunction<void>(_vptr_SpkHeap->fpGetStatus, this, result.get(), from);

        *stat = *result.get();
    }

    uint32_t GetSize(SpAddr from)
    {
        return GuestToHostFunction<uint32_t>(_vptr_SpkHeap->fpGetSize, this, from);
    }

    uint32_t GetAlign(SpAddr from)
    {
        return GuestToHostFunction<uint32_t>(_vptr_SpkHeap->fpGetAlign, this, from);
    }

    SpBool CheckConsistency(SpAddr from)
    {
        return GuestToHostFunction<SpBool>(_vptr_SpkHeap->fpCheckConsistency, this, from);
    }

    void* FindFirstFreeBlock(SpAddr from)
    {
        return GuestToHostFunction<void*>(_vptr_SpkHeap->fpFindFirstFreeBlock, this, from);
    }

    void* FindFirstUseBlock(SpAddr from)
    {
        return GuestToHostFunction<void*>(_vptr_SpkHeap->fpFindFirstUseBlock, this, from);
    }

    void* GetTop()
    {
        return GuestToHostFunction<void*>(_vptr_SpkHeap->fpGetTop, this);
    }
};

MARATHON_ASSERT_OFFSETOF(SpkHeap, _vptr_SpkHeap, 0x00);
MARATHON_ASSERT_OFFSETOF(SpkHeap, _pTop, 0x04);
MARATHON_ASSERT_OFFSETOF(SpkHeap, _FillMode, 0x08);
MARATHON_ASSERT_OFFSETOF(SpkHeap, _spk_fill_random_seed, 0x0C);
MARATHON_ASSERT_OFFSETOF(SpkHeap, _spk_fill_pattern, 0x10);
MARATHON_ASSERT_OFFSETOF(SpkHeap, _spk_fill_random_mask, 0x11);
MARATHON_ASSERT_SIZEOF(SpkHeap, 0x14);
