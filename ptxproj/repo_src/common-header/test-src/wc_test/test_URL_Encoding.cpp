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
///  \brief    Test for URL encoding /decoding functions.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wc/url_encode.h"
#include "wc/std_includes.h"
#include "c-modules/test_URLEncodeMod.h"

#include <string>

#include <gtest/gtest.h>

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------

struct url_test_data {
    std::string const unencoded;
    std::string const url_encoded;
};
using URL_Params = ::testing::TestWithParam<url_test_data>;

TEST_P(URL_Params, Encode)
{
    auto data = GetParam();

    char * result_buffer = new char[data.url_encoded.size() + 1];
    result_buffer[data.url_encoded.size()] = '\0';
    size_t result_length = 0;

    {
        auto result = wc_url_encode(data.unencoded.c_str(), data.unencoded.length(),
                                    result_buffer, &result_length);

        EXPECT_TRUE( result);
        EXPECT_EQ(   result_length, data.url_encoded.length());
        EXPECT_STREQ(result_buffer, data.url_encoded.c_str());
    }

    delete [] result_buffer;
}

TEST_P(URL_Params, Decode)
{
    auto data = GetParam();

    char * result_buffer = new char[data.unencoded.size() + 1];
    result_buffer[data.unencoded.size()] = '\0';
    size_t result_length = 0;

    {
        auto result = wc_url_decode(data.url_encoded.c_str(), data.url_encoded.length(), 
                                    result_buffer, &result_length, true);

        EXPECT_TRUE (result);
        EXPECT_EQ(   result_length, data.unencoded.length());
        EXPECT_STREQ(result_buffer, data.unencoded.c_str());
    }

    delete [] result_buffer;
}

constexpr static char const url_alphabet[] =
    R"(ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_.~%)";

constexpr static char const url_alphabet_encoded[] =
    R"(ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_.~%25)";

constexpr static char const reserved_characters[] =
    R"(!#$&'()*+,/:;=?@[])";

constexpr static char const reserved_characters_encoded[] =
    R"(%21%23%24%26%27%28%29%2A%2B%2C%2F%3A%3B%3D%3F%40%5B%5D)";

INSTANTIATE_TEST_CASE_P(
    URL_EncodingTests,
    URL_Params,
    ::testing::Values(
        url_test_data { "ABC", "ABC" },
        url_test_data { "Lorem ipsum", "Lorem%20ipsum" },
        url_test_data { "some#crazy!url?with=value", "some%23crazy%21url%3Fwith%3Dvalue" },
        url_test_data { "filter[path]", "filter%5Bpath%5D" },
        url_test_data { "percent%value", "percent%25value" },
        url_test_data { url_alphabet, url_alphabet_encoded },
        url_test_data { reserved_characters, reserved_characters_encoded }
    )
);

TEST(URL_EncodingTest, EncodingDecodingCFunctions)
{
    char   const chars[]       = "Data to encode";
    size_t const chars_length  = sizeof(chars) - 1;

    char   chars_decoded[sizeof(chars)] = "";
    size_t decoded_length                   = 0;

    EXPECT_TRUE(test_url_endecode_c(chars, chars_length, chars_decoded, &decoded_length, true));
    EXPECT_EQ(chars_length, decoded_length);
    chars_decoded[chars_length] = '\0';
    EXPECT_STREQ(chars, chars_decoded);
}

TEST(URL_EncodingTest, EncodingDecodingCPPFunctions)
{
    char   const chars[]       = "Data to encode";
    size_t const chars_length  = sizeof(chars) - 1;

    std::string const url_result = wc_url_encode({chars, chars + chars_length});
    std::string const raw_result = wc_url_decode(url_result);

    EXPECT_EQ(   chars_length, raw_result.size());
    EXPECT_STREQ(chars,        raw_result.data());
}

TEST(URL_EncodingTest, DecodingInvalidCPPFunctions)
{
    std::string const invalid_url = "%invalid";
    EXPECT_THROW(auto const raw_result = wc_url_decode(invalid_url, true), std::invalid_argument);
}

TEST(URL_EncodingTest, DecodingPlusForSpace)
{
    char   const chars[]         = "Data+to%20decode";
    size_t const chars_length    = sizeof(chars) - 1;
    char   const decoded_chars[] = "Data to decode";
    size_t const decoded_length  = sizeof(decoded_chars) - 1;

    std::string const raw_result = wc_url_decode({chars, chars + chars_length}, true);

    EXPECT_EQ(   decoded_length, raw_result.size());
    EXPECT_STREQ(decoded_chars,  raw_result.data());
}

TEST(URL_EncodingTest, DecodingAcceptInvalidWhenNotStrict)
{
    char   const chars[]         = "%an%20accepted%20error%";
    size_t const chars_length    = sizeof(chars) - 1;
    char   const decoded_chars[] = "%an accepted error%";
    size_t const decoded_length  = sizeof(decoded_chars) - 1;

    std::string const raw_result = wc_url_decode({chars, chars + chars_length}, false);

    EXPECT_EQ(   decoded_length, raw_result.size());
    EXPECT_STREQ(decoded_chars,  raw_result.data());
}


//---- End of source file ------------------------------------------------------
