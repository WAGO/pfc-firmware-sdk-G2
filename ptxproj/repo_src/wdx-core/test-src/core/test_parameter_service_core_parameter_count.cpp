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
///  \brief    Test entry count for get_all* methods.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "parameter_service_core.hpp"
#include "wago/wdx/base_parameter_provider.hpp"
#include "mocks/mock_permissions.hpp"
#include "mocks/mock_model_provider.hpp"
#include "mocks/mock_device_description_provider.hpp"
#include "common/log.hpp"

#include <wago/tsr.hpp>

#include <gtest/gtest.h>
#include <limits>
#include <memory>

//------------------------------------------------------------------------------
// constants, defines and functions
//------------------------------------------------------------------------------

using namespace wago::wdx;

constexpr char const test_wdm[] = R"#(
{
    "WDMMVersion": "1.8.0",
    "Name": "WAGO",
    "Classes": [
        {
            "ID": "StaticClass",
            "BasePath": "StaticClass",
            "BaseID": 1001,
            "Parameters": [
                {
                    "Path": "StaticStringParam",
                    "ID": 1002,
                    "Type": "String"
                },
                {
                    "Path": "StaticStringArrayParam",
                    "ID": 1003,
                    "Type": "String",
                    "Rank": "Array"
                },
                {
                    "Path": "StaticUInt16StatusParam",
                    "ID": 1004,
                    "Type": "UInt16",
                    "OnlyOnline": true
                },
                {
                    "Path": "StaticMethod",
                    "ID": 1005,
                    "Type": "Method",
                    "InArgs": [],
                    "OutArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ]
                }
            ]
        },
        {
            "ID": "StaticClassExtension",
            "Includes": [ "StaticClass" ],
            "Parameters": [
                {
                    "Path": "StaticInt64Param",
                    "ID": 1006,
                    "Type": "UInt64"
                },
                {
                    "Path": "StaticExtensionMethod",
                    "ID": 1007,
                    "Type": "Method",
                    "InArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ],
                    "OutArgs": []
                }
            ]
        },
        {
            "ID": "DynamicClass",
            "BasePath": "DynamicClass",
            "BaseID": 2001,
            "Dynamic": true,
            "Parameters": [
                {
                    "Path": "DynamicStringParam",
                    "ID": 2002,
                    "Type": "String"
                },
                {
                    "Path": "DynamicStringArrayParam",
                    "ID": 2003,
                    "Type": "String",
                    "Rank": "Array"
                },
                {
                    "Path": "DynamicUInt16StatusParam",
                    "ID": 2004,
                    "Type": "UInt16",
                    "OnlyOnline": true
                },
                {
                    "Path": "DynamicMethod",
                    "ID": 2005,
                    "Type": "Method",
                    "InArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ],
                    "OutArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ]
                }
            ]
        },
        {
            "ID": "DynamicClassExtension",
            "Includes": [ "DynamicClass" ],
            "Parameters": [
                {
                    "Path": "DynamicInt64Param",
                    "ID": 2006,
                    "Type": "UInt64"
                },
                {
                    "Path": "DynamicExtensionMethod",
                    "ID": 2007,
                    "Type": "Method",
                    "InArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ],
                    "OutArgs": [
                        {
                            "Name": "Data",
                            "Type": "String"
                        }
                    ]
                }
            ]
        }
    ],
    "Features": [
        {
            "ID": "ParameterFeature",
            "Parameters": [
                {
                    "Path": "Test/BooleanParam",
                    "ID": 10001,
                    "Type": "Boolean"
                },
                {
                    "Path": "Test/BitArrayParam",
                    "ID": 10002,
                    "Type": "Boolean",
                    "Rank": "Array"
                },
                {
                    "Path": "Test/StringParam",
                    "ID": 10003,
                    "Type": "String"
                },
                {
                    "Path": "Test/UInt32StatusParam",
                    "ID": 10004,
                    "Type": "UInt32",
                    "OnlyOnline": true
                }
            ]
        },
        {
            "ID": "MethodFeature",
            "Parameters": [
                {
                    "Path": "Test/Method",
                    "ID": 20001,
                    "Type": "Method",
                    "InArgs": [],
                    "OutArgs": []
                }
            ]
        },
        {
            "ID": "StaticClassFeature",
            "Classes": ["StaticClass"],
            "Parameters": [
                {
                    "Path": "Int8Param",
                    "ID": 30001,
                    "Type": "Int8"
                }
            ]
        },
        {
            "ID": "StaticClassExtensionFeature",
            "Classes": ["StaticClassExtension"]
        },
        {
            "ID": "DynamicClassFeature",
            "Classes": ["DynamicClass", "DynamicClassExtension"],
            "Parameters": [
                {
                    "Path": "Int8Param",
                    "ID": 40001,
                    "Type": "Int8"
                }
            ]
        }
    ]
})#";

size_t constexpr param_count_features = 8;
size_t constexpr param_count_static_class = 3;
size_t constexpr param_count_static_extended_class = 4;
size_t constexpr param_count_dynamic_class = 3;
size_t constexpr param_count_dynamic_extended_class = 4;

size_t constexpr method_count_features = 1;
size_t constexpr method_count_static_class = 1;
size_t constexpr method_count_static_extended_class = 2;
size_t constexpr method_count_dynamic_class = 1;
size_t constexpr method_count_dynamic_extended_class = 2;

constexpr char const test_wdd_1234_5678[] = R"#(
{
    "WDMMVersion": "1.0.0",
    "ModelReference": "WAGO",
    "Features": [ "ParameterFeature", "MethodFeature", "StaticClassFeature", "StaticClassExtensionFeature", "DynamicClassFeature" ],
    "Instantiations": [
        {
            "Class": "StaticClass",
            "Instances": [
                {
                    "ID": 1
                },
                {
                    "ID": 108
                }
            ]
        },
        {
            "Class": "StaticClassExtension",
            "Instances": [
                {
                    "ID": 3
                }
            ]
        }
    ]
})#";

size_t constexpr expected_parameter_count_all =     param_count_features
                                              + 2 * param_count_static_class
                                              + 1 * param_count_static_extended_class
                                              + 2 * param_count_dynamic_class
                                              + 2 * param_count_dynamic_extended_class;

size_t constexpr expected_method_count_all    =     method_count_features
                                              + 2 * method_count_static_class
                                              + 1 * method_count_static_extended_class
                                              + 2 * method_count_dynamic_class
                                              + 2 * method_count_dynamic_extended_class;

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------
class any_provider : public base_parameter_provider
{
public:
    any_provider() {};
    WC_DEFAULT_FIVE(any_provider, override)

    parameter_selector_response get_provided_parameters() override
    {
        return parameter_selector_response({parameter_selector::all_of_devices(device_selector::any)});
    }

    wago::future<std::vector<value_response>> get_parameter_values(std::vector<parameter_instance_id> parameter_ids) override
    {
        std::vector<value_response> result(parameter_ids.size());
        for (size_t idx = 0, e = parameter_ids.size(); idx < e; ++idx)
        {
            uint16_t instance_id = static_cast<uint16_t>(parameter_ids[idx].instance_id);
            std::string test_string = "TestString" + std::to_string(instance_id);
            switch(parameter_ids[idx].id)
            {
                case 10001:
                    result[idx].set_value(parameter_value::create_boolean(true));
                    break;
                case 10002:
                    result[idx].set_value(parameter_value::create_boolean_array({true, false, true, false}));
                    break;
                case 10003:
                case  1002:
                case  2002:
                    result[idx].set_value(parameter_value::create_string(test_string));
                    break;
                case 10004:
                    result[idx].set_value(parameter_value::create_uint32(parameter_ids[idx].id));
                    break;
                case 30001:
                    result[idx].set_value(parameter_value::create_int8(30));
                    break;
                case 40001:
                    result[idx].set_value(parameter_value::create_int8(40));
                    break;
                case  1003:
                case  2003:
                    result[idx].set_value(parameter_value::create_string_array({test_string}));
                    break;
                case  1004:
                case  2004:
                    result[idx].set_value(parameter_value::create_uint16(instance_id));
                    break;
                case  1006:
                case  2006:
                    result[idx].set_value(parameter_value::create_uint64(instance_id));
                    break;
                case  2001:
                    result[idx].set_value(parameter_value::create_instantiations({class_instantiation(1, "DynamicClass", {}),
                                                                                  class_instantiation(2, "DynamicClassExtension", {}),
                                                                                  class_instantiation(3, "DynamicClass", {}),
                                                                                  class_instantiation(8, "DynamicClassExtension", {})}));
                    break;
                default:
                    result[idx].set_error(status_codes::parameter_not_provided, "Parameter not found in provider");
                    break;
            }
        }
        return wago::resolved_future<std::vector<value_response>>(std::move(result));
    }
};

struct parameter_service_count_test_fixture : public ::testing::Test
{
private:
    std::unique_ptr<mock_permissions> permissions_mock_ptr = std::make_unique<mock_permissions>();
    any_provider provider;

public:
    std::unique_ptr<parameter_service_i> service;

    mock_permissions &permissions_mock = *permissions_mock_ptr;
    mock_model_provider model_provider_mock;
    mock_device_description_provider device_description_provider_mock;
  
    virtual void SetUp() override 
    {
        permissions_mock.set_default_expectations();
        model_provider_mock.set_default_expectations();
        device_description_provider_mock.set_default_expectations();

        current_log_mode = strict;
        service = std::make_unique<parameter_service_core>(std::move(permissions_mock_ptr));
        ASSERT_EQ(true, service != nullptr) << "Create Service failed!";

        wago::wdx::wdm_response wdm(test_wdm);
        EXPECT_CALL(model_provider_mock, get_model_information())
            .WillOnce(testing::Return(testing::ByMove(wago::resolved_future<wago::wdx::wdm_response>(std::move(wdm)))));

        EXPECT_CALL(device_description_provider_mock, get_provided_devices())
            .WillRepeatedly(testing::Return(wago::wdx::device_selector_response({wago::wdx::device_selector::any})));
        EXPECT_CALL(device_description_provider_mock, get_device_information(testing::_, testing::_))
            .WillRepeatedly(testing::Invoke([](std::string order_number, std::string version){
                wago::wdx::wdd_response wdd;
                if(order_number == "1234-5678")
                {
                    wdd = wago::wdx::wdd_response(test_wdd_1234_5678);
                }
                else
                {
                    throw std::runtime_error(("Order number " + order_number + " not supported by mock").c_str());
                }
                return wago::resolved_future<wago::wdx::wdd_response>(std::move(wdd));
            }));

        service->register_model_providers({ &model_provider_mock });
        service->register_device_description_providers({ &device_description_provider_mock});
        service->register_parameter_providers({&provider});

        service->register_device({device_id::headstation, "1234-5678", "01.02.03"});
    }

    std::string print_found(const std::vector<wago::wdx::parameter_response>& responses)
    {
        std::ostringstream oss;
        oss << "Found instances: ";
        for (const auto& response : responses)
        {
            oss << response.path.parameter_path << "(" << response.id.id << ")/" << response.id.instance_id << ", ";
        }
        auto result = oss.str();
        result = result.substr(0, result.size() - 2); // remove trailing ", "
        return result;
    }

    wago::future<parameter_response_list_response>(parameter_service_i::*test_method)(parameter_filter filter, size_t paging_offset, size_t paging_limit) = nullptr;
    void test_paging(size_t expected_parameter_count, parameter_filter filter, size_t paging_offset, size_t paging_limit)
    {
        ASSERT_NE(test_method, nullptr) << "Test method not set!";

        while (paging_offset < expected_parameter_count)
        {
            auto future_result = (service.get()->*test_method)(filter, paging_offset, paging_limit);
            ASSERT_TRUE(future_result.valid());
            ASSERT_TRUE(future_result.ready());
            ASSERT_TRUE(future_result.has_value());
            auto result = future_result.get();

            auto expected_response_count = std::min(paging_limit, expected_parameter_count - paging_offset);
            std::string page_info = "Offset/Limit: " + std::to_string(paging_offset) + "/" + std::to_string(paging_limit);
            EXPECT_EQ(expected_response_count, result.param_responses.size()) << page_info << ", "
                                                                              << print_found(result.param_responses);
            EXPECT_EQ(expected_parameter_count, result.total_entries)         << page_info;
            paging_offset += (paging_limit > 100) ? 1 : paging_limit;
        }
    }

    virtual void TearDown() override 
    {
        service.reset();
        test_method = nullptr;
    }
};

TEST_F(parameter_service_count_test_fixture, check_parameter_count)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = std::numeric_limits<size_t>::max();

    test_method = &parameter_service_i::get_all_parameters;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_count_window_size_1)
{
    wago::test::tsr::build_tsr("d97e88d2-c0aa-4ac5-aaa6-b25aa1ee2739")
        .set_objective("Tests whether the given total entry count is correct on each paging window of all parameters request.")
        .set_description(
            "- Use a small WDM with extended static and dynamic classes\n"
            "- Use a WDD scenario with multiple and mixed static instances\n"
            "- Check the total entry count for all test parameters\n")
        .link_item("WAT-38809")
        .apply(DISABLE_TSR_OUTPUT);

    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    test_method = &parameter_service_i::get_all_parameters;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_count_window_size_4)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(4);

    test_method = &parameter_service_i::get_all_parameters;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_count_window_size_1_filtered_subpath)
{
    wago::test::tsr::build_tsr("6b427bd7-cc7f-4fb0-beb4-7a6010767b2f")
        .set_objective("Tests whether the given total entry count is correct on each paging window of a filtered all parameters request.")
        .set_description(
            "- Use a small WDM with extended static and dynamic classes\n"
            "- Use a WDD scenario with multiple and mixed static instances\n"
            "- Filter request to reduce the number of parameters returned\n"
            "- Check the total entry count for all test parameters\n")
        .link_item("WAT-38809")
        .apply(DISABLE_TSR_OUTPUT);

    auto filter        = parameter_filter::only_subpath("StaticClass");
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    auto expected_parameter_count = 1 // Instance parameter for StaticClass
                                  + 2 * param_count_static_class
                                  + 1 * param_count_static_extended_class;

    test_method = &parameter_service_i::get_all_parameters;
    test_paging(expected_parameter_count, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_definition_count)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = std::numeric_limits<size_t>::max();

    test_method = &parameter_service_i::get_all_parameter_definitions;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_definition_count_window_size_1)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    test_method = &parameter_service_i::get_all_parameter_definitions;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_definition_count_window_size_4)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(4);

    test_method = &parameter_service_i::get_all_parameter_definitions;
    test_paging(expected_parameter_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_parameter_definition_count_window_size_1_filtered_subpath)
{
    auto filter        = parameter_filter::only_subpath("StaticClass");
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    auto expected_parameter_count = 1 // Instance parameter for StaticClass
                                  + 2 * param_count_static_class
                                  + 1 * param_count_static_extended_class;

    test_method = &parameter_service_i::get_all_parameter_definitions;
    test_paging(expected_parameter_count, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_method_definition_count)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = std::numeric_limits<size_t>::max();

    test_method = &parameter_service_i::get_all_method_definitions;
    test_paging(expected_method_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_method_definition_count_window_size_1)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    test_method = &parameter_service_i::get_all_method_definitions;
    test_paging(expected_method_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_method_definition_count_window_size_4)
{
    auto filter        = parameter_filter::any;
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(4);

    test_method = &parameter_service_i::get_all_method_definitions;
    test_paging(expected_method_count_all, filter, paging_offset, paging_limit);
}

TEST_F(parameter_service_count_test_fixture, check_method_definition_count_window_size_1_filtered_subpath)
{
    auto filter        = parameter_filter::only_subpath("StaticClass");
    auto paging_offset = static_cast<        size_t>(0);
    auto paging_limit  = static_cast<        size_t>(1);

    auto expected_method_count = 2 * method_count_static_class
                               + 1 * method_count_static_extended_class;

    test_method = &parameter_service_i::get_all_method_definitions;
    test_paging(expected_method_count, filter, paging_offset, paging_limit);
}
