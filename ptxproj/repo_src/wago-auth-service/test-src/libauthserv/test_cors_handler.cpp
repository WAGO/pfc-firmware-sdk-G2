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
///  \brief    Tests for CORS handler functions.
///
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "http/cors_handler.hpp"
#include "wago/authserv/http/http_method.hpp"
#include "wago/authserv/http/http_status_code.hpp"
#include "mocks/mock_request.hpp"

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <string>
#include <vector>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using namespace wago::authserv;
using namespace wago::authserv::http;
using namespace wago::authserv::http::cors_handler;
using ::testing::AnyNumber;
using ::testing::Return;
using ::testing::_;
using ::testing::InSequence;

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------

// ---------------------------------------------------------------------------
// get_allow_header
// ---------------------------------------------------------------------------

TEST(cors_handler, get_header_empty_vector_returns_empty_string)
{
    std::vector<http_method> const methods;
    EXPECT_EQ("", get_allow_header(methods));
}

TEST(cors_handler, get_header_single_method_returns_method_name)
{
    std::vector<http_method> const methods = { http_method::get };
    EXPECT_EQ("GET", get_allow_header(methods));
}

TEST(cors_handler, get_header_methods_returns_comma_separated)
{
    std::vector<http_method> const methods = { http_method::get, http_method::post, http_method::options };
    EXPECT_EQ("GET, POST, OPTIONS", get_allow_header(methods));
}

// ---------------------------------------------------------------------------
// add_cors_response_headers
// ---------------------------------------------------------------------------

TEST(cors_handler, add_headers_no_origin_header_adds_no_response_headers)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::get, http_method::post, http_method::options };

    EXPECT_CALL(request, get_http_header("Origin"))
        .WillOnce(Return(""));
    EXPECT_CALL(request, add_response_header(_, _))
        .Times(0);

    add_cors_response_headers(request, methods, "", "");
}

TEST(cors_handler, add_headers_with_origin_header_sets_all_cors_headers)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::get, http_method::post, http_method::options };
    std::string const origin = "https://example.com";

    EXPECT_CALL(request, get_http_header("Origin"))
        .WillOnce(Return(origin));
    EXPECT_CALL(request, add_response_header("Vary", "Origin")).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Origin", origin)).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Max-Age", "86400")).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Credentials", "true")).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Methods", "GET, POST, OPTIONS")).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Headers", std::string(""))).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Expose-Headers", std::string(""))).Times(1);

    add_cors_response_headers(request, methods, "", "");
}

TEST(cors_handler, add_headers_origin_is_reflected_back)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::post, http_method::options };
    std::string const origin = "https://trusted.example.org";

    EXPECT_CALL(request, get_http_header("Origin"))
        .WillOnce(Return(origin));
    EXPECT_CALL(request, add_response_header(_, _)).Times(AnyNumber());
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Origin", origin)).Times(1);

    add_cors_response_headers(request, methods, "", "");
}

TEST(cors_handler, add_headers_allowed_and_exposed_headers_forwarded)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::post };
    std::string const origin = "https://example.com";
    char const allowed_headers[] = "Content-Type, Authorization";
    char const exposed_headers[] = "X-Custom-Header";

    EXPECT_CALL(request, get_http_header("Origin"))
        .WillOnce(Return(origin));
    EXPECT_CALL(request, add_response_header(_, _)).Times(AnyNumber());
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Headers", std::string(allowed_headers))).Times(1);
    EXPECT_CALL(request, add_response_header("Access-Control-Expose-Headers", std::string(exposed_headers))).Times(1);

    add_cors_response_headers(request, methods, allowed_headers, exposed_headers);
}

TEST(cors_handler, add_headers_allow_methods_header_matches_get_allow_header)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::get, http_method::post, http_method::options };
    std::string const origin = "https://example.com";
    std::string const expected_methods = get_allow_header(methods);

    EXPECT_CALL(request, get_http_header("Origin"))
        .WillOnce(Return(origin));
    EXPECT_CALL(request, add_response_header(_, _)).Times(AnyNumber());
    EXPECT_CALL(request, add_response_header("Access-Control-Allow-Methods", expected_methods)).Times(1);

    add_cors_response_headers(request, methods, "", "");
}

// ---------------------------------------------------------------------------
// get_options_response
// ---------------------------------------------------------------------------

TEST(cors_handler, get_response_returns_no_content_status_code)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::get, http_method::post, http_method::options };

    EXPECT_CALL(request, add_response_header("Allow", "GET, POST, OPTIONS")).Times(1);

    auto response = get_options_response(request, methods);

    ASSERT_NE(nullptr, response);
    EXPECT_EQ(http_status_code::no_content, response->get_status_code());
}

TEST(cors_handler, get_response_sets_allow_header_with_all_allowed_methods)
{
    mock_request request;
    std::vector<http_method> const methods = { http_method::post, http_method::options };

    EXPECT_CALL(request, add_response_header("Allow", "POST, OPTIONS")).Times(1);

    get_options_response(request, methods);
}

//---- End of source file ------------------------------------------------------
