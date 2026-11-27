//------------------------------------------------------------------------------
// Copyright (c) 2025-2026 WAGO GmbH & Co. KG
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
///  \brief    Test revoke endpoint.
///
///  \author   MWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "revoke.hpp"
#include "mocks/mock_oauth_token_handler.hpp"
#include "mocks/mock_request.hpp"
#include "mocks/mock_settings_store.hpp"
#include "log.hpp"
#include <wago/tsr.hpp>

#include <wc/assertion.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::HasSubstr;

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using wago::authserv::process_revoke_request;
using wago::authserv::oauth_token_handler_i;
using ::testing::_;
using ::testing::Return;
using ::testing::InSequence;
using ::testing::StrictMock;
using ::testing::HasSubstr;

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// macros
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// variable definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------
class TestProcessRevoke : public ::testing::Test
{
protected:
    void SetUp() override
    {
        request_m.set_default_expectations();
        token_handler_m.set_default_expectations();
        settings_store_m.set_default_expectations();
    }

    StrictMock<mock_request>             request_m;
    StrictMock<mock_oauth_token_handler> token_handler_m;
    StrictMock<mock_settings_store>      settings_store_m;
};

TEST_F(TestProcessRevoke, SuccessfulRevokeWithValidClientId)
{
    std::string const test_token = "test_access_token";
    std::string const test_client_id = "test_client";
    
    oauth_token_handler_i::validation_result validation_result;
    validation_result.valid = true;
    validation_result.client_id = test_client_id;
    validation_result.user_name = "testuser";

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("client_id", true))
        .WillOnce(Return(test_client_id));
    EXPECT_CALL(settings_store_m, client_exists(test_client_id))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("token", true))
        .WillOnce(Return(test_token));
    EXPECT_CALL(token_handler_m, basic_check_token(test_token))
        .WillOnce(Return(validation_result));
    EXPECT_CALL(token_handler_m, revoke_token(test_token));
    EXPECT_CALL(request_m, respond_mock(_));

    wago::authtest::add_expected_log(log_level_t::info, HasSubstr("Successfully revoked token"));
    process_revoke_request(request_m, token_handler_m, settings_store_m);
    wago::authtest::expect_all_log_done();
}

TEST_F(TestProcessRevoke, SuccessfulRevokeWithMismatchedClientId)
{
    std::string const test_token = "test_access_token";
    std::string const provided_client_id = "wrong_client";
    std::string const actual_client_id = "correct_client";
    
    oauth_token_handler_i::validation_result validation_result;
    validation_result.valid = true;
    validation_result.client_id = actual_client_id;
    validation_result.user_name = "testuser";

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("client_id", true))
        .WillOnce(Return(provided_client_id));
    EXPECT_CALL(settings_store_m, client_exists(provided_client_id))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("token", true))
        .WillOnce(Return(test_token));
    EXPECT_CALL(token_handler_m, basic_check_token(test_token))
        .WillOnce(Return(validation_result));
    EXPECT_CALL(token_handler_m, revoke_token(test_token));
    EXPECT_CALL(request_m, respond_mock(_));  // revocation succeeds but logs warning

    wago::authtest::add_expected_log(log_level_t::warning, HasSubstr("Got revoke request for token with client ID \"" + validation_result.client_id + "\" instead of \"" + provided_client_id + "\""));
    wago::authtest::add_expected_log(log_level_t::info, HasSubstr("Successfully revoked token"));
    process_revoke_request(request_m, token_handler_m, settings_store_m);
    wago::authtest::expect_all_log_done();
}

TEST_F(TestProcessRevoke, FailureWithMissingTokenParameter)
{
    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(false));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, respond_mock(_));  // Error response

    process_revoke_request(request_m, token_handler_m, settings_store_m);
}

TEST_F(TestProcessRevoke, FailureWithMissingClientIdParameter)
{
    wago::test::tsr::build_tsr("cf7e4a21-72ab-4f77-86ab-70fbb7d43887")
        .set_objective("Tests revoke request failure when client_id parameter is missing.")
        .set_description(
            "- Send a revoke request with a token parameter but no client_id\n"
            "- Verify that an error occurs")
        .link_item("YBP-821")
        .apply(DISABLE_TSR_OUTPUT);

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(false));
    EXPECT_CALL(request_m, respond_mock(_));  // Error response

    process_revoke_request(request_m, token_handler_m, settings_store_m);
}

TEST_F(TestProcessRevoke, FailureWithBothParametersMissing)
{
    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(false));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(false));
    EXPECT_CALL(request_m, respond_mock(_));  // Error response

    process_revoke_request(request_m, token_handler_m, settings_store_m);
}

TEST_F(TestProcessRevoke, HandlesTokenValidationException)
{
    std::string const test_token = "invalid_token";
    std::string const test_client_id = "test_client";

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("client_id", true))
        .WillOnce(Return(test_client_id));
    EXPECT_CALL(settings_store_m, client_exists(test_client_id))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("token", true))
        .WillOnce(Return(test_token));
    EXPECT_CALL(token_handler_m, basic_check_token(test_token))
        .WillOnce(::testing::Throw(std::runtime_error("Token validation failed")));
    EXPECT_CALL(request_m, respond_mock(_));  // Error response

    process_revoke_request(request_m, token_handler_m, settings_store_m);
}

TEST_F(TestProcessRevoke, LogsWarningForInvalidToken)
{
    std::string const test_token = "invalid_token";
    std::string const test_client_id = "test_client";
    
    oauth_token_handler_i::validation_result validation_result;
    validation_result.valid = false;
    validation_result.expired = false;
    validation_result.client_id = test_client_id;
    validation_result.user_name = "testuser";

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("client_id", true))
        .WillOnce(Return(test_client_id));
    EXPECT_CALL(settings_store_m, client_exists(test_client_id))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("token", true))
        .WillOnce(Return(test_token));
    EXPECT_CALL(token_handler_m, basic_check_token(test_token))
        .WillOnce(Return(validation_result));
    EXPECT_CALL(request_m, respond_mock(_));  // Success response (revoke always succeeds)

    wago::authtest::add_expected_log(log_level_t::notice, HasSubstr("Got revoke request with invalid token"));
    process_revoke_request(request_m, token_handler_m, settings_store_m);
    wago::authtest::expect_all_log_done();
}

TEST_F(TestProcessRevoke, LogsWarningForExpiredToken)
{
    std::string const test_token = "expired_token";
    std::string const test_client_id = "test_client";
    
    oauth_token_handler_i::validation_result validation_result;
    validation_result.valid = false;
    validation_result.expired = true;
    validation_result.client_id = test_client_id;
    validation_result.user_name = "testuser";

    EXPECT_CALL(request_m, has_form_parameter("token"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, has_form_parameter("client_id"))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("client_id", true))
        .WillOnce(Return(test_client_id));
    EXPECT_CALL(settings_store_m, client_exists(test_client_id))
        .WillOnce(Return(true));
    EXPECT_CALL(request_m, get_form_parameter("token", true))
        .WillOnce(Return(test_token));
    EXPECT_CALL(token_handler_m, basic_check_token(test_token))
        .WillOnce(Return(validation_result));
    EXPECT_CALL(request_m, respond_mock(_));  // Success response (revoke always succeeds)

    wago::authtest::add_expected_log(log_level_t::notice, HasSubstr("Got revoke request with invalid token"));
    process_revoke_request(request_m, token_handler_m, settings_store_m);
    wago::authtest::expect_all_log_done();
}

//---- End of source file ------------------------------------------------------