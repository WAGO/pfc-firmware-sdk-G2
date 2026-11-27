//------------------------------------------------------------------------------
// Copyright (c) 2026 WAGO GmbH & Co. KG
//
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    GoogleTest ADL hooks for types in production code.
///
///  \author   FHa: WAGO GmbH & Co. KG
///
///  GoogleTest falls back to a raw-byte printer for value types when no
///  PrintTo/operator<< is visible. Reading the object's padding, unused SSO
///  buffer bytes or vtable pointer produces valgrind uninitialized-value
///  reports during parameterized test name generation.
///  This header defines the hooks so the raw-byte printer is never used.
///  Force-included via the CMake test target so every test TU sees the same
///  declarations (avoids weak-symbol ODR pitfalls of `UniversalPrinter<T>`).
//------------------------------------------------------------------------------

#ifndef TEST_INC_COMMON_GTEST_PRINT_HELPERS_HPP_
#define TEST_INC_COMMON_GTEST_PRINT_HELPERS_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/parameter_value.hpp"
#include "wago/wdx/responses.hpp"
#include "wago/wdx/requests.hpp"
#include "wda_ipc/ipc.hpp"

#include <ostream>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {

// --------------------------- parameter_value ---------------------------------

inline void PrintTo(parameter_value const &value, ::std::ostream *os)
{
    *os << value.to_string();
}

// -------------------------------- response -----------------------------------

// One overload per concrete type used in TestWithParam so overload resolution
// prefers these (exact match) over gtest's PrintTo<T> template. Each printer
// prints the fields relevant to its own type, and operator<< stays available
// for the class itself.
inline void PrintTo(response const &value, ::std::ostream *os)
{
    *os << "response{status=" << static_cast<int>(value.status)
        << ", message=\"" << value.message << "\"}";
}

inline void PrintTo(response_with_domain_specific_status_code const &value, ::std::ostream *os)
{
    *os << "response_with_domain_specific_status_code{status=" << static_cast<int>(value.status)
        << ", message=\"" << value.message << "\""
        << ", domain_specific_status_code=" << value.domain_specific_status_code << "}";
}

inline void PrintTo(response_with_value const &value, ::std::ostream *os)
{
    *os << "response_with_value{status=" << static_cast<int>(value.status)
        << ", message=\"" << value.message << "\""
        << ", domain_specific_status_code=" << value.domain_specific_status_code
        << ", value=";
    if (value.value)
    {
        *os << value.value->to_string();
    }
    else
    {
        *os << "nullptr";
    }
    *os << "}";
}

// -------------------------------- parameter filter -----------------------------------

inline void PrintTo(parameter_filter const& value, std::ostream* os)
{
    *os << "parameter_filter{" << wago::wda_ipc::to_ipc_string(value) << "}";
}

}
}

#endif // TEST_INC_COMMON_GTEST_PRINT_HELPERS_HPP_

//---- End of source file ------------------------------------------------------
