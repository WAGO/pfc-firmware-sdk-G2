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
///  \brief    Implementation of the APITest InstanceKey parameter provider
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "instance_key_parameter_provider.hpp"

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace apitest {

using wdx::parameter_selector;
using wdx::parameter_value;

instance_key_parameter_provider::instance_key_parameter_provider(wdx::device_selector                                       device_selector,
                                                                 parameter_id_t                                             instantiations_id,
                                                                 std::shared_ptr<parameter_value>                           instantiations_value,
                                                                 parameter_id_t                                             key_definition_id,
                                                                 std::string                                                key_prefix,
                                                                 std::map<parameter_id_t, std::shared_ptr<parameter_value>> other_initial_values)
: device_selector_m(device_selector)
, instantiations_id_m(instantiations_id)
, instantiations_value_m(std::move(instantiations_value))
, key_definition_id_m(key_definition_id)
, key_prefix_m(std::move(key_prefix))
, other_initial_values_m(std::move(other_initial_values))
{

}

instance_key_parameter_provider::~instance_key_parameter_provider() noexcept = default;

parameter_selector_response instance_key_parameter_provider::get_provided_parameters()
{
    std::vector<parameter_selector> selectors {
        parameter_selector::all_with_definition(instantiations_id_m, device_selector_m),
        parameter_selector::all_with_definition(key_definition_id_m, device_selector_m)
    };
    for (auto const &other : other_initial_values_m)
    {
        selectors.push_back(parameter_selector::all_with_definition(other.first, device_selector_m));
    }
    return parameter_selector_response(selectors);
}

future<std::vector<value_response>> instance_key_parameter_provider::get_parameter_values(std::vector<parameter_instance_id> parameter_ids)
{
    std::vector<value_response> responses;
    for (auto const &id : parameter_ids)
    {
        if (id.id == instantiations_id_m)
        {
            responses.push_back(value_response(instantiations_value_m));
        }
        else if (values_m.count(id) > 0)
        {
            // Reflect a value that was set (e.g. an instance key set during an instance reset).
            responses.push_back(value_response(values_m.at(id)));
        }
        else if (id.id == key_definition_id_m)
        {
            // Derive a distinct, stable key value per instance so that the key
            // uniquely identifies the instance it belongs to.
            responses.push_back(value_response(parameter_value::create_string(key_prefix_m + std::to_string(id.instance_id))));
        }
        else if (other_initial_values_m.count(id.id) > 0)
        {
            responses.push_back(value_response(other_initial_values_m.at(id.id)));
        }
        else
        {
            // cannot happen
            responses.push_back(value_response(wdx::status_codes::internal_error));
        }
    }
    return resolved_future(std::move(responses));
}

future<std::vector<set_parameter_response>> instance_key_parameter_provider::set_parameter_values(std::vector<value_request> value_requests)
{
    // The instance key is only writeable while the owning instance is being
    // (re)created in the same request ("instance reset"); the core rejects plain
    // writes with instance_key_not_writeable before they reach this provider.
    // Storing the instantiations and the instance parameters here keeps them in a
    // single provider, which is what allows the core to recognise the reset.
    std::vector<set_parameter_response> responses;
    responses.reserve(value_requests.size());
    for (auto const &req : value_requests)
    {
        if (req.param_id.id == instantiations_id_m)
        {
            instantiations_value_m = req.value;
        }
        else
        {
            values_m[req.param_id] = req.value;
        }
        responses.push_back(set_parameter_response(wdx::status_codes::success));
    }
    return resolved_future(std::move(responses));
}

} // Namespace apitest
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago


//---- End of source file ------------------------------------------------------
