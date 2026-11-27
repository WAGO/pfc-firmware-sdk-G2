//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project wdx-core.
//
// Copyright (c) 2025-2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Implementation of device related REST-API operations.
///
///  \author   PEn:  WAGO GmbH & Co. KG
///  \author   MaHe: WAGO GmbH & Co. KG
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "rest/operation.hpp"
#include "utils.hpp"
#include "call_core_frontend.hpp"

#include "wda_ipc/representation.hpp"

#include <wc/log.h>

#include <algorithm>
#include <iterator>

//------------------------------------------------------------------------------
// operation implementation
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace wda {
namespace rest {

namespace {
constexpr char const * const kbus_related_feature = "LocalbusMasterKBus";
// FIXME: The RLB has been removed from the WDM 1.0.0 finally.
//        As a workaround, we'll add the API test feature as marker for a RLB test collection.
constexpr char const * const rlb_related_feature  = "APITest";

future<std::vector<std::vector<std::string>>> get_subdevice_collection_names_for_devices(wago::wdx::wda::rest::frontend_i &core_frontend, std::vector<wdx::device_response> device_responses);
// Note: The flag 'throw_on_error' should only be used for single device retrieval (e.g. in get_device),
// for multiple device retrieval (e.g. get_all_devices) errors for individual devices should be ignored.
future<std::vector<std::vector<std::string>>> get_subdevice_collection_names_for_devices(wago::wdx::wda::rest::frontend_i &core_frontend, std::vector<wdx::device_id> device_ids, bool throw_on_error = false);
future<std::vector<std::string>> get_subdevice_collection_names(wago::wdx::wda::rest::frontend_i &core_frontend, wdx::device_id device_id);
}

future<unique_ptr<response_i>> operation::get_all_devices(operation_i *operation, std::shared_ptr<request> req)
{
    WC_DEBUG_LOG(string("Operation called: ") + __func__);

    // Get pagination parameters
    unsigned page_limit;
    unsigned page_offset;
    req->get_pagination_parameters(page_limit, page_offset);

    auto resp_promise = std::make_shared<promise<unique_ptr<response_i>>>();
    WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation: get_all_devices");
    auto pending_core_response = operation->get_service_frontend().get_all_devices();
    pending_core_response.set_notifier([
        resp_promise,
        &serializer = req->get_serializer(),
        base_path   = req->get_request_uri().get_path(),
        query       = req->get_request_uri().get_query(),
        doc_link    = req->get_doc_link(),
        page_limit,
        page_offset,
        &core_frontend = operation->get_service_frontend()
    ] (wdx::device_collection_response && collection_response) {
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_all_devices");
        auto collection_future = get_subdevice_collection_names_for_devices(core_frontend, collection_response.devices);
        collection_future.set_exception_notifier([resp_promise](auto &&e)
        {
            resp_promise->set_exception(e);
        });
        collection_future.set_notifier([&serializer,
                                         base_path,
                                         query ,
                                         doc_link,
                                         resp_promise,
                                         page_limit,
                                         page_offset,
                                         &devices = collection_response.devices](std::vector<std::vector<std::string>> collection_names_for_devices){
            WC_ASSERT(collection_names_for_devices.size() == devices.size());
            vector<device_resource> all_devices;
            for(std::size_t i = 0; i < devices.size(); ++i)
            {
                auto const &core_device = devices[i];
                std::map<string, basic_relationship> relationships;
                if(!collection_names_for_devices[i].empty())
                {
                    relationships.emplace("subdevices", basic_relationship({
                        {"related", base_path + "/" + wda_ipc::to_string(core_device.id) + "/subdevices"}
                    }));
                }
                all_devices.push_back(device_resource(core_device, relationships, {
                    {"self", base_path + "/" + wda_ipc::to_string(core_device.id)}
                }));
            }
 
            // Create document
            vector<device_resource> paged_devices = apply_paging(all_devices, page_limit, page_offset);
            if(all_devices.size() > std::numeric_limits<unsigned>::max())
            {
                const char* error_msg = "Internal error: devices count exceeds supported range.";
                WC_FAIL(error_msg);
                throw http_exception(error_msg, http_status_code::internal_server_error);
            }
            unsigned total_devices = static_cast<unsigned>(all_devices.size());
            device_collection_document device_topology(base_path, query, {{"doc", doc_link}}, std::move(paged_devices), page_offset, page_limit, total_devices);
            unique_ptr<response_i> resp = std::make_unique<response<device_collection_document>>(http_status_code::ok, serializer, std::move(device_topology));
            resp_promise->set_value(std::move(resp));
        });
    });
    pending_core_response.set_exception_notifier([resp_promise](auto e) {
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_all_devices");
        resp_promise->set_exception(e);
    });
    return resp_promise->get_future();
}

future<unique_ptr<response_i>> operation::get_device(operation_i *operation, std::shared_ptr<request> req)
{
    WC_DEBUG_LOG(string("Operation called: ") + __func__);

    // Check device ID
    if(!req->has_path_parameter(path_param_device_id))
    {
        throw http_exception("No valid device ID given.", http_status_code::internal_server_error);
    }
    auto           device_path = req->get_path_parameter(path_param_device_id);
    wdx::device_id device;
    try
    {
        device = wda_ipc::from_string<wdx::device_id>(device_path);
    }
    catch(...)
    {
        throw http_exception("Unknown device ID.", http_status_code::not_found);
    }

    // Avoid confusion about prepared but inactive or special device collections on external API
    // Whitelist official local bus device collections and headstation (in root collection 0)
    // TODO: Remove RLB from whitelist
    if(    (device.device_collection_id != wdx::device_collections::rlb)
        && (device.device_collection_id != wdx::device_collections::kbus)
        && (device != wdx::device_id::headstation))
    {
        wdx::device_response workaround_response;
        workaround_response.status = core_status_code::unknown_device_collection;
        core_error error(workaround_response, device);
        throw core_exception(error);
    }

    auto resp_promise = std::make_shared<promise<unique_ptr<response_i>>>();
    WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation: get_device");
    auto pending_core_response = operation->get_service_frontend().get_device(device);
    pending_core_response.set_notifier([resp_promise,
                                        &serializer = req->get_serializer(),
                                        base_path   = req->get_request_uri().get_path(),
                                        query       = req->get_request_uri().get_query(),
                                        doc_link    = req->get_doc_link(),
                                        device,
                                        &core_frontend = operation->get_service_frontend()
                                    ]
                                       (auto && core_response) {
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_device");
        try
        {
            verify_core_response(core_response, device);

            auto collection_future = get_subdevice_collection_names(core_frontend, device);
            collection_future.set_exception_notifier([resp_promise](auto &&e)
            {
                resp_promise->set_exception(e);
            });
            collection_future.set_notifier([&serializer,
                                              base_path,
                                              query ,
                                              doc_link,
                                              resp_promise,
                                              core_response](std::vector<std::string> collection_names){
                device_resource core_device_resource(core_response);
                if(!collection_names.empty())
                {
                    core_device_resource = device_resource(core_response, {
                        {"subdevices", basic_relationship({
                                {"related", base_path + "/subdevices"}
                        })}
                    });
                }
                // Create document
                device_document document(base_path, query, {{"doc", doc_link}}, std::move(core_device_resource));
                std::unique_ptr<response_i> resp = std::make_unique<response<device_document>>(http_status_code::ok, serializer, std::move(document));
                resp_promise->set_value(std::move(resp));
            });
        }
        catch(...)
        {
            resp_promise->set_exception(std::current_exception());
        }
    });
    pending_core_response.set_exception_notifier([resp_promise](auto e) {
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_device");
        resp_promise->set_exception(e);
    });
    return resp_promise->get_future();
}

future<unique_ptr<response_i>> operation::get_subdevices_object(operation_i *operation, std::shared_ptr<request> req)
{
    WC_DEBUG_LOG(string("Operation called: ") + __func__);

    // Check device ID
    if(!req->has_path_parameter(path_param_device_id))
    {
        throw http_exception("No valid device ID given.", http_status_code::internal_server_error);
    }
    auto           device_path = req->get_path_parameter(path_param_device_id);
    wdx::device_id device;
    try
    {
        device = wda_ipc::from_string<wdx::device_id>(device_path);
    }
    catch(...)
    {
        throw http_exception("Unknown device ID.", http_status_code::not_found);
    }

    auto resp_promise = std::make_shared<promise<unique_ptr<response_i>>>();

    auto collection_future = get_subdevice_collection_names(operation->get_service_frontend(), device);
    collection_future.set_exception_notifier([resp_promise, device_path](auto &&e)
    {
        try {
            std::rethrow_exception(e);
        } catch(core_exception const &ce) {
            auto rewrapped = core_exception(core_error(ce.get_core_status_code(), "", 0,
                "subdevices", "", true, "device", device_path));
            resp_promise->set_exception(std::make_exception_ptr(rewrapped));
        } catch(...) {
            resp_promise->set_exception(e);
        }
    });
    collection_future.set_notifier([&serializer = req->get_serializer(),
                                      base_path  = req->get_request_uri().get_path(),
                                      query      = req->get_request_uri().get_query(),
                                      doc_link   = req->get_doc_link(),
                                      device,
                                      device_path,
                                      resp_promise](std::vector<std::string> collection_names){
        try
        {
            auto device_id_str = wda_ipc::to_string(device);
            if( collection_names.empty())
            {
                // Check for valid device to serve best matching error response
                http_exception exception("Device with ID \"" + device_id_str + "\" has no subdevices.", http_status_code::not_found);
                resp_promise->set_exception(std::make_exception_ptr(exception));
            }
            else
            {
                std::map<std::string, basic_relationship> collection_relationships;
                for(auto const & deviceCollectionName : collection_names)
                {
                    collection_relationships.insert(
                        {deviceCollectionName, basic_relationship({
                            {"related", base_path + "/" + deviceCollectionName}
                        })}
                    );
                }
                // need to provide self link
                std::map<std::string, std::string> data_links = {
                    {"self", "/wda/devices/" + device_id_str + "/subdevices"}
                };
                generic_resource subdevices_resource("subdevices", device_id_str, nullptr, collection_relationships, data_links);

                // Create document
                generic_document document(base_path, query, {{"doc", doc_link}}, std::move(subdevices_resource));
                std::unique_ptr<response_i> resp = std::make_unique<response<generic_document>>(http_status_code::ok, serializer, std::move(document));
                resp_promise->set_value(std::move(resp));
            }
        }
        catch(...)
        {
            resp_promise->set_exception(std::current_exception());
        }
    });

    return resp_promise->get_future();
}

future<unique_ptr<response_i>> operation::get_subdevices_by_collection_name(operation_i *operation, std::shared_ptr<request> req)
{
    WC_DEBUG_LOG(string("Operation called: ") + __func__);

    // Check device ID
    if(!req->has_path_parameter(path_param_device_id))
    {
        throw http_exception("No valid device ID given.", http_status_code::internal_server_error);
    }
    std::string device_path = req->get_path_parameter(path_param_device_id);
    wdx::device_id device;
    try
    {
        device = wda_ipc::from_string<wdx::device_id>(device_path);
    }
    catch(...)
    {
        throw http_exception(std::string("Unknown device ID."), http_status_code::not_found);
    }

    // Get collection name
    if(!req->has_path_parameter(path_param_collection_name))
    {
        throw http_exception("No valid collection name given.", http_status_code::internal_server_error);
    }
    string collection_name = req->get_path_parameter(path_param_collection_name);
    std::transform(collection_name.begin(), collection_name.end(), collection_name.begin(), [](unsigned char c){
        return std::tolower(c);
    });

    // Get pagination parameters
    unsigned page_limit;
    unsigned page_offset;
    req->get_pagination_parameters(page_limit, page_offset);

    auto resp_promise = std::make_shared<promise<unique_ptr<response_i>>>();

    auto collection_future = get_subdevice_collection_names(operation->get_service_frontend(), device);
    collection_future.set_exception_notifier([resp_promise, collection_name, device_path](auto &&e)
    {
        try {
            std::rethrow_exception(e);
        } catch(core_exception const &ce) {
            auto rewrapped = core_exception(core_error(ce.get_core_status_code(), "", 0,
                "device collection", collection_name, true, "device", device_path));
            resp_promise->set_exception(std::make_exception_ptr(rewrapped));
        } catch(...) {
            resp_promise->set_exception(e);
        }
    });
    collection_future.set_notifier([ resp_promise,
                                    &core_frontend=operation->get_service_frontend(),
                                    &serializer=req->get_serializer(),
                                      errors_as_attributes=req->get_errors_as_data_attributes_parameter(),
                                      base_path=req->get_request_uri().get_path(),
                                      query=req->get_request_uri().get_query(),
                                      doc_link=req->get_doc_link(),
                                      collection_name,
                                      device_path,
                                      device,
                                      page_limit,
                                      page_offset](std::vector<std::string> collection_names){
        try
        {
            bool collection_available = std::find(collection_names.begin(), collection_names.end(), collection_name) != collection_names.end();
            if( !collection_available )
            {
                auto collection_exception = core_exception(core_error(core_status_code::unknown_device_collection, "", 0,
                                                                        "device collection", collection_name, true,
                                                                        "device", device_path));
                resp_promise->set_exception(std::make_exception_ptr(collection_exception));
            }
            else
            {
                auto core_response_handler = [
                        &serializer,
                        base_path,
                        query,
                        doc_link,
                        page_limit,
                        page_offset,
                        device
                ] (wdx::device_collection_response && collection_response) {
                    verify_core_response(collection_response, device);

                    vector<device_resource> all_devices;
                    // Note: In practice, we don't have nested subdevices (bus modules with subordinate devices),
                    // so we don't need to recursively check if each device has subdevices.
                    for(auto const &core_device : collection_response.devices)
                    {
                        all_devices.push_back(device_resource(core_device, {}, {
                            {"self", "/wda/devices/" + wda_ipc::to_string(core_device.id)}
                        }));
                    }

                    // Create document
                    vector<device_resource> paged_devices = apply_paging(all_devices, page_limit, page_offset);
                    if(all_devices.size() > std::numeric_limits<unsigned>::max())
                    {
                        const char* error_msg = "Internal error: devices count exceeds supported range.";
                        WC_FAIL(error_msg);
                        throw http_exception(error_msg, http_status_code::internal_server_error);
                    }
                    unsigned total_devices = static_cast<unsigned>(all_devices.size());
                    device_collection_document device_topology(base_path, query, {{ "doc", doc_link }}, std::move(paged_devices), page_offset, page_limit, total_devices);
                    std::unique_ptr<response_i> resp = std::make_unique<response<device_collection_document>>(http_status_code::ok, serializer, std::move(device_topology));
                    return resp;
                };

                auto get_subdevices = CALL_CORE_FRONTEND(core_frontend,
                                                         get_subdevices_by_collection_name,
                                                         std::move(core_response_handler),
                                                         collection_name);

                get_subdevices.set_notifier([resp_promise] (unique_ptr<response_i> &&resp) {
                    resp_promise->set_value(std::move(resp));
                });
                get_subdevices.set_exception_notifier([resp_promise] (auto e) {
                    resp_promise->set_exception(e);
                });
            }
        }
        catch(...)
        {
            resp_promise->set_exception(std::current_exception());
        }
    });

    return resp_promise->get_future();
}

future<unique_ptr<response_i>> operation::redirect_headstation(operation_i *, std::shared_ptr<request> req)
{
    WC_DEBUG_LOG(string("Operation called: ") + __func__);

    std::unique_ptr<response_i> resp = simple_redirect(req->get_method(),
                                                       req->get_request_uri().as_string(),
                                                       short_headstation, short_headstation_target);
    return resolved_future(std::move(resp));
}

namespace {
future<std::vector<std::vector<std::string>>> get_subdevice_collection_names_for_devices(wago::wdx::wda::rest::frontend_i &core_frontend, std::vector<wdx::device_response> device_responses)
{
    std::vector<wdx::device_id> devices;
    std::transform(device_responses.begin(), device_responses.end(), std::back_inserter(devices), [](const wdx::device_response &response){
        return response.id;
    });
    return get_subdevice_collection_names_for_devices(core_frontend, devices);
}
future<std::vector<std::vector<std::string>>> get_subdevice_collection_names_for_devices(wago::wdx::wda::rest::frontend_i &core_frontend, std::vector<wdx::device_id> device_ids, bool throw_on_error)
{
    auto resp_promise = std::make_shared<promise<std::vector<std::vector<std::string>>>>();

    std::vector<std::string> devices;
    std::transform(device_ids.begin(), device_ids.end(), std::back_inserter(devices), [](const wdx::device_id &id){
        return wda_ipc::to_string(id);
    });

    WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation: get_features");
    auto subdevice_collections_future = core_frontend.get_features(devices);
    subdevice_collections_future.set_notifier([resp_promise, device_ids, throw_on_error](std::vector<wdx::feature_list_response> feature_lists){
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_features");
        WC_ASSERT(feature_lists.size() == device_ids.size()); // we requested features for exactly the number of devices

        std::vector<std::vector<std::string>> device_collections_for_features;
        for(std::size_t i = 0; i < feature_lists.size(); ++i)
        {
            auto const & feature_list = feature_lists[i];
            if(throw_on_error && feature_list.has_error())
            {
                resp_promise->set_exception(std::make_exception_ptr(
                    core_exception(core_error(feature_list, device_ids[i]))));
                return;
            }
            std::vector<std::string> device_collections;
            for(auto const & feature : feature_list.features)
            {
                std::string feature_name = feature.name;
                if(feature_name == kbus_related_feature)
                {
                    device_collections.emplace_back("kbus");
                }
                else if(feature_name == rlb_related_feature)
                {
                    device_collections.emplace_back("rlb");
                }
            }
            device_collections_for_features.emplace_back(std::move(device_collections));
        }
        resp_promise->set_value(std::move(device_collections_for_features));
    });

    subdevice_collections_future.set_exception_notifier([resp_promise](auto &&e)
    {
        WC_TRACE_SET_MARKER(for_route(trace_route::rest_api_call), "Core operation done: get_features");
        resp_promise->set_exception(e);
    });

    return resp_promise->get_future();
}

future<std::vector<std::string>> get_subdevice_collection_names(wago::wdx::wda::rest::frontend_i &core_frontend, wdx::device_id device_id)
{
    auto resp_promise = std::make_shared<promise<std::vector<std::string>>>();

    bool throw_on_error = true; // for single device retrieval
    auto subdevice_collections_future = get_subdevice_collection_names_for_devices(core_frontend, {device_id}, throw_on_error);
    subdevice_collections_future.set_notifier([resp_promise](std::vector<std::vector<std::string>> device_collection_lists){
        WC_ASSERT(device_collection_lists.size() == 1); // we requested features for exactly one device
        std::vector<std::string> device_collections = std::move(device_collection_lists.front());
        resp_promise->set_value(std::move(device_collections));
    });

    subdevice_collections_future.set_exception_notifier([resp_promise](auto &&e)
    {
        resp_promise->set_exception(e);
    });

    return resp_promise->get_future();
}
}

} // Namespace rest
} // Namespace wda
} // Namespace wdx
} // Namespace wago

//---- End of source file ------------------------------------------------------
