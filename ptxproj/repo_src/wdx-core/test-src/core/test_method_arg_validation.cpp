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
///  \brief    Test method argument validation by core component.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "parameter_service_core.hpp"
#include "wago/wdx/test/mock_parameter_provider.hpp"
#include "mocks/mock_permissions.hpp"
#include "mocks/mock_model_provider.hpp"
#include "mocks/mock_device_description_provider.hpp"

#include <wago/tsr.hpp>

#include <gtest/gtest.h>
#include <memory>

using namespace wago::wdx;

class core_method_arg_validation_test_fixture : public ::testing::Test
{
public:
    std::unique_ptr<mock_permissions> permissions_mock_ptr = std::make_unique<mock_permissions>();

    mock_permissions &permissions_mock = *permissions_mock_ptr;
    mock_model_provider model_provider_mock;
    mock_device_description_provider device_description_provider_mock;
    test::mock_parameter_provider parameter_provider_mock;

    parameter_service_core core = parameter_service_core(std::move(permissions_mock_ptr));
  
    void SetUp() override 
    {
        permissions_mock.set_default_expectations();
        model_provider_mock.set_default_expectations();
        device_description_provider_mock.set_default_expectations();
        parameter_provider_mock.set_default_expectations();
    }

    void Register(wdm_content_t test_wdm, wdd_bundle_content_t test_wdd)
    {
        EXPECT_CALL(model_provider_mock, get_model_information())
            .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<wago::wdx::wdm_response>(wdm_response(test_wdm)))));

        core.register_model_provider(&model_provider_mock);

        EXPECT_CALL(device_description_provider_mock, get_provided_devices())
            .WillRepeatedly(testing::Return(wago::wdx::device_selector_response({wago::wdx::device_selector::any})));
        EXPECT_CALL(device_description_provider_mock, get_device_information(testing::_, testing::_))
            .WillRepeatedly(testing::Return(testing::ByMove(wago::resolved_future<wdd_response>(wdd_response(test_wdd)))));

        EXPECT_CALL(parameter_provider_mock, display_name())
            .WillRepeatedly(testing::Return("TestParameterProvider"));
        EXPECT_CALL(parameter_provider_mock, get_provided_parameters())
            .WillRepeatedly(testing::Return(wago::wdx::parameter_selector_response({ wago::wdx::parameter_selector::all_of_feature("TestFeature") })));

        core.register_device_description_provider(&device_description_provider_mock);
        core.register_devices({ register_device_request{device_id::headstation, "1234-5678", "01.02.03"} });
        core.register_parameter_provider(&parameter_provider_mock, parameter_provider_call_mode::concurrent);
    }
};

TEST_F(core_method_arg_validation_test_fixture, pattern_validation)
{
    wago::test::tsr::build_tsr("a3f5c8e7-4d2b-4a9e-b1c6-8f7e3d9a2b4c")
        .set_objective("Tests if pattern validation is applied on method arguments.")
        .set_description(
            "- Setup minimal core environment with method definition\n"
            "- Check successful call for valid in/out arguments\n"
            "- Check for error response on invalid in argument\n"
            "- Check for error response on invalid out argument")
        .link_item({ "YBP-10271", "WAT-37787" })
        .apply(DISABLE_TSR_OUTPUT);

    wdm_content_t test_wdm = R"(
        {
            "WDMMVersion": "1.5.0",
            "Name": "WAGO",
            "Features": [
                {
                    "ID": "TestFeature",
                    "Parameters": [
                        {
                            "ID": 10000,
                            "Path": "Test/MethodWithArgs",
                            "Type": "Method",
                            "InArgs": [
                                {
                                    "Name": "InData",
                                    "Type": "String",
                                    "Pattern": "^In: .*$"
                                }
                            ],
                            "OutArgs": [
                                {
                                    "Name": "OutData",
                                    "Type": "String",
                                    "Pattern": "^Out: .*$"
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    wdd_bundle_content_t test_wdd = R"(
        {
            "WDMMVersion": "1.5.0",
            "ModelReference": "WAGO",
            "Features": ["TestFeature"]
        }
    )";

    Register(std::move(test_wdm), std::move(test_wdd));

    std::map<std::string, std::shared_ptr<parameter_value>> valid_in_args;
    std::map<std::string, std::shared_ptr<parameter_value>> invalid_in_args;
    valid_in_args["InData"]   = parameter_value::create_string("In: ValidValue");
    invalid_in_args["InData"] = parameter_value::create_string("InvalidValue");

    method_invocation_response valid_response;
    method_invocation_response invalid_response;
    valid_response.set_out_args(  { parameter_value::create_string("Out: ValidValue") });
    invalid_response.set_out_args({ parameter_value::create_string("InvalidValue") });

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(valid_response)))));

    auto future_result1 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result1.ready());
    auto result1 = future_result1.get();
    EXPECT_TRUE(result1.is_success());

    auto future_result2 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), invalid_in_args);
    ASSERT_TRUE(future_result2.ready());
    auto result2 = future_result2.get();
    EXPECT_TRUE(result2.has_error());
    EXPECT_EQ(result2.status, status_codes::wrong_value_pattern);

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(invalid_response)))));

    auto future_result3 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result3.ready());
    auto result3 = future_result3.get();
    EXPECT_TRUE(result3.has_error());
    EXPECT_EQ(result3.status, status_codes::internal_error);
}

TEST_F(core_method_arg_validation_test_fixture, numeric_range_value_validation)
{
    wdm_content_t test_wdm = R"(
        {
            "WDMMVersion": "1.5.0",
            "Name": "WAGO",
            "Features": [
                {
                    "ID": "TestFeature",
                    "Parameters": [
                        {
                            "ID": 10000,
                            "Path": "Test/MethodWithArgs",
                            "Type": "Method",
                            "InArgs": [
                                {
                                    "Name": "InData",
                                    "Type": "UInt16",
                                    "AllowedValues": {
                                        "Min": 0,
                                        "Max": 100
                                    }
                                }
                            ],
                            "OutArgs": [
                                {
                                    "Name": "OutData",
                                    "Type": "UInt16",
                                    "AllowedValues": {
                                        "Min": 0,
                                        "Max": 100
                                    }
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    wdd_bundle_content_t test_wdd = R"(
        {
            "WDMMVersion": "1.5.0",
            "ModelReference": "WAGO",
            "Features": ["TestFeature"]
        }
    )";

    Register(std::move(test_wdm), std::move(test_wdd));

    std::map<std::string, std::shared_ptr<parameter_value>> valid_in_args;
    std::map<std::string, std::shared_ptr<parameter_value>> invalid_in_args;
    valid_in_args["InData"]   = parameter_value::create_uint16(50);
    invalid_in_args["InData"] = parameter_value::create_uint16(150);

    method_invocation_response valid_response;
    method_invocation_response invalid_response;
    valid_response.set_out_args(  { parameter_value::create_uint16(50) });
    invalid_response.set_out_args({ parameter_value::create_uint16(150) });

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(valid_response)))));

    auto future_result1 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result1.ready());
    auto result1 = future_result1.get();
    EXPECT_TRUE(result1.is_success());

    auto future_result2 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), invalid_in_args);
    ASSERT_TRUE(future_result2.ready());
    auto result2 = future_result2.get();
    EXPECT_TRUE(result2.has_error());
    EXPECT_EQ(result2.status, status_codes::invalid_value);

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(invalid_response)))));

    auto future_result3 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result3.ready());
    auto result3 = future_result3.get();
    EXPECT_TRUE(result3.has_error());
    EXPECT_EQ(result3.status, status_codes::internal_error);
}

TEST_F(core_method_arg_validation_test_fixture, array_length_and_value_validation)
{
    wdm_content_t test_wdm = R"(
        {
            "WDMMVersion": "1.5.0",
            "Name": "WAGO",
            "Features": [
                {
                    "ID": "TestFeature",
                    "Parameters": [
                        {
                            "ID": 10000,
                            "Path": "Test/MethodWithArgs",
                            "Type": "Method",
                            "InArgs": [
                                {
                                    "Name": "InData",
                                    "Type": "UInt16",
                                    "Rank": "Array",
                                    "AllowedValues": {
                                        "Min": 0,
                                        "Max": 100
                                    },
                                    "AllowedLength": {
                                        "Min": 1,
                                        "Max": 2
                                    }
                                }
                            ],
                            "OutArgs": [
                                {
                                    "Name": "OutData",
                                    "Type": "UInt16",
                                    "Rank": "Array",
                                    "AllowedValues": {
                                        "Min": 0,
                                        "Max": 100
                                    },
                                    "AllowedLength": {
                                        "Min": 1,
                                        "Max": 2
                                    }
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    wdd_bundle_content_t test_wdd = R"(
        {
            "WDMMVersion": "1.5.0",
            "ModelReference": "WAGO",
            "Features": ["TestFeature"]
        }
    )";

    Register(std::move(test_wdm), std::move(test_wdd));

    std::map<std::string, std::shared_ptr<parameter_value>> valid_in_args;
    std::map<std::string, std::shared_ptr<parameter_value>> invalid_values_in_args;
    std::map<std::string, std::shared_ptr<parameter_value>> invalid_length_in_args;
    valid_in_args["InData"]          = parameter_value::create_uint16_array({50});
    invalid_values_in_args["InData"] = parameter_value::create_uint16_array({150});
    invalid_length_in_args["InData"] = parameter_value::create_uint16_array({});

    method_invocation_response valid_response;
    method_invocation_response invalid_values_response;
    method_invocation_response invalid_length_response;
    valid_response.set_out_args(         { parameter_value::create_uint16_array({50}) });
    invalid_values_response.set_out_args({ parameter_value::create_uint16_array({150}) });
    invalid_length_response.set_out_args({ parameter_value::create_uint16_array({}) });

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(valid_response)))));

    auto future_result1 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result1.ready());
    auto result1 = future_result1.get();
    EXPECT_TRUE(result1.is_success());

    auto future_result2 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), invalid_values_in_args);
    ASSERT_TRUE(future_result2.ready());
    auto result2 = future_result2.get();
    EXPECT_TRUE(result2.has_error());
    EXPECT_EQ(result2.status, status_codes::invalid_value);

    auto future_result3 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), invalid_length_in_args);
    ASSERT_TRUE(future_result3.ready());
    auto result3 = future_result3.get();
    EXPECT_TRUE(result3.has_error());
    EXPECT_EQ(result3.status, status_codes::invalid_value);

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(invalid_values_response)))));

    auto future_result4 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result4.ready());
    auto result4 = future_result4.get();
    EXPECT_TRUE(result4.has_error());
    EXPECT_EQ(result4.status, status_codes::internal_error);

    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(invalid_length_response)))));

    auto future_result5 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithArgs"), valid_in_args);
    ASSERT_TRUE(future_result5.ready());
    auto result5 = future_result5.get();
    EXPECT_TRUE(result5.has_error());
    EXPECT_EQ(result5.status, status_codes::internal_error);
}

TEST_F(core_method_arg_validation_test_fixture, instance_identity_ref_validation)
{
    wago::test::tsr::build_tsr("d4e6f8a0-2b3c-4d5e-a6f7-9c8b7a6d5e4f")
        .set_objective("Tests if InstanceIdentityRef validation is applied on method arguments.")
        .set_description(
            "- Setup minimal core environment with method definition having InstanceIdentityRef args\n"
            "- Check successful call for valid in/out arguments\n"
            "- Check for error response on invalid in argument (wrong base path)\n"
            "- Check for error response on invalid out argument (wrong base path)")
        .link_item("WAT-39319")
        .apply(DISABLE_TSR_OUTPUT);

    wdm_content_t test_wdm = R"(
        {
            "WDMMVersion": "1.5.0",
            "Name": "WAGO",
            "Classes": [
                {
                    "ID": "TestRefClass",
                    "BasePath": "IO/ProcessDataConfigurations/KBus",
                    "BaseID": 30000,
                    "InstanceKey": true,
                    "Parameters": []
                }
            ],
            "Features": [
                {
                    "ID": "TestFeature",
                    "Classes": ["TestRefClass"],
                    "Parameters": [
                        {
                            "ID": 10000,
                            "Path": "Test/MethodWithRefArgs",
                            "Type": "Method",
                            "InArgs": [
                                {
                                    "Name": "ConfigRef",
                                    "Type": "InstanceIdentityRef",
                                    "RefClasses": ["TestRefClass"]
                                }
                            ],
                            "OutArgs": [
                                {
                                    "Name": "ResultRef",
                                    "Type": "InstanceIdentityRef",
                                    "RefClasses": ["TestRefClass"]
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    wdd_bundle_content_t test_wdd = R"(
        {
            "WDMMVersion": "1.5.0",
            "ModelReference": "WAGO",
            "Features": ["TestFeature"]
        }
    )";

    Register(std::move(test_wdm), std::move(test_wdd));

    // Valid reference: correct base path
    std::map<std::string, std::shared_ptr<parameter_value>> valid_in_args;
    valid_in_args["ConfigRef"] = parameter_value::create_instance_identity_ref("IO/ProcessDataConfigurations/KBus", 42);

    // Invalid reference: wrong base path (missing path segments)
    std::map<std::string, std::shared_ptr<parameter_value>> invalid_in_args;
    invalid_in_args["ConfigRef"] = parameter_value::create_instance_identity_ref("ProcessDataConfigurationKBus", 42);

    method_invocation_response valid_response;
    valid_response.set_out_args({ parameter_value::create_instance_identity_ref("IO/ProcessDataConfigurations/KBus", 42) });

    method_invocation_response invalid_response;
    invalid_response.set_out_args({ parameter_value::create_instance_identity_ref("ProcessDataConfigurationKBus", 42) });

    // Test 1: Valid in args + valid out args => success
    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(valid_response)))));

    auto future_result1 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithRefArgs"), valid_in_args);
    ASSERT_TRUE(future_result1.ready());
    auto result1 = future_result1.get();
    EXPECT_TRUE(result1.is_success());

    // Test 2: Invalid in args (wrong base path) => error before provider is called
    auto future_result2 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithRefArgs"), invalid_in_args);
    ASSERT_TRUE(future_result2.ready());
    auto result2 = future_result2.get();
    EXPECT_TRUE(result2.has_error());
    EXPECT_EQ(result2.status, status_codes::invalid_value);

    // Test 3: Valid in args + invalid out args from provider => internal_error
    EXPECT_CALL(parameter_provider_mock, invoke_method(testing::_, testing::_))
        .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<method_invocation_response>(std::move(invalid_response)))));

    auto future_result3 = core.invoke_method_by_path(parameter_instance_path("Test/MethodWithRefArgs"), valid_in_args);
    ASSERT_TRUE(future_result3.ready());
    auto result3 = future_result3.get();
    EXPECT_TRUE(result3.has_error());
    EXPECT_EQ(result3.status, status_codes::internal_error);
}
