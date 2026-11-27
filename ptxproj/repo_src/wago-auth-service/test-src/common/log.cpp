//------------------------------------------------------------------------------
// Copyright (c) 2023-2025 WAGO GmbH & Co. KG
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
///  \brief    wc/log function definitions for unit tests to make linker happy.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include <wc/log.h>
#include <wc/structuring.h>
#include <gtest/gtest.h>
#include <deque>
#include <gmock/gmock-matchers.h>

using ::testing::StringMatchResultListener;
using ::testing::Matcher;
using ::testing::Eq;

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------

namespace {
std::string to_string(log_level_t const log_level)
{
    switch(log_level)
    {
        case log_level::fatal: return "FATAL";
        case log_level::error: return "ERROR";
        case log_level::warning: return "WARN";
        case log_level::notice: return "NOTE";
        case log_level::info: return "INFO";
        case log_level::debug: return "DEBUG";
        default: return "UNKNOWN LOGLEVEL";
    }
}

struct log_expectation
{
    log_level_t                     level;
    ::testing::Matcher<std::string> message_matcher;

    log_expectation(log_level_t level, ::testing::Matcher<std::string> message_matcher)
    : level(level)
    , message_matcher(message_matcher)
    {}
};

log_level_t fail_on_unexpected_logs_of_level_or_more_severe = log_level::off;
std::deque<log_expectation> log_expectations;

template <typename T>
bool check_and_fail_if_severe_enough(log_level_t  const log_level, 
                                     T            const input,
                                     ::Matcher<T>       message_matcher)
{
    StringMatchResultListener listener;
    if(message_matcher.MatchAndExplain(input, &listener))
    {
        return true;
    }
    if(log_level <= fail_on_unexpected_logs_of_level_or_more_severe)
    {
        ADD_FAILURE() << "Got unexpected log of to high severity:\n" << listener.str();
    }
    return false;
}
}

namespace wago {
namespace authtest {

void fail_on_unexpected_log(log_level_t const &min_severity_level)
{
    fail_on_unexpected_logs_of_level_or_more_severe = min_severity_level;
}

void add_expected_log(log_level_t const &log_level, Matcher<std::string> const &message_matcher)
{
    log_expectations.emplace_back(log_level, message_matcher);
}

void expect_all_log_done()
{
    EXPECT_TRUE(log_expectations.empty()) << "Error source: Expected logs were not logged.";
    log_expectations.clear();
}
}
}

GNUC_ATTRIBUTE(weak) void wc_log_output(log_level_t  const log_level,
                                        char const * const message)
{
    if(check_and_fail_if_severe_enough(log_level, log_expectations.empty(), Matcher<bool>(Eq(false))))
    {
        log_expectation expectation = log_expectations.front();
        if(check_and_fail_if_severe_enough(log_level, log_level, Matcher<log_level_t>(Eq(expectation.level)))
            && check_and_fail_if_severe_enough(log_level, std::string(message), expectation.message_matcher)) 
        {
            log_expectations.pop_front();
        };
    }
}

GNUC_ATTRIBUTE(weak) log_level_t wc_get_log_level()
{
    return log_level_t::info;
}


//---- End of source file ------------------------------------------------------