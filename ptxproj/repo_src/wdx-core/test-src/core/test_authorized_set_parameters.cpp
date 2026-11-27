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
///  \brief    Regression tests for authorized set_parameter_values_by_path.
///
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#include <gtest/gtest.h>

#include "authorized.hpp"
#include "parameter_service_core.hpp"
#include "mocks/mock_permissions.hpp"
#include "mocks/mock_model_provider.hpp"
#include "mocks/mock_device_description_provider.hpp"
#include "wdm.hpp"
#include "common/log.hpp"

#include <wago/tsr.hpp>

using namespace std;
using namespace wago::wdx;
using namespace testing;

struct authorized_set_parameters_fixture : public ::testing::Test
{
    shared_ptr<parameter_service_i> service;
    mock_model_provider model_provider_mock;
    mock_device_description_provider device_description_provider_mock;

    void SetUp() override
    {
        auto permissions_mock_ptr = make_unique<mock_permissions>();

        EXPECT_CALL(*permissions_mock_ptr, get_user_permissions(StrEq("limited_user")))
            .WillRepeatedly(Return(user_permissions("limited_user", {"TestFeature"}, {})));
        EXPECT_CALL(*permissions_mock_ptr, get_permission_name(_, _))
            .WillRepeatedly(Return("WBM_TestFeature_readwrite"));

        model_provider_mock.set_default_expectations();
        device_description_provider_mock.set_default_expectations();

        current_log_mode = lax;
        service = make_shared<parameter_service_core>(move(permissions_mock_ptr));

        wdm_response wdm(test_wdm);
        EXPECT_CALL(model_provider_mock, get_model_information())
            .WillOnce(Return(ByMove(wago::resolved_future<wdm_response>(move(wdm)))));

        EXPECT_CALL(device_description_provider_mock, get_provided_devices())
            .WillRepeatedly(Return(device_selector_response({device_selector::any})));
        EXPECT_CALL(device_description_provider_mock, get_device_information(StrEq("0768-3301"), _))
            .WillRepeatedly(Invoke([](string, string) {
                return wago::resolved_future<wdd_response>(wdd_response(test_wdd_0768_3301));
            }));

        service->register_model_providers({&model_provider_mock});
        service->register_device_description_providers({&device_description_provider_mock});
        service->register_devices({
            register_device_request{device_id::headstation, "0768-3301", "01.02.03"}
        });
    }
};

TEST_F(authorized_set_parameters_fixture, no_crash_on_unknown_path_combined_with_unauthorized_write)
{
    wago::test::tsr::build_tsr("d7dd64c3-7d21-4b92-b80e-782fcc76497f")
        .set_objective("No segfault when writing a set with unknown path and unauthorized parameter.")
        .set_description(
            "- Write a parameter set containing a non-existent parameter path (nullptr instance)\n"
            "- Combined with a parameter the user lacks write permission for\n"
            "- Verify that the authorization check skips nullptr instances without crashing")
        .link_item("WAT-39431")
        .apply(DISABLE_TSR_OUTPUT);

    authorized auth(user_data("limited_user"), service);

    auto result = auth.set_parameter_values_by_path_connection_aware({
        {parameter_instance_path("NonExistent/DoesNotExist"), parameter_value::create(true)},
        {parameter_instance_path("Test/WriteableParamWithPattern"), parameter_value::create("Hallo Du")},
    }, false).get();

    ASSERT_EQ(result.size(), 2u);
    EXPECT_EQ(result[0].status, status_codes::unknown_parameter_path);
    EXPECT_EQ(result[1].status, status_codes::unauthorized);
}
