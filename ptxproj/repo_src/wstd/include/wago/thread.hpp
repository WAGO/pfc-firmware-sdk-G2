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
///  \brief    Thread auxiliary functionalities (multithreading).
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_THREAD_HPP
#define WAGO_THREAD_HPP


//
// This file is strongly depending on the underlying system and threading framework.
// Current implementation supports only pthread-based threading.
// If another platform should be supported proper platform detection must be added.
//


#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <pthread.h>

#include <cassert>
#include <stdexcept>
#include <string>
#include <system_error>
#include <thread>


namespace wago {


///
/// Sets a name of a thread.
/// Attempts to set a thread name on a handle not representing a thread results in undefined behaviour,
/// even process termination.
/// @code
/// std::thread a_thread([] { do_something(); });
/// 
/// wago::set_thread_name(a_thread.native_handle(), "new thread name");
/// @endcode
/// Please note that in case of unsupported platforms default implementation contains only
/// assert(false) statement.
/// @param thread_native_handle - handle of the thread of which name should be set.
/// @param name - new name for the thread.
/// @throw Throws in case of any errors.
///
template <typename T>
void set_thread_name(__attribute__((unused)) T thread_native_handle,
                     __attribute__((unused)) const std::string& name)
{
    // Default implementation is empty on purpose.
    assert(false);
}


///
/// Returns name of a thread.
/// Attempts to get a thread name of a handle not representing a thread results in undefined behaviour,
/// even process termination.
/// @code
/// std::thread a_thread([] { do_something(); });
/// 
/// std::string name = wago::get_thread_name(a_thread.native_handle());
/// @endcode
/// Please note that in case of unsupported platforms default implementation contains only
/// assert(false) statement and returns an empty string.
/// @param thread_native_handle - handle of the thread of which the name should be returned.
/// @return Name of a thread or an empty string if the operation is unsupported.
/// @throw Throws in case of any errors.
///
template <typename T>
std::string get_thread_name(__attribute__((unused)) T thread_native_handle)
{
    // Default implementation is empty on purpose.
    assert(false);
    return std::string();
}


// Specilization of set_thread_name for pthread framework.
template <>
void set_thread_name<pthread_t>(pthread_t thread_native_handle, const std::string& name)
{
    int err = pthread_setname_np(thread_native_handle, name.c_str());

    if (0 != err)
        throw std::system_error(std::error_code(err, std::generic_category()));
}


// Specilization of get_thread_name for pthread framework.
template <>
std::string get_thread_name<pthread_t>(pthread_t thread_native_handle)
{
    constexpr std::size_t max_name_len = 63;
    char name[max_name_len + 1];

    int err = pthread_getname_np(thread_native_handle, name, max_name_len);
    
    if (0 != err)
        throw std::system_error(std::error_code(err, std::generic_category()));

    name[max_name_len] = '\0';
    return name;
}


///
/// Sets a name of a thread.
/// Attempts to set a thread name on an object not representing a thread results in undefined behaviour,
/// even process termination.
/// @code
/// std::thread a_thread([] { do_something(); });
/// 
/// wago::set_thread_name(a_thread, "new thread name");
/// @endcode
/// Please note that in case of unsupported platforms default implementation contains only
/// assert(false) statement.
/// @param thread - active thread object of which name should be set.
/// @param name - name for the thread.
/// @throw Throws in case of any errors.
///
inline void set_thread_name(std::thread& thread, const std::string& name)
{
    set_thread_name(thread.native_handle(), name);
}


///
/// Returns name of a thread.
/// Attempts to get a thread name of an object not representing a thread results in undefined behaviour,
/// even process termination.
/// @code
/// std::thread a_thread([] { do_something(); });
/// 
/// std::string name = wago::get_thread_name(a_thread);
/// @endcode
/// Please note that in case of unsupported platforms default implementation contains only
/// assert(false) statement and returns an empty string.
/// @param thread - active thread object of which name should be returned.
/// @return Name of a thread or an empty string if the operation is unsupported.
/// @throw Throws in case of any errors.
///
inline std::string get_thread_name(std::thread& thread)
{
    return get_thread_name(thread.native_handle());
}


} // namespace wago


#endif // WAGO_THREAD_HPP
