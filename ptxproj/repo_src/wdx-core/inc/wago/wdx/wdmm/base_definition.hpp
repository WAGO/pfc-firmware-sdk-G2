//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project wdx-core.
//
// Copyright (c) 2024-2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Basic common definitions, shared by multiple WDMM definitions.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#ifndef INC_WAGO_WDX_WDMM_BASE_DEFINITION_HPP_
#define INC_WAGO_WDX_WDMM_BASE_DEFINITION_HPP_

#include "wago/wdx/wdmm/base_types.hpp"
#include "wago/wdx/wdmm/enum_definition.hpp"

#include <cstdint>
#include <string>
#include <memory>

namespace wago {
namespace wdx {

class parameter_value;

inline namespace wdmm {

struct class_definition;

struct allowed_values_spec final
{
    int64_t              min        = 0;
    bool                 min_set    = false;
    int64_t              max        = 0;
    bool                 max_set    = false;
    std::vector<int64_t> whitelist;
    std::vector<int64_t> blacklist;

    bool is_valid(int64_t const &number) const;
};

struct base_attributes
{
    WC_DEFAULT_FIVE_VIRTUAL(base_attributes)

    base_attributes() = default;

    parameter_value_types value_type = parameter_value_types::unknown;
    parameter_value_rank  value_rank = parameter_value_rank::scalar;
    name_t                                       enum_name;       // for value_type enum
    std::vector<name_t>                          ref_classes;     // for value_type instance_identity_ref
    std::weak_ptr<enum_definition>               enum_def;        // will be resolved during model loading
    std::vector<std::weak_ptr<class_definition>> ref_classes_def; // will be resolved during model loading
};

struct validation_attributes final
{
    std::string         pattern;
    allowed_values_spec allowed_values;
    allowed_values_spec allowed_length;
    bool                pattern_set        = false;
    bool                allowed_values_set = false;
    bool                allowed_length_set = false;
};

struct overrideable_attributes final
{
    validation_attributes            validation;
    bool                             inactive     = false;
    bool                             inactive_set = false;
    std::shared_ptr<parameter_value> default_value;
    void override_with(overrideable_attributes const& other)
    {
        if(other.validation.pattern_set)
        {
            validation.pattern = other.validation.pattern;
            validation.pattern_set = true;
        }
        if(other.validation.allowed_values_set)
        {
            validation.allowed_values = other.validation.allowed_values;
            validation.allowed_values_set = true;
        }
        if(other.validation.allowed_length_set)
        {
            validation.allowed_length = other.validation.allowed_length;
            validation.allowed_length_set = true;
        }
        if(other.inactive_set)
        {
            inactive = other.inactive;
            inactive_set = true;
        }
        if(other.default_value)
        {
            default_value = other.default_value;
        }
    }
};

} // namespace wdmm
} // namespace wdx
} // namespace wago

#endif // INC_WAGO_WDX_WDMM_BASE_DEFINITION_HPP_
