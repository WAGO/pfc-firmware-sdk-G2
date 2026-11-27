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
///  \brief    Test model resolving functionality.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "instances/device.hpp"
#include "loader/device_description_loader.hpp"
#include "loader/device_model_loader.hpp"
#include "wdmm/model_resolver.hpp"

#include <wago/tsr.hpp>

#include <gtest/gtest.h>
#include <memory>

using namespace wago::wdx;
using namespace wago::wdx::wdmm;

//------------------------------------------------------------------------------
// Fixture definition
//------------------------------------------------------------------------------
class model_resolving_fixture : public ::testing::Test
{
protected:
    void SetUp() override
    {
        model    = std::make_unique<device_model>();
        loader   = std::make_unique<device_model_loader>();
        resolver = std::make_unique<model_resolver>();
    }

    std::unique_ptr<device_model>        model;
    std::unique_ptr<device_model_loader> loader;
    std::unique_ptr<model_resolver>      resolver;
};

//------------------------------------------------------------------------------
// Tests
//------------------------------------------------------------------------------
std::string basic_wdm_artifact = R"(
    {
        "Name": "TestModel",
        "WDMMVersion": "1.0.0",
        "Features": [
            {
                "ID": "TestFeature",
                "Notes": "Notes should be ignored",
                "Classes": ["TestClass"],
                "Parameters": [
                    {
                        "ID": 1,
                        "Path": "Test/Parameter",
                        "Type": "UInt16"
                    }
                ]
            }
        ],
        "Classes": [
            {
                "ID": "TestClass",
                "BasePath": "Test/Class",
                "BaseID": 42,
                "Parameters": [
                    {
                        "ID": 11,
                        "Path": "ClassParameter",
                        "Type": "UInt16"
                    }
                ]
            }
        ]
    }
)";

TEST_F(model_resolving_fixture, load_and_resolve_model)
{
    EXPECT_NO_THROW(loader->load(basic_wdm_artifact, *model));
    EXPECT_NO_THROW(resolver->resolve_includes(*model));
}

TEST_F(model_resolving_fixture, load_and_resolve_specific_device_model)
{
    ASSERT_NO_THROW(loader->load(basic_wdm_artifact, *model));
    ASSERT_NO_THROW(resolver->resolve_includes(*model));

    device test_device(device_id::headstation, "1234-5678", "1.0.0");
    device_description_loader description_loader(*model, test_device);

    std::string wdd_artifact = R"(
        {
            "ModelReference": "TestModel",
            "WDMMVersion": "1.0.0",
            "Features": [
                "TestFeature"
            ],
            "Instantiations": [
                {
                    "Class": "TestClass",
                    "Instances": [
                        {
                            "ID": 1,
                            "ParameterValues": [
                                {
                                    "ID": 11,
                                    "Value": 53
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    EXPECT_NO_THROW(description_loader.load(wdd_artifact));
}

std::string extended_wdm_artifact = R"(
    {
        "Name": "TestModel",
        "WDMMVersion": "1.0.0",
        "Features": [
            {
                "ID": "BaseFeature",
                "Classes": ["BaseClass"],
                "Parameters": [
                    {
                        "ID": 1,
                        "Path": "Test/BaseParameter",
                        "Type": "UInt16"
                    }
                ]
            },
            {
                "ID": "DerivedFeature",
                "Includes": ["BaseFeature"],
                "Classes": ["DerivedClass", "AdditionalClass"],
                "Parameters": [
                    {
                        "ID": 1,
                        "Path": "Test/DerivedParameter",
                        "Type": "UInt16"
                    }
                ]
            }
        ],
        "Classes": [
            {
                "ID": "BaseClass",
                "BasePath": "Test/BaseClass",
                "BaseID": 42,
                "Parameters": [
                    {
                        "ID": 11,
                        "Path": "BaseClassParameter",
                        "Type": "UInt16"
                    }
                ]
            },
            {
                "ID": "DerivedClass",
                "Includes": ["BaseClass"],
                "Parameters": [
                    {
                        "ID": 12,
                        "Path": "DerivedClassParameter",
                        "Type": "UInt16"
                    }
                ]
            },
            {
                "ID": "AdditionalClass",
                "BasePath": "Test/AdditionalClass",
                "BaseID": 142,
                "Parameters": [
                    {
                        "ID": 111,
                        "Path": "AdditionalClassParameter",
                        "Type": "UInt16"
                    }
                ]
            }
        ]
    }
)";

TEST_F(model_resolving_fixture, check_instantiations_parameter_associations_in_model_with_derived_feature_and_class)
{
    wago::test::tsr::build_tsr("f47b3e5a-1d2c-4b9a-8e7f-6d5c4b3a2e1f")
        .set_objective("Tests if instantiations parameter definitions know their features.")
        .set_description(
            "- Setup minimal model environment with derived feature and class definitions\n"
            "- Check if instantiations parameters are correctly associated with their features")
        .link_item({ "YBP-2117", "WAT-38983" })
        .apply(DISABLE_TSR_OUTPUT);

    ASSERT_NO_THROW(loader->load(extended_wdm_artifact, *model));
    ASSERT_NO_THROW(resolver->resolve_includes(*model));

    auto instantiations_base = model->find_definition(42);
    ASSERT_NE(instantiations_base.get(), nullptr);
    EXPECT_EQ(instantiations_base->feature_def.lock()->name, "BaseFeature");

    auto instantiations_additional = model->find_definition(142);
    ASSERT_NE(instantiations_additional.get(), nullptr);
    EXPECT_EQ(instantiations_additional->feature_def.lock()->name, "DerivedFeature");
}

TEST_F(model_resolving_fixture, check_parameter_associations_in_specific_device_model_with_derived_feature_and_class)
{
    wago::test::tsr::build_tsr("a8c5d9e2-4f7b-4a3c-9d1e-8b6a5c4d3e2f")
        .set_objective("Tests if class parameter definitions know their features and classes.")
        .set_description(
            "- Setup minimal model environment with derived feature and class definitions\n"
            "- Check if instantiations parameters are correctly associated with their features\n"
            "- Check if class parameters are correctly associated with their features and classes")
        .link_item({ "YBP-2117", "WAT-38983" })
        .apply(DISABLE_TSR_OUTPUT);

    ASSERT_NO_THROW(loader->load(extended_wdm_artifact, *model));
    ASSERT_NO_THROW(resolver->resolve_includes(*model));

    device test_device(device_id::headstation, "1234-5678", "1.0.0");
    device_description_loader description_loader(*model, test_device);

    std::string wdd_artifact = R"(
        {
            "ModelReference": "TestModel",
            "WDMMVersion": "1.0.0",
            "Features": [
                "DerivedFeature"
            ],         
            "Instantiations": [
                {
                    "Class": "DerivedClass",
                    "Instances": [
                        {
                            "ID": 1,
                            "ParameterValues": [
                                {
                                    "ID": 11,
                                    "Value": 53
                                },
                                {
                                    "ID": 12,
                                    "Value": 64
                                }
                            ]
                        }
                    ]
                },
                {
                    "Class": "AdditionalClass",
                    "Instances": [
                        {
                            "ID": 1,
                            "ParameterValues": [
                                {
                                    "ID": 111,
                                    "Value": 153
                                }
                            ]
                        }
                    ]
                }
            ]
        }
    )";

    ASSERT_NO_THROW(description_loader.load(wdd_artifact));

    // Check instantiations parameters
    auto instantiations_base = model->find_definition(42);
    ASSERT_NE(instantiations_base.get(), nullptr);
    EXPECT_EQ(instantiations_base->feature_def.lock()->name, "BaseFeature");

    auto instantiations_additional = model->find_definition(142);
    ASSERT_NE(instantiations_additional.get(), nullptr);
    EXPECT_EQ(instantiations_additional->feature_def.lock()->name, "DerivedFeature");

    // Check concrete instance parameters
    auto base_class_parameter = model->find_definition(11);
    ASSERT_NE(base_class_parameter.get(), nullptr);
    EXPECT_EQ(base_class_parameter->feature_def.lock()->name, "BaseFeature");
    EXPECT_EQ(base_class_parameter->class_def.lock()->name, "BaseClass");

    auto derived_class_parameter = model->find_definition(12);
    ASSERT_NE(derived_class_parameter.get(), nullptr);
    EXPECT_EQ(derived_class_parameter->feature_def.lock()->name, "DerivedFeature");
    EXPECT_EQ(derived_class_parameter->class_def.lock()->name, "DerivedClass");

    auto additional_class_parameter = model->find_definition(111);
    ASSERT_NE(additional_class_parameter.get(), nullptr);
    EXPECT_EQ(additional_class_parameter->feature_def.lock()->name, "DerivedFeature");
    EXPECT_EQ(additional_class_parameter->class_def.lock()->name, "AdditionalClass");
}

TEST_F(model_resolving_fixture, class_with_ambiguous_base_path_is_not_resolved)
{
    std::string ambiguous_base_path_artifact = R"(
        {
            "Name": "TestModel",
            "WDMMVersion": "1.0.0",
            "Features": [
                {
                    "ID": "TestFeature",
                    "Classes": ["DerivedClass"]
                }
            ],
            "Classes": [
                {
                    "ID": "BaseClass",
                    "BasePath": "Test/Base",
                    "BaseID": 10,
                    "Parameters": []
                },
                {
                    "ID": "DerivedClass",
                    "Includes": ["BaseClass"],
                    "BasePath": "Test/DifferentPath",
                    "BaseID": 20,
                    "Parameters": []
                }
            ]
        }
    )";

    ASSERT_NO_THROW(loader->load(ambiguous_base_path_artifact, *model));

    auto derived_class = model->find_class_definition("DerivedClass");
    ASSERT_NE(derived_class.get(), nullptr);
    EXPECT_FALSE(derived_class->is_resolved);
}

TEST_F(model_resolving_fixture, instance_identity_ref_to_static_class_with_multiple_instance_keys_is_refused)
{
    std::string multiple_instance_keys_artifact = R"(
        {
            "Name": "TestModel",
            "WDMMVersion": "1.0.0",
            "Features": [
                {
                    "ID": "TestFeature",
                    "Classes": ["StaticClassWithMultipleKeys"],
                    "Parameters": [
                        {
                            "ID": 1,
                            "Path": "Test/IdentityRef",
                            "Type": "InstanceIdentityRef",
                            "RefClasses": ["StaticClassWithMultipleKeys"]
                        }
                    ]
                }
            ],
            "Classes": [
                {
                    "ID": "StaticClassWithMultipleKeys",
                    "BasePath": "Test/Static",
                    "BaseID": 50,
                    "Parameters": [
                        {
                            "ID": 51,
                            "Path": "Key1",
                            "Type": "UInt16",
                            "InstanceKey": true
                        },
                        {
                            "ID": 52,
                            "Path": "Key2",
                            "Type": "UInt16",
                            "InstanceKey": true
                        }
                    ]
                }
            ]
        }
    )";

    ASSERT_NO_THROW(loader->load(multiple_instance_keys_artifact, *model));

    auto ref_param = model->find_definition(1);
    ASSERT_NE(ref_param.get(), nullptr);
    EXPECT_TRUE(ref_param->ref_classes_def.empty());
}
