//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Cancellable scope guard.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_SCOPE_GUARD_HPP
#define WAGO_SCOPE_GUARD_HPP


#include <concepts>
#include <utility>


namespace wago {


///
/// Cancellable scope guard.
/// A guard should be initialized with a lambda object which will be executed on guard object
/// destruction. Please note that this might happen due to guard object getting out of scope or due
/// to an exception being thrown.
/// @code
/// {
///     // Declaration of guard:
///     wago::scope_guard g([&] { do_necessary_action(); });
/// 
///     // Protected code...
/// 
///     g.dismiss(); // Optional.
/// } // End of scope. Guard lambda is executed unless dismissed.
/// @endcode
/// Please note that it is strongly recommended for guard lambdas to not throw exceptions and to be
/// marked as 'noexcept'. In worst-case scenario, if an exception is thrown, an entire application
/// may get terminated. Using 'noexcept' allows also for better code optimization.
/// @code
///     wago::scope_guard g([&]() noexcept { non_throwing_action(); });
/// @endcode
///
template <std::invocable T>
class scope_guard
{
public:
    inline scope_guard(T&& g)
        : guard_function(std::forward<T>(g)) {}

    scope_guard(const scope_guard&) = delete;
    scope_guard(scope_guard&&) = delete;
    scope_guard& operator=(const scope_guard&) = delete;
    scope_guard& operator=(scope_guard&&) = delete;

    inline ~scope_guard()
        { if (execute) guard_function(); }

    ///
    /// Dismisses the guard.
    /// Once the function is called the guard is deemed cancelled and guard function will not be
    /// called on the guard's destruction.
    ///
    inline void dismiss() noexcept
        { execute = false; }

private:
    T guard_function;
    bool execute = true;
};


} // namespace wago


#endif // WAGO_SCOPE_GUARD_HPP
