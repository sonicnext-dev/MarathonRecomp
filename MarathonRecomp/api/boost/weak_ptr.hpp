#pragma once

//
//  weak_ptr.hpp
//
//  Copyright (c) 2001, 2002, 2003 Peter Dimov
//
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
//  See http://www.boost.org/libs/smart_ptr/weak_ptr.htm for documentation.
//

#include <Marathon.inl>

#include <boost/shared_ptr.hpp>

namespace boost
{

template <class T>
class weak_ptr
{
private:
    typedef weak_ptr<T> this_type;

public:
    typedef T element_type;

    weak_ptr() noexcept : px(0), pn() {}

    //  generated copy constructor, assignment, destructor are fine

    //
    //  The "obvious" converting constructor implementation:
    //
    //  template<class Y>
    //  weak_ptr(weak_ptr<Y> const & r): px(r.px), pn(r.pn) // never throws
    //  {
    //  }
    //
    //  has a serious problem.
    //
    //  r.px may already have been invalidated. The px(r.px)
    //  conversion may require access to *r.px (virtual inheritance).
    //
    //  It is not possible to avoid spurious access violations since
    //  in multithreaded programs r.px may be invalidated at any point.
    //

    template <class Y>
    weak_ptr(weak_ptr<Y> const& r) noexcept : pn(r.pn)
    {
        px = r.lock().get();
    }

    template <class Y>
    weak_ptr(shared_ptr<Y> const& r) noexcept : px(r.px), pn(r.pn) {}

    shared_ptr<T> lock() const noexcept
    {
        // optimization: avoid try/catch overhead when single threaded
        return expired() ? shared_ptr<element_type>() : shared_ptr<element_type>(*this);
    }

    uint32_t use_count() const noexcept
    {
        return pn.use_count();
    }

    bool expired() const noexcept
    {
        return pn.use_count() == 0;
    }

    void reset() noexcept
    {
        this_type().swap(*this);
    }

    void swap(this_type& other) noexcept
    {
        std::swap(px, other.px);
        pn.swap(other.pn);
    }

    void _internal_assign(T* px2, detail::shared_count const& pn2)
    {
        px = px2;
        pn = pn2;
    }

    template<class Y>
    bool _internal_less(weak_ptr<Y> const& rhs) const
    {
        return pn < rhs.pn;
    }

private:
    template<class Y>
    friend class weak_ptr;

    template<class Y>
    friend class shared_ptr;

    xpointer<T> px;             // contained pointer
    detail::weak_count pn;      // reference counter
};

template<class T, class U>
inline bool operator<(weak_ptr<T> const& a, weak_ptr<U> const& b)
{
    return a._internal_less(b);
}

template<class T>
void swap(weak_ptr<T>& a, weak_ptr<T>& b)
{
    a.swap(b);
}

// deprecated, provided for backward compatibility
template<class T>
shared_ptr<T> make_shared(weak_ptr<T> const& r)
{
    return r.lock();
}

MARATHON_ASSERT_SIZEOF(weak_ptr<void>, 0x08);

} // namespace boost
