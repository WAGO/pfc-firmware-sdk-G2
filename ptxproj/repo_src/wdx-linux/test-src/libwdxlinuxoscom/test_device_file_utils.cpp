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
///  \brief    Dedicated unit tests for find_best_matching_device_file().
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/linuxos/com/device_file_utils.hpp"
#include "mocks/mock_filesystem.hpp"

#include <gtest/gtest.h>

#include <string>
#include <vector>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using namespace wago::wdx::linuxos::com;
using testing::Exactly;
using testing::Return;
using testing::AnyNumber;
using testing::_;

static constexpr char const directory[]     = "/repo/devices";
static constexpr char const extension[]     = ".wdd.json";
static constexpr char const order_number[]  = "0750-8212";

//------------------------------------------------------------------------------
// test fixture
//------------------------------------------------------------------------------
class device_file_utils_fixture : public ::testing::Test
{
protected:
    mock_filesystem filesystem_mock;

    device_file_utils_fixture() = default;
    ~device_file_utils_fixture() override = default;

    void SetUp() override
    {
        filesystem_mock.set_default_expectations();
    }
};

//------------------------------------------------------------------------------
// Tier 1: Exact match
//------------------------------------------------------------------------------

TEST_F(device_file_utils_fixture, exact_match_found)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(true));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_EQ(exact_path, result);
}

TEST_F(device_file_utils_fixture, exact_match_preferred_over_older)
{
    // Even if older versions exist, exact match should be returned without glob
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(true));
    // glob should NOT be called when exact match exists

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_EQ(exact_path, result);
}

//------------------------------------------------------------------------------
// Tier 2: Version fallback (same major, strictly older)
//------------------------------------------------------------------------------

TEST_F(device_file_utils_fixture, fallback_picks_closest_older_version)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string best_path = std::string(directory) + "/0750-8212_V010202" + extension;

    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V010100" + extension,
        best_path,
        std::string(directory) + "/0750-8212_V010000" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_EQ(best_path, result);
}

TEST_F(device_file_utils_fixture, fallback_rejects_newer_version)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V010300" + extension,
        std::string(directory) + "/0750-8212_V019999" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

TEST_F(device_file_utils_fixture, fallback_rejects_equal_version)
{
    // The exact file doesn't exist on disk, but glob returns a path with
    // the same version string (edge case). It should be rejected (not strictly older).
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V010203" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

TEST_F(device_file_utils_fixture, fallback_rejects_malformed_version_too_short)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    // "_V01" -> version part is "01" (only 2 digits, not 6)
    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V01" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

TEST_F(device_file_utils_fixture, fallback_rejects_malformed_version_too_long)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    // "_V0102030" -> version part is "0102030" (7 digits, not 6)
    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V0102030" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

TEST_F(device_file_utils_fixture, fallback_rejects_non_digit_version)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    // "_V01ab02" -> version part has non-digit characters
    std::vector<std::string> glob_results = {
        std::string(directory) + "/0750-8212_V01ab02" + extension
    };

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(glob_results));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

TEST_F(device_file_utils_fixture, fallback_skipped_when_firmware_not_valid_6_digits)
{
    // Firmware "0.1.2.3beta" sanitizes to "0123beta" (8 chars, not 6 digits)
    // Tier 2 should be skipped entirely, fall through to base
    std::string exact_path = std::string(directory) + "/0750-8212_V0123beta" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    // glob must NOT be called
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(true));

    auto result = find_best_matching_device_file(directory, order_number, "0.1.2.3beta", extension);
    EXPECT_EQ(base_path, result);
}

//------------------------------------------------------------------------------
// Tier 3: Order-number-only fallback
//------------------------------------------------------------------------------

TEST_F(device_file_utils_fixture, base_fallback_used_when_no_version_match)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(std::vector<std::string>{}));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(true));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_EQ(base_path, result);
}

TEST_F(device_file_utils_fixture, returns_empty_when_nothing_exists)
{
    std::string exact_path = std::string(directory) + "/0750-8212_V010203" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V01*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(std::vector<std::string>{}));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "01.02.03", extension);
    EXPECT_TRUE(result.empty());
}

//------------------------------------------------------------------------------
// Edge cases
//------------------------------------------------------------------------------

TEST_F(device_file_utils_fixture, ordernumber_with_special_chars_sanitized)
{
    // Order number "1234-5678/K000-1234" -> sanitized to "1234-5678_K000-1234"
    std::string on = "1234-5678/K000-1234";
    std::string exact_path = std::string(directory) + "/1234-5678_K000-1234_V020000" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(true));

    auto result = find_best_matching_device_file(directory, on, "02.00.00", extension);
    EXPECT_EQ(exact_path, result);
}

TEST_F(device_file_utils_fixture, glob_pattern_restricts_to_same_major)
{
    // Firmware "03.01.05" -> major "03", glob pattern should be "_V03*"
    std::string exact_path = std::string(directory) + "/0750-8212_V030105" + extension;
    std::string glob_pattern = std::string(directory) + "/0750-8212_V03*" + extension;
    std::string base_path = std::string(directory) + "/0750-8212" + extension;

    EXPECT_CALL(filesystem_mock, is_file_existing(exact_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));
    EXPECT_CALL(filesystem_mock, glob(glob_pattern))
        .Times(Exactly(1))
        .WillOnce(Return(std::vector<std::string>{}));
    EXPECT_CALL(filesystem_mock, is_file_existing(base_path))
        .Times(Exactly(1))
        .WillOnce(Return(false));

    auto result = find_best_matching_device_file(directory, order_number, "03.01.05", extension);
    EXPECT_TRUE(result.empty());
}


//---- End of source file ------------------------------------------------------
