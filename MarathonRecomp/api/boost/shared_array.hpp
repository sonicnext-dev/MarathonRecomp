#pragma once

//
//  shared_array.hpp
//
//  (C) Copyright Greg Colvin and Beman Dawes 1998, 1999.
//  Copyright (c) 2001, 2002 Peter Dimov
//
//  Distributed under the Boost Software License, Version 1.0. (See
//  accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)
//
//  See http://www.boost.org/libs/smart_ptr/shared_array.htm for documentation.
//

#include <Marathon.inl>

#include <boost/checked_delete.hpp>

#include <boost/detail/shared_count.hpp>

#include <algorithm>          // for std::swap
#include <functional>         // for std::less

namespace boost
{

//
//  shared_array
//
//  shared_array extends shared_ptr to arrays.
//  The array pointed to is deleted when the last shared_array pointing to it
//  is destroyed or reset.
//

template <class T>
class shared_array
{
private:
    typedef checked_array_deleter<T> deleter;
    typedef shared_array<T> this_type;

public:
    typedef T element_type;

    explicit shared_array(T* p = 0) : px(p), pn(p, deleter()) {}

    shared_array(T* p, uint32_t vftable) : px(p), pn(p, deleter())
    {
        _internal_set_vftable(vftable);
    }

    //
    // Requirements: D's copy constructor must not throw
    //
    // shared_array will release p by calling d(p)
    //
    template <class D>
    shared_array(T* p, D d) : px(p), pn(p, d) {}

    //  generated copy constructor, assignment, destructor are fine

    void reset(T* p = 0)
    {
        this_type(p).swap(*this);
    }

    void reset(T* p, uint32_t vftable)
    {
        this_type(p, vftable).swap(*this);
    }

    template <class D>
    void reset(T* p, D d)
    {
        this_type(p, d).swap(*this);
    }

    T& operator[](int i) const noexcept
    {
        return px[i];
    }

    T* get() const noexcept
    {
        return px;
    }

    // implicit conversion to "bool"
    operator T*() const noexcept
    {
        return px == 0 ? 0 : this_type::px.get();
    }

    bool operator!() const noexcept
    {
        return px == 0;
    }

    bool unique() const noexcept
    {
        return pn.unique();
    }

    uint32_t use_count() const noexcept
    {
        return pn.use_count();
    }

    void swap(shared_array<T>& other) noexcept
    {
        std::swap(px, other.px);
        pn.swap(other.pn);
    }

    void _internal_set_vftable(uint32_t vftable)
    {
        pn._internal_set_vftable(vftable);
    }

private:
    xpointer<T> px;               // contained pointer
    detail::shared_count pn;      // reference counter
};

template<class T>
inline bool operator==(shared_array<T> const& a, shared_array<T> const& b) noexcept
{
    return a.get() == b.get();
}

template<class T>
inline bool operator!=(shared_array<T> const& a, shared_array<T> const& b) noexcept
{
    return a.get() != b.get();
}

template<class T>
inline bool operator<(shared_array<T> const& a, shared_array<T> const& b) noexcept
{
    return std::less<xpointer<T>>()(a.get(), b.get());
}

template<class T>
void swap(shared_array<T>& a, shared_array<T>& b) noexcept
{
    a.swap(b);
}

MARATHON_ASSERT_SIZEOF(shared_array<int>, 0x08);

} // namespace boost
