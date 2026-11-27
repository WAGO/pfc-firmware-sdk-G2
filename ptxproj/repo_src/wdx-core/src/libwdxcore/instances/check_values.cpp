//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project wdx-core.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Value validation functions.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#include "check_values.hpp"
#include "wago/wdx/parameter_exception.hpp"

#include <wc/assertion.h>
#include <wc/log.h>

#include <regex>

namespace wago {
namespace wdx {


// TODO: Allow not only status code as result, but also error messages
status_codes check_and_update_parameter_value_special(parameter_value            &value,
                                                      parameter_definition const &definition,
                                                      parameter_value_rank const &rank);


status_codes validate_and_update_value(parameter_value             &value,
                                       parameter_value_types const &definition_type,
                                       parameter_value_rank  const &definition_rank,
                                       validation_attributes const &validation)
{
    if(value.get_type() == parameter_value_types::unknown)
    {
        try
        {
            value.set_type_internal(definition_type, definition_rank);
        }
        catch(...)
        {
            return status_codes::wrong_value_representation;
        }
    }
    else if(value.get_type() != definition_type || (value.get_rank() != definition_rank))
    {
        return status_codes::wrong_value_type;
    }

    if(definition_rank == parameter_value_rank::array)
    {
        auto items = value.get_items();
        if(validation.allowed_length_set)
        {
            if(!validation.allowed_length.is_valid(items.size()))
            {
                // TODO: distinguish between different validation errors
                return status_codes::invalid_value;
            }
        }

        status_codes status = status_codes::no_error_yet;
        for(auto& item : items)
        {
            status = validate_and_update_value(item, definition_type, parameter_value_rank::scalar, validation);
            if(has_error(status)) break;
        }
        if(!has_error(status))
        {
            value = parameter_value(std::move(items), value.get_type());
        }
        return status;
    }

    // check if ParameterValue can actually perform the native type Getter
    try
    {
        switch (value.get_type())
        {
        case parameter_value_types::string:
            value.get_string();
            break;
        case parameter_value_types::boolean:
            value.get_boolean();
            break;
        case parameter_value_types::float32:
            value.get_float32();
            break;
        case parameter_value_types::float64:
            value.get_float64();
            break;
        case parameter_value_types::bytes:
            value.get_bytes();
            break;
        case parameter_value_types::uint8:
            value.get_uint8();
            break;
        case parameter_value_types::uint16:
            value.get_uint16();
            break;
        case parameter_value_types::uint32:
            value.get_uint32();
            break;
        case parameter_value_types::uint64:
            value.get_uint64();
            break;
        case parameter_value_types::int8:
            value.get_int8();
            break;
        case parameter_value_types::int16:
            value.get_int16();
            break;
        case parameter_value_types::int32:
            value.get_int32();
            break;
        case parameter_value_types::int64:
            value.get_int64();
            break;
        case parameter_value_types::instance_ref:
            value.get_instance_ref();
            break;
        case parameter_value_types::instance_identity_ref:
            value.get_instance_identity_ref();
            break;
        case parameter_value_types::enum_member:
            if(!value.is_enum_stored_as_name())
            {
                value.get_enum_value();
            }
            else
            {
                value.get_enum_name();
            }
            break;
        case parameter_value_types::file_id:
            value.get_file_id();
            break;
        case parameter_value_types::ipv4address:
            value.get_ipv4address();
            break;
        case parameter_value_types::instantiations:
            value.get_instantiations();
            break;

        default:
            break;
        }
    }
    catch(parameter_exception&)
    {
        return status_codes::wrong_value_representation;
    }
    catch(...)
    {
        return status_codes::internal_error;
    }

    if(!validation.pattern.empty() && definition_type == parameter_value_types::string)
    {
        std::string val = value.get_string();
        auto regex = std::regex(validation.pattern, std::regex_constants::ECMAScript);
        std::smatch m;
        if(!std::regex_match(val, m, regex))
        {
            return status_codes::wrong_value_pattern;
        }
    }
    if(definition_type == parameter_value_types::ipv4address)
    {
        auto val = value.get_ipv4address();
        auto regex = std::regex("^(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)\\.(25[0-5]|2[0-4][0-9]|[01]?[0-9][0-9]?)$", std::regex_constants::ECMAScript); // http://www.ipregex.com/
        std::smatch m;
        if(!std::regex_match(val, m, regex))
        {
            return status_codes::wrong_value_representation;
        }
    }
    if(validation.allowed_values_set)
    {
        if(!value.is_numeric_value_allowed(validation.allowed_values))
        {
            return status_codes::invalid_value;
        }
    }

    return status_codes::no_error_yet;
}

status_codes check_and_update_enum_value(parameter_value                      &value,
                                         std::weak_ptr<enum_definition> const &enum_def,
                                         parameter_value_rank                  rank)
{
    if(value.get_type() == parameter_value_types::enum_member)
    {
        if(rank == parameter_value_rank::array)
        {
            auto items = value.get_items();
            status_codes status = status_codes::no_error_yet;
            for(auto& item : items)
            {
                status = check_and_update_enum_value(item, enum_def, parameter_value_rank::scalar);
                if(has_error(status)) break;
            }
            if(!has_error(status))
            {
                value = parameter_value(std::move(items), value.get_type());
            }
            return status;
        }

        if(enum_def.expired())
        {
            return status_codes::value_not_possible;
        }
        else if(value.is_enum_stored_as_name())
        {
            // Resolve enum member string name to numeric ID
            auto name = value.get_enum_name();
            bool enum_member_found = false;
            auto locked_enum_def = enum_def.lock();
            if(locked_enum_def == nullptr) {
                wc_log(log_level_t::error, "Failed to get enum definition for enum");
                return status_codes::internal_error;
            }
            for(auto const& member : locked_enum_def->members)
            {
                if(to_lower_copy(member.name) == to_lower_copy(name))
                {
                    enum_member_found = true;
                    value = parameter_value((uint64_t)member.id, value.get_type(), member.name);
                    break;
                }
            }
            if(!enum_member_found)
            {
                return status_codes::value_not_possible;
            }
        }
        else
        {
            auto val = value.get_enum_value();

            bool enum_member_found = false;
            auto locked_enum_def = enum_def.lock();
            if(locked_enum_def == nullptr) {
                wc_log(log_level_t::error, "Failed to get enum definition for enum");
                return status_codes::internal_error;
            }
            for(auto const& member : locked_enum_def->members)
            {
                if(member.id == val)
                {
                    enum_member_found = true;
                    // add string value to parameter value
                    value = parameter_value((uint64_t)val, value.get_type(), member.name);
                    break;
                }
            }
            if(!enum_member_found)
            {
                return status_codes::value_not_possible;
            }
        }
    }

    return status_codes::no_error_yet;
}

status_codes check_and_update_parameter_value(std::shared_ptr<parameter_value>        value,
                                              parameter_definition             const *definition)
{
    WC_ASSERT_RETURN(definition != nullptr, status_codes::internal_error);
    auto status = validate_and_update_value(value, definition->value_type, definition->value_rank, definition->overrideables.validation);
    if(has_error(status))
    {
        return status;
    }
    return check_and_update_parameter_value_special(*value, *definition, definition->value_rank);
}

status_codes check_and_update_instance_identity_ref_value(
    parameter_value &value,
    std::vector<std::weak_ptr<class_definition>> const &ref_classes_def,
    std::string const &definition_name)
{
    std::string const ref_to_check = value.get_instance_identity_ref();
    if(!ref_to_check.empty())
    {
        bool              base_path_allowed = false;
        std::string       canonical_base_path;
        size_t      const last_slash_pos    = ref_to_check.find_last_of("/");
        if(    (last_slash_pos == std::string::npos)            // No slash at all
            || (last_slash_pos == 0)                            // No base path
            || (last_slash_pos == (ref_to_check.length() - 1))) // No instance number
        {
            wc_log(log_level_t::notice, "Identity reference has invalid format\".");
            return status_codes::invalid_value;
        }

        std::string const ref_base_path = to_lower_copy(ref_to_check.substr(0, last_slash_pos));
        for(auto allowed_class : ref_classes_def)
        {
            if(allowed_class.expired())
            {
                continue;
            }
            if(to_lower_copy(allowed_class.lock()->base_path) == ref_base_path)
            {
                base_path_allowed = true;
                canonical_base_path = allowed_class.lock()->base_path;
                break;
            }
        }
        if(!base_path_allowed)
        {
            wc_log(log_level_t::notice, "Invalid identity reference: Base path \"" + ref_base_path +
                                        "\" is not allowed for reference \"" + definition_name + "\".");
            return status_codes::invalid_value;
        }

        std::string const ref_instance_no_raw = ref_to_check.substr(last_slash_pos + 1);
        try
        {
            size_t stoul_pos = 0;
            auto const ref_instance_no = std::stoul(ref_instance_no_raw, &stoul_pos);
            if(    (ref_instance_no > instance_id_max)
                || (stoul_pos != ref_instance_no_raw.length()))
            {
                wc_log(log_level_t::notice, "Invalid identity reference: Instance number invalid.");
                return status_codes::invalid_value;
            }
        }
        catch(const std::exception& e)
        {
            wc_log(log_level_t::notice, "Invalid identity reference: Instance number invalid.");
            return status_codes::invalid_value;
        }

        // Canonicalize: normalize the base path casing to match the definition
        value = parameter_value(canonical_base_path + "/" + ref_instance_no_raw,
                                parameter_value_types::instance_identity_ref);
    }
    return status_codes::no_error_yet;
}

status_codes check_and_update_instance_identity_ref_value(
    parameter_value &value,
    std::vector<std::weak_ptr<class_definition>> const &ref_classes_def,
    parameter_value_rank const &rank,
    std::string const &definition_name)
{
    if(rank == parameter_value_rank::array)
    {
        status_codes status = status_codes::no_error_yet;
        auto items = value.get_items();
        for(auto& item : items)
        {
            status = check_and_update_instance_identity_ref_value(item, ref_classes_def, definition_name);
            if(has_error(status)) break;
        }
        if(!has_error(status))
        {
            value = parameter_value(std::move(items), parameter_value_types::instance_identity_ref);
        }
        return status;
    }
    return check_and_update_instance_identity_ref_value(value, ref_classes_def, definition_name);
}

status_codes check_and_update_parameter_value(std::shared_ptr<parameter_value>        value,
                                              method_argument_definition       const *definition)
{
    WC_ASSERT_RETURN(definition != nullptr, status_codes::internal_error);
    auto status = validate_and_update_value(value, definition->value_type, definition->value_rank, definition->validation);
    if(has_error(status))
    {
        return status;
    }
    status = check_and_update_enum_value(*value, definition->enum_def, definition->value_rank);
    if(has_error(status))
    {
        return status;
    }
    if(definition->value_type == parameter_value_types::instance_identity_ref)
    {
        status = check_and_update_instance_identity_ref_value(*value, definition->ref_classes_def,
                                                              definition->value_rank, definition->name);
        if(has_error(status))
        {
            return status;
        }
    }
    return status_codes::no_error_yet;
}

status_codes check_and_update_parameter_value_special(parameter_value            &value,
                                                      parameter_definition const &definition,
                                                      parameter_value_rank const &rank)
{
    if(rank == parameter_value_rank::array)
    {
        status_codes status = status_codes::no_error_yet;
        auto items = value.get_items();
        for(auto& item : items)
        {
            status = check_and_update_parameter_value_special(item, definition, parameter_value_rank::scalar);
            if(has_error(status)) break;
        }
        if(!has_error(status))
        {
            value = parameter_value(std::move(items), definition.value_type);
        }
        return status;
    }

    auto status = check_and_update_enum_value(value, definition.enum_def, parameter_value_rank::scalar);
    if(has_error(status))
    {
        return status;
    }
    if(definition.value_type == parameter_value_types::instance_ref)
    {
        if((definition.ref_classes_def.size() == 0) || definition.ref_classes_def.at(0).expired())
        {
            return status_codes::value_not_possible;
        }
        else
        {
            value.get_instance_ref();
        }
    }
    else if(definition.value_type == parameter_value_types::instance_identity_ref)
    {
        return check_and_update_instance_identity_ref_value(value, definition.ref_classes_def, definition.path);
    }
    else if(definition.value_type == parameter_value_types::instantiations)
    {
        // This is the place where we could place additional checks for instantiations.
        // Currently we do not need any.
    }

    return status_codes::no_error_yet;
}

}
}
