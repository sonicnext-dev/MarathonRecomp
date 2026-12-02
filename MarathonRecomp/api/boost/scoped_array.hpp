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

#include <boost/checked_delete.hpp>

namespace boost
{

//  scoped_array extends scoped_ptr to arrays. Deletion of the array pointed to
//  is guaranteed, either on destruction of the scoped_array or via an explicit
//  reset(). Use shared_array or std::vector if your needs are more complex.

template <class T, bool noinit = false>
class scoped_array
{
private:
    xpointer<T> ptr;

    typedef scoped_array<T> this_type;

    T* alloc(uint32_t size)
    {
        return ptr = reinterpret_cast<T*>(g_userHeap.AllocPhysical(sizeof(T) * size, alignof(T)));
    }

public:
    typedef T element_type;

    explicit scoped_array(T* p = 0) noexcept : ptr(p) {}

    explicit scoped_array(uint32_t size) noexcept
    {
        alloc(size);

        if (!noinit)
        {
            for (uint32_t i = 0; i < size; i++)
                ptr[i] = T();
        }
    }

    ~scoped_array() noexcept
    {
        boost::checked_array_delete(ptr.get());
    }

    void reset(T* p = 0) noexcept
    {
        this_type(p).swap(*this);
    }

    T& operator[](int i) const noexcept
    {
        return ptr[i];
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

    void swap(scoped_array& b) noexcept
    {
        T* tmp = b.ptr;
        b.ptr = ptr;
        ptr = tmp;
    }
};

template<class T>
inline void swap(scoped_array<T>& a, scoped_array<T>& b) noexcept
{
    a.swap(b);
}

MARATHON_ASSERT_SIZEOF(scoped_array<int>, 0x04);

} // namespace boost
