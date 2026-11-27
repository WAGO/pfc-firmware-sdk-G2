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
///  \brief    Test check parameter value.
///
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/parameter_value.hpp"
#include "wago/wdx/parameter_exception.hpp"
#include "instances/check_values.hpp"
#include "wda_ipc/ipc.hpp"

#include <wago/tsr.hpp>

#include <gtest/gtest.h>
#include <limits>

using namespace wago::wdx;

namespace {
    void create_test_definitions_for_instance_identity_checks(std::shared_ptr<class_definition>  class_def,
                                                              parameter_definition              &param_def,
                                                              char const                         base_path[])
    {
        class_def->base_path = base_path;
        param_def.value_rank = parameter_value_rank::scalar;
        param_def.value_type = parameter_value_types::instance_identity_ref;
        param_def.ref_classes_def = { class_def };
    }

    void create_test_definitions_for_instance_identity_array_checks(std::shared_ptr<class_definition>  class_def,
                                                                    parameter_definition              &param_def,
                                                                    char const                         base_path[])
    {
        class_def->base_path = base_path;
        param_def.value_rank = parameter_value_rank::array;
        param_def.value_type = parameter_value_types::instance_identity_ref;
        param_def.ref_classes_def = { class_def };
    }
}

TEST(check_and_update_parameter_value_test, valid_instance_identity_ref_case_insensitive_canonicalized)
{
    wago::test::tsr::build_tsr("b2d4f6a8-3c5e-4b7d-9a1f-7e8d6c5b4a3e")
        .set_objective("Tests whether path of instance identity ref is handled case insensitive.")
        .set_description(
            "- Create a class definition with a base path containing upper case letters\n"
            "- Check whether a parameter value with an instance identity ref with the same path but different case is accepted"
            " and canonicalized to the base path of the class definition")
        .link_item("WAT-38414")
        .apply(DISABLE_TSR_OUTPUT);

    char const base_path[]       = "Some/BaseCamel/Path";
    char const base_path_lower[] = "some/basecamel/path";
    auto class_def = std::make_shared<class_definition>();
    parameter_definition param_def;
    create_test_definitions_for_instance_identity_checks(class_def, param_def, base_path);

    auto test_value = parameter_value::create_instance_identity_ref(base_path_lower, 15);
    check_and_update_parameter_value(test_value, &param_def);
    EXPECT_EQ(test_value->get_instance_identity_ref(), std::string(base_path) + "/15");
}

TEST(check_and_update_parameter_value_test, valid_instance_identity_ref_array_case_insensitive_canonicalized)
{
    char const base_path[]       = "Some/BaseCamel/Path";
    char const base_path_lower[] = "some/basecamel/path";
    auto class_def = std::make_shared<class_definition>();
    parameter_definition param_def;
    create_test_definitions_for_instance_identity_array_checks(class_def, param_def, base_path);

    auto test_value = parameter_value::create_instance_identity_ref_array({ std::make_pair(base_path_lower, 15),
                                                                             std::make_pair(base_path_lower, 32) });
    check_and_update_parameter_value(test_value, &param_def);
    EXPECT_EQ(test_value->get_items()[0].get_instance_identity_ref(), std::string(base_path) + "/15");
    EXPECT_EQ(test_value->get_items()[1].get_instance_identity_ref(), std::string(base_path) + "/32");
}
