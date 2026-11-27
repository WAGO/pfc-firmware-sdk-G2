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
///  \brief    APITest provider for a dynamic class with an InstanceKey parameter
///
///            Serves the whole class from a single provider: the instantiations
///            parameter, the parameter marked as InstanceKey (with a distinct,
///            read-only value per instance derived from the instance id) and any
///            further instance parameters. Keeping them in one provider is
///            required so that the core can recognize the "instance reset" case,
///            in which the instance key becomes writeable (WDMM >= 1.2).
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_APITEST_INSTANCE_KEY_PARAMETER_PROVIDER_HPP_
#define SRC_APITEST_INSTANCE_KEY_PARAMETER_PROVIDER_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include <wago/wdx/base_parameter_provider.hpp>

#include <map>
#include <memory>
#include <string>
#include <wc/structuring.h>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace apitest {

using wdx::base_parameter_provider;
using wdx::device_selector;
using wdx::parameter_id_t;
using wdx::parameter_selector_response;
using wdx::parameter_instance_id;
using wdx::parameter_value;
using wdx::value_response;
using wdx::value_request;
using wdx::set_parameter_response;

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------
class instance_key_parameter_provider final : public base_parameter_provider
{
WC_DISBALE_CLASS_COPY_ASSIGN_AND_MOVE_ASSIGN(instance_key_parameter_provider)
private:
    device_selector                                                   device_selector_m;
    parameter_id_t                                                    instantiations_id_m;
    std::shared_ptr<parameter_value>                                  instantiations_value_m;
    parameter_id_t                                                    key_definition_id_m;
    std::string                                                       key_prefix_m;
    std::map<parameter_id_t, std::shared_ptr<parameter_value>>        other_initial_values_m;
    std::map<parameter_instance_id, std::shared_ptr<parameter_value>> values_m;

public:
    instance_key_parameter_provider(device_selector                                            device_selector,
                                    parameter_id_t                                             instantiations_id,
                                    std::shared_ptr<parameter_value>                           instantiations_value,
                                    parameter_id_t                                             key_definition_id,
                                    std::string                                                key_prefix,
                                    std::map<parameter_id_t, std::shared_ptr<parameter_value>> other_initial_values);
    ~instance_key_parameter_provider() noexcept override;

    parameter_selector_response get_provided_parameters() override;
    future<std::vector<value_response>> get_parameter_values(std::vector<parameter_instance_id> parameter_ids) override;
    future<std::vector<set_parameter_response>> set_parameter_values(std::vector<value_request> value_requests) override;
};

} // Namespace apitest
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago


#endif // SRC_APITEST_INSTANCE_KEY_PARAMETER_PROVIDER_HPP_

//---- End of source file ------------------------------------------------------
