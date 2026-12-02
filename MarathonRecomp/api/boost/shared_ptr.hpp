#pragma once

//
//  shared_ptr.hpp
//
//  (C) Copyright Greg Colvin and Beman Dawes 1998, 1999.
//  Copyright (c) 2001, 2002, 2003 Peter Dimov
//
//  Distributed under the Boost Software License, Version 1.0. (See
//  accompanying file LICENSE_1_0.txt or copy at
//  http://www.boost.org/LICENSE_1_0.txt)
//
//  See http://www.boost.org/libs/smart_ptr/shared_ptr.htm for documentation.
//

#include <Marathon.inl>

#include <boost/checked_delete.hpp>
#include <boost/throw_exception.hpp>
#include <boost/detail/shared_count.hpp>

#include <algorithm>            // for std::swap
#include <typeinfo>             // for std::bad_cast
#include <iosfwd>               // for std::basic_ostream

namespace boost
{
    
template<class T>
class weak_ptr;

template<class T>
class enable_shared_from_this;

namespace detail
{
    
struct static_cast_tag {};
struct const_cast_tag {};
struct dynamic_cast_tag {};
struct polymorphic_cast_tag {};

template<class T>
struct shared_ptr_traits
{
    typedef T& reference;
};

template<>
struct shared_ptr_traits<void>
{
    typedef void reference;
};

template<>
struct shared_ptr_traits<void const>
{
    typedef void reference;
};

template<>
struct shared_ptr_traits<void volatile>
{
    typedef void reference;
};

template<>
struct shared_ptr_traits<void const volatile>
{
    typedef void reference;
};

// enable_shared_from_this support

template<class T, class Y>
void sp_enable_shared_from_this(shared_count const& pn, boost::enable_shared_from_this<T> const* pe, Y const* px)
{
    if (pe != 0)
        pe->_internal_weak_this._internal_assign(const_cast<Y*>(px), pn);
}

inline void sp_enable_shared_from_this(shared_count const& /*pn*/, ...) {}

} // namespace detail

//
//  shared_ptr
//
//  An enhanced relative of scoped_ptr with reference counted copy semantics.
//  The object pointed to is deleted when the last shared_ptr pointing to it
//  is destroyed or reset.
//

template <class T>
class shared_ptr
{
private:
    typedef shared_ptr<T> this_type;

public:
    typedef T element_type;
    typedef T value_type;
    typedef T* pointer;
    typedef typename detail::shared_ptr_traits<T>::reference reference;

    shared_ptr() noexcept : px(0), pn() {}

    template <class Y>
    explicit shared_ptr(Y* p) : px(p), pn(p, checked_deleter<Y>()) // Y must be complete
    {
        detail::sp_enable_shared_from_this(pn, p, p);
    }

    shared_ptr(T* p, uint32_t vftable) : px(p), pn(p, checked_deleter<T>())
    {
        _internal_set_vftable(vftable);
    }

    //
    // Requirements: D's copy constructor must not throw
    //
    // shared_ptr will release p by calling d(p)
    //
    template<class Y, class D>
    shared_ptr(Y* p, D d) : px(p), pn(p, d)
    {
        detail::sp_enable_shared_from_this(pn, p, p);
    }

    // generated copy constructor, assignment, destructor are fine...

    template <class Y>
    explicit shared_ptr(weak_ptr<Y> const& r) : pn(r.pn)
    {
        // it is now safe to copy r.px, as pn(r.pn) did not throw
        px = r.px;
    }

    template <class Y>
    shared_ptr(shared_ptr<Y> const& r) noexcept : px(r.px), pn(r.pn) {}

    template <class Y>
    shared_ptr(shared_ptr<Y> const& r, detail::static_cast_tag) : px(static_cast<element_type*>(r.px)), pn(r.pn) {}

    template <class Y>
    shared_ptr(shared_ptr<Y> const& r, detail::const_cast_tag) : px(const_cast<element_type*>(r.px)), pn(r.pn) {}

    template <class Y>
    shared_ptr(shared_ptr<Y> const& r, detail::dynamic_cast_tag) : px(dynamic_cast<element_type*>(r.px)), pn(r.pn)
    {
        // need to allocate new counter -- the cast failed
        if (px == 0)
            pn = detail::shared_count();
    }

    template <class Y>
    shared_ptr(shared_ptr<Y> const& r, detail::polymorphic_cast_tag) : px(dynamic_cast<element_type*>(r.px)), pn(r.pn)
    {
        if (px == 0)
            boost::throw_exception(std::bad_cast());
    }

    void reset() noexcept
    {
        this_type().swap(*this);
    }

    template <class Y>
    void reset(Y* p) // Y must be complete
    {
        this_type(p).swap(*this);
    }

    void reset(T* p, uint32_t vftable)
    {
        this_type(p, vftable).swap(*this);
    }

    template <class Y, class D>
    void reset(Y* p, D d)
    {
        this_type(p, d).swap(*this);
    }

    reference operator*() const noexcept
    {
        return *px;
    }

    T* operator->() const noexcept
    {
        return px;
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

    // operator! is redundant, but some compilers need it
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

    void swap(shared_ptr<T>& other) noexcept
    {
        std::swap(px, other.px);
        pn.swap(other.pn);
    }

    template<class Y>
    bool _internal_less(shared_ptr<Y> const& rhs) const
    {
        return pn < rhs.pn;
    }

    void _internal_set_vftable(uint32_t vftable)
    {
        pn._internal_set_vftable(vftable);
    }

private:
    template<class Y>
    friend class shared_ptr;

    template<class Y>
    friend class weak_ptr;

    xpointer<T> px;               // contained pointer
    detail::shared_count pn;      // reference counter
};

template<class T, class U>
inline bool operator==(shared_ptr<T> const& a, shared_ptr<U> const& b)
{
    return a.get() == b.get();
}

template<class T, class U>
inline bool operator!=(shared_ptr<T> const& a, shared_ptr<U> const& b)
{
    return a.get() != b.get();
}

template<class T, class U>
inline bool operator<(shared_ptr<T> const& a, shared_ptr<U> const& b)
{
    return a._internal_less(b);
}

template<class T>
inline void swap(shared_ptr<T>& a, shared_ptr<T>& b)
{
    a.swap(b);
}

template<class T, class U>
shared_ptr<T> static_pointer_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::static_cast_tag());
}

template<class T, class U>
shared_ptr<T> const_pointer_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::const_cast_tag());
}

template<class T, class U>
shared_ptr<T> dynamic_pointer_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::dynamic_cast_tag());
}

// shared_*_cast names are deprecated. Use *_pointer_cast instead.

template<class T, class U>
shared_ptr<T> shared_static_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::static_cast_tag());
}

template<class T, class U>
shared_ptr<T> shared_dynamic_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::dynamic_cast_tag());
}

template<class T, class U>
shared_ptr<T> shared_polymorphic_cast(shared_ptr<U> const& r)
{
    return shared_ptr<T>(r, detail::polymorphic_cast_tag());
}

template<class T, class U>
shared_ptr<T> shared_polymorphic_downcast(shared_ptr<U> const& r)
{
    return shared_static_cast<T>(r);
}

// get_pointer() enables boost::mem_fn to recognize shared_ptr
template<class T>
inline T* get_pointer(shared_ptr<T> const& p)
{
    return p.get();
}

// operator<<
template<class E, class T, class Y>
std::basic_ostream<E, T>& operator<<(std::basic_ostream<E, T>& os, shared_ptr<Y> const& p)
{
    os << p.get();
    return os;
}

MARATHON_ASSERT_SIZEOF(shared_ptr<void>, 0x08);

} // namespace boost
