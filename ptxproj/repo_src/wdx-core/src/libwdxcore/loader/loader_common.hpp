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
//------------------------------------------------------------------------------
#pragma once

#include "wago/wdx/parameter_exception.hpp"

#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace wago {
namespace wdx {

inline void fill_type_and_rank(base_attributes *base, nlohmann::json const &node)
{
    if(node.contains("Type"))
    {
        std::string const &type = node.at("Type").get<std::string>();
        if(type == "Boolean")
        {
            base->value_type = parameter_value_types::boolean;
        }
        else if(type == "String")
        {
            base->value_type = parameter_value_types::string;
        }
        else if(type == "Float32")
        {
            base->value_type = parameter_value_types::float32;
        }
        else if(type == "Float64")
        {
            base->value_type = parameter_value_types::float64;
        }
        else if(type == "Bytes")
        {
            base->value_type = parameter_value_types::bytes;
        }
        else if(type == "UInt8")
        {
            base->value_type = parameter_value_types::uint8;
        }
        else if(type == "UInt16")
        {
            base->value_type = parameter_value_types::uint16;
        }
        else if(type == "UInt32")
        {
            base->value_type = parameter_value_types::uint32;
        }
        else if(type == "UInt64")
        {
            base->value_type = parameter_value_types::uint64;
        }
        else if(type == "Int8")
        {
            base->value_type = parameter_value_types::int8;
        }
        else if(type == "Int16")
        {
            base->value_type = parameter_value_types::int16;
        }
        else if(type == "Int32")
        {
            base->value_type = parameter_value_types::int32;
        }
        else if(type == "Int64")
        {
            base->value_type = parameter_value_types::int64;
        }
        else if(type == "InstanceRef")
        {
            base->value_type = parameter_value_types::instance_ref;
        }
        else if(type == "InstanceIdentityRef")
        {
            base->value_type = parameter_value_types::instance_identity_ref;
        }
        else if(type == "Enum")
        {
            base->value_type = parameter_value_types::enum_member;
        }
        else if(type == "Method")
        {
            base->value_type = parameter_value_types::method;
        }
        else if(type == "FileID")
        {
            base->value_type = parameter_value_types::file_id;
        }
        else if(type == "IPv4Address")
        {
            base->value_type = parameter_value_types::ipv4address;
        }
        else if(type == "Instantiations")
        {
            throw parameter_exception(status_codes::device_model_parse_error, "parameter_value_types::instantiations should not be used directly in definitions.");
        }
        else
        {
            base->value_type = parameter_value_types::unknown;
        }
    }
    if(node.contains("Rank"))
    {
        auto const &r = node.at("Rank");
        if(r.is_string() && r == "Array")
        {
            base->value_rank = parameter_value_rank::array;
        }
    }
}

inline allowed_values_spec parse_allowed_values_spec(nlohmann::json const &node)
{
    allowed_values_spec allowed_values;
    if(node.contains("Min"))
    {
        allowed_values.min = node.at("Min").get<int64_t>();
        allowed_values.min_set = true;
    }
    if(node.contains("Max"))
    {
        allowed_values.max = node.at("Max").get<int64_t>();
        allowed_values.max_set = true;
    }
    if(node.contains("List"))
    {
        allowed_values.whitelist = node.at("List").get<std::vector<int64_t>>();
    }
    if(node.contains("Not"))
    {
        allowed_values.blacklist = node.at("Not").get<std::vector<int64_t>>();
    }
    return allowed_values;
}

inline void parse_base_attributes(base_attributes *base, nlohmann::json const &node)
{
    fill_type_and_rank(base, node);
    if(node.contains("Enum"))
    {
        base->enum_name = node.at("Enum").get<std::string>();
    }
    if(node.contains("RefClass"))
    {
        base->ref_classes = {node.at("RefClass").get<std::string>()};
    }
    if(node.contains("RefClasses"))
    {
        base->ref_classes = node.at("RefClasses").get<std::vector<std::string>>();
    }
}

inline validation_attributes parse_validation_attributes(nlohmann::json const &node)
{
    validation_attributes validation;
    if (node.contains("Pattern"))
    {
        validation.pattern = node.at("Pattern").get<std::string>();
        validation.pattern_set = true;
    }
    if (node.contains("AllowedValues"))
    {
        validation.allowed_values = parse_allowed_values_spec(node.at("AllowedValues"));
        validation.allowed_values_set = true;
    }
    if (node.contains("AllowedLength"))
    {
        validation.allowed_length = parse_allowed_values_spec(node.at("AllowedLength"));
        validation.allowed_length_set = true;
    }
    return validation;
}

inline overrideable_attributes parse_overrideable_attributes(nlohmann::json const &node)
{
    overrideable_attributes overrideables;

    overrideables.validation = parse_validation_attributes(node);

    if (node.contains("Inactive"))
    {
        overrideables.inactive = node.at("Inactive").get<bool>();
        overrideables.inactive_set = true;
    }
    if(node.contains("DefaultValue"))
    {
        overrideables.default_value = parameter_value::create_with_unknown_type(node.at("DefaultValue").dump());
    }

    return overrideables;
}

}}