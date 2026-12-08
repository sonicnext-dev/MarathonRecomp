#pragma once

#include <Marathon.inl>
#include <stdx/yvals.h>

_STDX_BEGIN

template<class _Ty>
struct _Allocator_base
{
    typedef _Ty value_type;
};

template<class _Ty>
struct _Allocator_base<const _Ty>
{
    typedef _Ty value_type;
};

// TODO: set this up for guest heap.
template<class _Ty>
class allocator : public _Allocator_base<_Ty>
{
public:
    template<class _Other>
    struct rebind
    {
        typedef allocator<_Other> other;
    };
};

_STDX_END
