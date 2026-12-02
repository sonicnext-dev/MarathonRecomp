#pragma once

//  (C) Copyright Greg Colvin and Beman Dawes 1998, 1999.
//  Copyright (c) 2001, 2002 Peter Dimov
//
//  Distributed under the Boost Software License, Version 1.0. (See
//  accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)
//
//  http://www.boost.org/libs/smart_ptr/scoped_ptr.htm
//

#include <Marathon.inl>
#include <stdx/auto_ptr.h>

#include <boost/checked_delete.hpp>

namespace boost
{

//  scoped_ptr mimics a built-in pointer except that it guarantees deletion
//  of the object pointed to, either on destruction of the scoped_ptr or via
//  an explicit reset(). scoped_ptr is a simple solution for simple needs;
//  use shared_ptr or std::auto_ptr if your needs are more complex.

template <class T, bool noinit = false>
class scoped_ptr
{
private:
    xpointer<T> ptr;

    typedef scoped_ptr<T> this_type;

    T* alloc()
    {
        return ptr = reinterpret_cast<T*>(g_userHeap.AllocPhysical(sizeof(T), alignof(T)));
    }

public:
    typedef T element_type;

    explicit scoped_ptr(T* p = 0) noexcept : ptr(p)
    {
        if (p)
            return;

        alloc();

        if (!noinit)
            *ptr = T();
    }

    scoped_ptr(T&& v)
    {
        alloc();

        *ptr = v;
    }

    template <typename... Args>
    scoped_ptr(Args&&... args)
    {
        alloc();

        new (ptr.get()) T(std::forward<Args>(args)...);
    }

    explicit scoped_ptr(stdx::auto_ptr<T> p) noexcept : ptr(p.release()) {}

    ~scoped_ptr() noexcept
    {
        boost::checked_delete(ptr.get());
    }

    void reset(T* p = 0) noexcept
    {
        this_type(p).swap(*this);
    }

    T& operator*() const noexcept
    {
        return *ptr;
    }

    T* operator->() const noexcept
    {
        return ptr;
    }

    T* get() const noexcept
    {
        return ptr;
    }

    // implicit conversion to "bool"
    operator T*() const noexcept
    {
        return ptr == 0 ? 0 : this_type::ptr.get();
    }

    bool operator!() const noexcept
    {
        return ptr == 0;
    }

    void swap(scoped_ptr& b) noexcept
    {
        T* tmp = b.ptr;
        b.ptr = ptr;
        ptr = tmp;
    }
};

template<class T>
inline void swap(scoped_ptr<T>& a, scoped_ptr<T>& b) noexcept
{
    a.swap(b);
}

// get_pointer(p) is a generic way to say p.get()
template<class T>
inline T* get_pointer(scoped_ptr<T> const& p)
{
    return p.get();
}

MARATHON_ASSERT_SIZEOF(scoped_ptr<int>, 0x04);

} // namespace boost
