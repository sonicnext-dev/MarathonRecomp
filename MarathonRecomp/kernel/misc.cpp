#include "stdafx.h"
#include "function.h"
#include "xdm.h"
#include <os/logger.h>

static uint32_t QueryPerformanceCounterImpl(LARGE_INTEGER* lpPerformanceCount)
{
    lpPerformanceCount->QuadPart = ByteSwap(std::chrono::steady_clock::now().time_since_epoch().count());
    return TRUE;
}

static uint32_t QueryPerformanceFrequencyImpl(LARGE_INTEGER* lpFrequency)
{
    constexpr auto Frequency = std::chrono::steady_clock::period::den / std::chrono::steady_clock::period::num;
    lpFrequency->QuadPart = ByteSwap(Frequency);
    return TRUE;
}

static uint32_t GetTickCountImpl()
{
    return uint32_t(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());
}

static void OutputDebugStringAImpl(const char* str)
{
#if _DEBUG
    LOGF("{}", str);
#endif
}

#ifndef _WIN32
int memcpy_s(void* dest, size_t dest_size, const void* src, size_t count)
{
    if (dest == nullptr || src == nullptr)
        return EINVAL;

    if (dest_size < count)
        return ERANGE;

    memcpy(dest, src, count);

    return 0;
}
#endif

static void cexit()
{
    // gracefuln't
    std::_Exit(0);
}

GUEST_FUNCTION_HOOK(sub_826DF680, memcpy);
GUEST_FUNCTION_HOOK(sub_826DE940, memmove);
GUEST_FUNCTION_HOOK(sub_826DFD40, memset);
GUEST_FUNCTION_HOOK(sub_826DEA00, memcpy_s);
GUEST_FUNCTION_HOOK(sub_826E27B8, cexit);

GUEST_FUNCTION_HOOK(sub_826FCE58, QueryPerformanceCounterImpl);
GUEST_FUNCTION_HOOK(sub_826FC3C8, QueryPerformanceFrequencyImpl);
GUEST_FUNCTION_HOOK(sub_826FD790, GetTickCountImpl);
GUEST_FUNCTION_HOOK(sub_82537770, OutputDebugStringAImpl);
