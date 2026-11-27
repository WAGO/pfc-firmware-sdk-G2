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

#ifndef INC_WAGO_WDX_WDMM_PARAMETER_DEFINITION_HPP_
#define INC_WAGO_WDX_WDMM_PARAMETER_DEFINITION_HPP_

#include "wago/wdx/wdmm/base_types.hpp"
#include "wago/wdx/wdmm/base_definition.hpp"

#include <wc/structuring.h>

#include <cstdint>
#include <string>
#include <memory>

namespace wago {
namespace wdx {

class parameter_value;

inline namespace wdmm {

struct class_definition;
struct feature_definition;
struct method_definition;

struct parameter_definition : public base_attributes
{
    WC_DEFAULT_FIVE(parameter_definition, override)

    parameter_definition() = default;

    parameter_id_t id;
    std::string path;
    bool only_online;
    bool user_setting;
    bool writeable;
    bool instance_key = false;
    std::weak_ptr<feature_definition> feature_def; // will be resolved during model loading
    std::weak_ptr<class_definition> class_def; // will be resolved during model loading
    overrideable_attributes overrideables;
    bool is_beta       = false; // will be determined by feature_def->is_beta
    bool is_deprecated = false; // will be determined by feature_def->is_deprecated
    bool is_process_variable = false; // indicates if this parameter is a process variable

    // TODO: other attributes.
    // When adding an non-overridable attribute, search the project for `only_online` to find places to augment
    // When adding an overridable attribute, search the project for `writeable` (case-insensitive) to find places to augment
};

}
}
}

#endif // INC_WAGO_WDX_WDMM_PARAMETER_DEFINITION_HPP_
