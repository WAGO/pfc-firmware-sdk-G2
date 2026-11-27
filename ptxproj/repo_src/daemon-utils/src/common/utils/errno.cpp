//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project daemon-utils.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Implementation of errno utils.
///
///  \author   PEn:  WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#include "errno.hpp"
#include <cstring>

namespace wago {
namespace utils {

// The function strerror_r has some quirks, which lead to this unusual approach.
//
// 1. Different return types depending on the environment (XSI vs. GNU)
// 2. GNU version may not fill the provided buffer, but return a static string
//    instead.
//
// We might want to switch to strerror_s (C11) in the future, but this is not
// yet supported, even in modern environments.
//
// References:
// - https://www.man7.org/linux/man-pages/man3/strerror.3.html
// - https://en.cppreference.com/w/c/string/byte/strerror

namespace 
{
    // GNU variant: returns pointer to the error string (may differ from buffer)
    inline std::string get_error_message(char* result, char*) { return result; }
    // XSI variant: returns int, error string is in message_buffer
    inline std::string get_error_message(int, char* buffer) { return buffer; }
}

std::string errno_to_string(int errno_num) noexcept
{
    char message_buffer[1024];
    return get_error_message(
        strerror_r(errno_num, message_buffer, sizeof(message_buffer)),
        message_buffer
    );
}

} // utils
} // wago
