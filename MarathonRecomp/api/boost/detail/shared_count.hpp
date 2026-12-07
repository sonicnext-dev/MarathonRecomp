#pragma once

//
//  detail/shared_count.hpp
//
//  Copyright (c) 2001, 2002, 2003 Peter Dimov and Multi Media Ltd.
//
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//

#include <Marathon.inl>
#include <stdx/auto_ptr.h>

#include <boost/checked_delete.hpp>
#include <boost/throw_exception.hpp>

#include <functional>       // std::less
#include <exception>        // std::exception
#include <new>              // std::bad_alloc

namespace boost
{

class bad_weak_ptr : public std::exception
{
public:
    virtual char const* what() const throw()
    {
        return "boost::bad_weak_ptr";
    }
};

namespace detail
{

class sp_counted_base : public MARATHON_GUEST_HEAP
{
public:
    sp_counted_base() : use_count_(1), weak_count_(1) {}

    void add_ref_copy()
    {
        ++use_count_;
    }

    void add_ref_lock()
    {
        if (use_count_ == 0)
            boost::throw_exception(boost::bad_weak_ptr());

        ++use_count_;
    }

    void release() noexcept
    {
        uint32_t new_use_count = --use_count_;

        if (new_use_count != 0)
            return;

        GuestToHostFunction<void>(vftable_->fp_dispose, this);
        weak_release();
    }

    void weak_add_ref() noexcept
    {
        ++weak_count_;
    }

    void weak_release() noexcept
    {
        uint32_t new_weak_count = --weak_count_;

        if (new_weak_count == 0)
            GuestToHostFunction<void>(vftable_->fp_destruct, this);
    }

    uint32_t use_count() const noexcept
    {
        return use_count_;
    }

    void _internal_set_vftable(uint32_t vftable)
    {
        vftable_.ptr = vftable;
    }

private:
    struct vftable
    {
        be<uint32_t> fp_dtor;
        be<uint32_t> fp_dispose;
        be<uint32_t> fp_destruct;
        be<uint32_t> fp_get_deleter;
    };

    xpointer<vftable> vftable_;
    be<uint32_t> use_count_;        // #shared
    be<uint32_t> weak_count_;       // #weak + (#shared != 0)
};

template <class P, class D>
class sp_counted_base_impl : public sp_counted_base
{
private:
    xpointer<std::remove_pointer_t<P>> ptr; // copy constructor must not throw
    D del;                                  // copy constructor must not throw

    typedef sp_counted_base_impl<P, D> this_type;

public:
    // pre: initial_use_count <= initial_weak_count, d(p) must not throw
    sp_counted_base_impl(P p, D d) : ptr(p), del(d) {}
};

class weak_count;

class shared_count
{
private:
    xpointer<sp_counted_base> pi_;

    friend class weak_count;

public:
    shared_count() noexcept : pi_(0) {}

    template <class P, class D>
    shared_count(P p, D d) : pi_(0)
    {
        pi_ = new sp_counted_base_impl<P, D>(p, d);

        if (pi_ == 0)
        {
            d(p); // delete p
            boost::throw_exception(std::bad_alloc());
        }
    }

    // auto_ptr<Y> is special cased to provide the strong guarantee
    template<class Y>
    explicit shared_count(stdx::auto_ptr<Y>& r) : pi_(new sp_counted_base_impl<Y*, checked_deleter<Y>>(r.get(), checked_deleter<Y>()))
    {
        r.release();
    }

    ~shared_count() noexcept
    {
        if (pi_ != 0)
            pi_->release();
    }

    shared_count(shared_count const& r) noexcept : pi_(r.pi_)
    {
        if (pi_ != 0)
            pi_->add_ref_copy();
    }

    explicit shared_count(weak_count const& r); // throws bad_weak_ptr when r.use_count() == 0

    shared_count& operator=(shared_count const& r) noexcept
    {
        sp_counted_base* tmp = r.pi_;

        if (tmp != pi_)
        {
            if (tmp != 0)
                tmp->add_ref_copy();

            if (pi_ != 0)
                pi_->release();

            pi_ = tmp;
        }

        return *this;
    }

    void swap(shared_count& r) noexcept
    {
        sp_counted_base* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }

    uint32_t use_count() const noexcept
    {
        return pi_ != 0 ? pi_->use_count() : 0;
    }

    bool unique() const noexcept
    {
        return use_count() == 1;
    }

    void _internal_set_vftable(uint32_t vftable)
    {
        assert(pi_ && "The reference counter is null and cannot have its vftable pointer reassigned.");

        if (pi_ != 0)
            pi_->_internal_set_vftable(vftable);
    }

    friend inline bool operator==(shared_count const& a, shared_count const& b)
    {
        return a.pi_ == b.pi_;
    }

    friend inline bool operator<(shared_count const& a, shared_count const& b)
    {
        return std::less<xpointer<sp_counted_base>>()(a.pi_, b.pi_);
    }
};

class weak_count
{
private:
    xpointer<sp_counted_base> pi_;

    friend class shared_count;

public:
    weak_count() noexcept : pi_(0) {}

    weak_count(shared_count const& r) noexcept : pi_(r.pi_)
    {
        if (pi_ != 0)
            pi_->weak_add_ref();
    }

    weak_count(weak_count const& r) noexcept : pi_(r.pi_)
    {
        if (pi_ != 0)
            pi_->weak_add_ref();
    }

    ~weak_count() noexcept
    {
        if (pi_ != 0)
            pi_->weak_release();
    }

    weak_count& operator=(shared_count const& r) noexcept
    {
        sp_counted_base* tmp = r.pi_;

        if (tmp != 0)
            tmp->weak_add_ref();

        if (pi_ != 0)
            pi_->weak_release();

        pi_ = tmp;

        return *this;
    }

    weak_count& operator=(weak_count const& r) noexcept
    {
        sp_counted_base* tmp = r.pi_;

        if (tmp != 0)
            tmp->weak_add_ref();

        if (pi_ != 0)
            pi_->weak_release();

        pi_ = tmp;

        return *this;
    }

    void swap(weak_count& r) noexcept
    {
        sp_counted_base* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }

    uint32_t use_count() const noexcept
    {
        return pi_ != 0 ? pi_->use_count() : 0;
    }

    friend inline bool operator==(weak_count const& a, weak_count const& b)
    {
        return a.pi_ == b.pi_;
    }

    friend inline bool operator<(weak_count const& a, weak_count const& b)
    {
        return std::less<xpointer<sp_counted_base>>()(a.pi_, b.pi_);
    }
};

inline shared_count::shared_count(weak_count const& r) : pi_(r.pi_)
{
    if (pi_ != 0)
    {
        pi_->add_ref_lock();
    }
    else
    {
        boost::throw_exception(boost::bad_weak_ptr());
    }
}

MARATHON_ASSERT_SIZEOF(sp_counted_base, 0x0C);
static_assert(sizeof(sp_counted_base_impl<void*, boost::checked_deleter<void>>) == 0x14);
MARATHON_ASSERT_SIZEOF(shared_count, 0x04);
MARATHON_ASSERT_SIZEOF(weak_count, 0x04);

} // namespace detail

} // namespace boost
