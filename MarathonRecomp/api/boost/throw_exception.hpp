#pragma once

//
//  boost/throw_exception.hpp
//
//  Copyright (c) 2002 Peter Dimov and Multi Media Ltd.
//
// Distributed under the Boost Software License, Version 1.0. (See
// accompanying file LICENSE_1_0.txt or copy at
// http://www.boost.org/LICENSE_1_0.txt)
//
//  http://www.boost.org/libs/utility/throw_exception.html
//

namespace boost
{

template<class E>
inline void throw_exception(E const& e)
{
    // '06 uses BOOST_NO_EXCEPTIONS and does not
    // provide an implementation for this function.
}

} // namespace boost
