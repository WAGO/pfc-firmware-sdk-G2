//------------------------------------------------------------------------------
// Copyright (c) 2025 WAGO GmbH & Co. KG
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
///  \brief    Header for log handling in test.
///
///  \author   MWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef TEST_INC_LOG_HPP_
#define TEST_INC_LOG_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include <wc/log.h>
#include <gmock/gmock-matchers.h>

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------
namespace wago {
namespace authtest {

// set minimum loglevel to fail when unexpected messages occure
void fail_on_unexpected_log(log_level_t const &min_severity_level);

// Call to push one log level expectation to the global "wc_log_output" function.
void add_expected_log(log_level_t const &log_level, testing::Matcher<std::string> const &message_matcher);

// Call to verify that all expected calls to wc_log_output have been happening.
void expect_all_log_done();

} // Namespace authtest
} // Namespace wago

#endif // TEST_INC_LOG_HPP_
//---- End of source file ------------------------------------------------------
