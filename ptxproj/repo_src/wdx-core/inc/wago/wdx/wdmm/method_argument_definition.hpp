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
#ifndef INC_WAGO_WDX_WDMM_METHOD_ARGUMENT_DEFINITION_HPP_
#define INC_WAGO_WDX_WDMM_METHOD_ARGUMENT_DEFINITION_HPP_

#include "wago/wdx/wdmm/base_types.hpp"
#include "wago/wdx/parameter_value.hpp"
#include "wago/wdx/wdmm/base_definition.hpp"

#include <wc/structuring.h>

#include <string>
#include <memory>

namespace wago {
namespace wdx {
inline namespace wdmm {

struct method_argument_definition : public base_attributes
{
    WC_DEFAULT_FIVE(method_argument_definition, override)

    method_argument_definition() = default;

    std::string name;
    validation_attributes validation;
    std::shared_ptr<parameter_value> default_value;
    bool optional = false;
};

}
}
}
#endif // INC_WAGO_WDX_WDMM_METHOD_ARGUMENT_DEFINITION_HPP_
