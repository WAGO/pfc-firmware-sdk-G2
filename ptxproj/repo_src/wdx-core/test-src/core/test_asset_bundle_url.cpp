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
///  \brief    Test asset bundle URL functionality in responses and JSON API.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------

#include <gtest/gtest.h>

#include "wago/wdx/responses.hpp"
#include "wago/wdx/requests.hpp"

using namespace wago::wdx;

//------------------------------------------------------------------------------
// Test asset bundle URL functionality
//------------------------------------------------------------------------------

class AssetBundleUrlTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        // Set up test data
        test_device_id = 123;
        test_order_number = "0123-4567";
        test_firmware_version = "01.02.03";
        test_asset_bundle_url = "http://example.com/bundles/0123-4567_01.02.03.json";
    }

    uint64_t test_device_id;
    std::string test_order_number;
    std::string test_firmware_version;
    std::string test_asset_bundle_url;
};

//------------------------------------------------------------------------------
// Constructor tests
//------------------------------------------------------------------------------

TEST_F(AssetBundleUrlTest, device_response_constructor_with_asset_bundle_url)
{
    // Test constructor with asset bundle URL
    device_response response(
        test_device_id,
        test_order_number,
        test_firmware_version,
        false, // has_beta_parameters
        false, // has_deprecated_parameters  
        test_asset_bundle_url
    );

    EXPECT_EQ(response.id, test_device_id);
    EXPECT_EQ(response.order_number, test_order_number);
    EXPECT_EQ(response.firmware_version, test_firmware_version);
    EXPECT_EQ(response.asset_bundle_url, test_asset_bundle_url);
}

TEST_F(AssetBundleUrlTest, device_response_constructor_without_asset_bundle_url)
{
    // Test constructor without asset bundle URL (uses default empty string)
    device_response response(
        test_device_id,
        test_order_number,
        test_firmware_version
    );

    EXPECT_EQ(response.id, test_device_id);
    EXPECT_EQ(response.order_number, test_order_number);
    EXPECT_EQ(response.firmware_version, test_firmware_version);
    EXPECT_EQ(response.asset_bundle_url, "");
}

TEST_F(AssetBundleUrlTest, register_device_request_assignment_with_asset_bundle_url)
{
    // Test assignment with asset bundle URL
    register_device_request request;
    request.device_id = test_device_id;
    request.order_number = test_order_number;
    request.firmware_version = test_firmware_version;
    request.asset_bundle_url = test_asset_bundle_url;

    EXPECT_EQ(request.device_id, test_device_id);
    EXPECT_EQ(request.order_number, test_order_number);
    EXPECT_EQ(request.firmware_version, test_firmware_version);
    EXPECT_EQ(request.asset_bundle_url, test_asset_bundle_url);
}

TEST_F(AssetBundleUrlTest, register_device_request_assignment_without_asset_bundle_url)
{
    // Test assignment without asset bundle URL
    register_device_request request;
    request.device_id = test_device_id;
    request.order_number = test_order_number;
    request.firmware_version = test_firmware_version;
    // asset_bundle_url left empty

    EXPECT_EQ(request.device_id, test_device_id);
    EXPECT_EQ(request.order_number, test_order_number);
    EXPECT_EQ(request.firmware_version, test_firmware_version);
    EXPECT_EQ(request.asset_bundle_url, "");
}