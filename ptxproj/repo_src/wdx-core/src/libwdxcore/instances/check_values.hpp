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
///  \brief    Value validation functions.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_LIBWDXCORE_INSTANCES_CHECK_VALUES_HPP_
#define SRC_LIBWDXCORE_INSTANCES_CHECK_VALUES_HPP_

#include "wago/wdx/wdmm/parameter_definition.hpp"
#include "wago/wdx/wdmm/method_argument_definition.hpp"
#include "wago/wdx/parameter_value.hpp"
#include "wago/wdx/status_codes.hpp"
#include "utils/algo_helpers.hpp"
#include "utils/string_util.hpp"

namespace wago {
namespace wdx {

status_codes validate_and_update_value(parameter_value             &value,
                                       parameter_value_types const &definition_type,
                                       parameter_value_rank  const &definition_rank,
                                       validation_attributes const &validation);

inline status_codes validate_and_update_value(std::shared_ptr<parameter_value>        value,
                                              parameter_value_types            const &definition_type,
                                              parameter_value_rank             const &definition_rank,
                                              validation_attributes            const &validation)
{
    if(!value)
    {
        return status_codes::value_null;
    }
    return validate_and_update_value(*value, definition_type, definition_rank, validation);
}

status_codes check_and_update_enum_value(parameter_value                      &value,
                                         std::weak_ptr<enum_definition> const &enum_def,
                                         parameter_value_rank                  rank);

status_codes check_and_update_parameter_value(std::shared_ptr<parameter_value>        value,
                                              parameter_definition             const *definition);

status_codes check_and_update_parameter_value(std::shared_ptr<parameter_value>        value,
                                              method_argument_definition       const *definition);

}}

#endif // SRC_LIBWDXCORE_INSTANCES_CHECK_VALUES_HPP_
