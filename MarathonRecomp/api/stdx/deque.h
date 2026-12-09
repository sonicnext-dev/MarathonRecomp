#pragma once

#include <Marathon.inl>
#include <stdx/yvals.h>

_STDX_BEGIN

template <typename T>
class deque
{
private:
    be<uint32_t> _Myproxy;
    xpointer<xpointer<T>> _Map;
    be<uint32_t> _Mapsize;
    be<uint32_t> _Myoff;
    be<uint32_t> _Mysize;
};

_STDX_END
