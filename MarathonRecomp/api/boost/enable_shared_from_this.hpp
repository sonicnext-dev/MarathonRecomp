#pragma once

//
//  enable_shared_from_this.hpp
//
//  Copyright (c) 2002 Peter Dimov
//
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
//  http://www.boost.org/libs/smart_ptr/enable_shared_from_this.html
//

#include <boost/weak_ptr.hpp>
#include <boost/shared_ptr.hpp>

namespace boost
{

template<class T>
class enable_shared_from_this
{
protected:
    enable_shared_from_this() {}

    enable_shared_from_this(enable_shared_from_this const&) {}

    enable_shared_from_this& operator=(enable_shared_from_this const&)
    {
        return *this;
    }

    ~enable_shared_from_this() {}

public:
    shared_ptr<T> shared_from_this()
    {
        shared_ptr<T> p(_internal_weak_this);
        return p;
    }

    shared_ptr<T const> shared_from_this() const
    {
        shared_ptr<T const> p(_internal_weak_this);
        return p;
    }

    typedef T _internal_element_type;

    mutable weak_ptr<_internal_element_type> _internal_weak_this;
};

} // namespace boost
