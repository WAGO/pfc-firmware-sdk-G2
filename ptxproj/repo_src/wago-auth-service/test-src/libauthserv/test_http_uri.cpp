//------------------------------------------------------------------------------
// Copyright (c) 2024-2026 WAGO GmbH & Co. KG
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
///  \brief    Test HTTP URI related functions
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/authserv/http/uri.hpp"
#include <wago/tsr.hpp>

#include <gtest/gtest.h>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using namespace wago::authserv::http;

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------


TEST(http_uri, construct_default_empty_uri)
{
    uri test_uri;

    EXPECT_EQ("", test_uri.get_path());
    EXPECT_EQ("", test_uri.get_query());
}

TEST(http_uri, construct_uri_complete)
{
    uri test_uri = "/test/path?test=query&parameters";

    EXPECT_EQ("/test/path",             test_uri.get_path());
    EXPECT_EQ("?test=query&parameters", test_uri.get_query());
}

TEST(http_uri, construct_uri_no_query)
{
    uri test_uri = "/test/path";

    EXPECT_EQ("/test/path",             test_uri.get_path());
    EXPECT_EQ("",                       test_uri.get_query());
}

TEST(http_uri, construct_uri_empty_query)
{
    uri test_uri = "/test/path?";

    EXPECT_EQ("/test/path",             test_uri.get_path());
    EXPECT_EQ("?",                      test_uri.get_query());
}

TEST(http_uri, construct_uri_no_path)
{
    uri test_uri = "?test=query&parameters";

    EXPECT_EQ("",                       test_uri.get_path());
    EXPECT_EQ("?test=query&parameters", test_uri.get_query());
}

TEST(http_uri, construct_uri_empty_path)
{
    uri test_uri = "/?test=query&parameters";

    EXPECT_EQ("/",                      test_uri.get_path());
    EXPECT_EQ("?test=query&parameters", test_uri.get_query());
}

TEST(http_uri, parse_query)
{
    auto parsed_query = uri::parse_query("test=query&parameters");
    EXPECT_EQ(2,       parsed_query.size());
    EXPECT_EQ("query", parsed_query.at("test"));
    EXPECT_EQ("",      parsed_query.at("parameters"));
}

TEST(http_uri, parse_query_with_questionmark)
{
    auto parsed_query = uri::parse_query("?test=query&parameters");
    EXPECT_EQ(2,       parsed_query.size());
    EXPECT_EQ("query", parsed_query.at("test"));
    EXPECT_EQ("",      parsed_query.at("parameters"));
}

TEST(http_uri, parse_query_empty)
{
    auto parsed_query = uri::parse_query("");
    EXPECT_EQ(0,       parsed_query.size());
}

TEST(http_uri, parse_query_value_keeps_encoding)
{
    wago::test::tsr::build_tsr("74ffe276-63de-40d9-9b2d-b16cb991ab6d")
        .set_objective("Tests that URL-encoded values in query parameters are preserved.")
        .set_description(
            "- Parse a query string containing URL-encoded characters\n"
            "- Verify that the encoded values are kept as-is and not decoded")
        .link_item("YBP-821")
        .apply(DISABLE_TSR_OUTPUT);

    auto parsed_query = uri::parse_query("test=%20query%3F%26&para%20meters");
    EXPECT_EQ(2,                parsed_query.size());
    EXPECT_EQ("%20query%3F%26", parsed_query.at("test"));
    EXPECT_EQ("",               parsed_query.at("para meters"));
}


//---- End of source file ------------------------------------------------------
