//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project auth-service.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Implementation of CORS helper functions.
///
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "cors_handler.hpp"
#include "head_response.hpp"
//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace authserv {
namespace http {
namespace cors_handler {

std::unique_ptr<response_i> get_options_response(request_i                      &request,
                                                 std::vector<http_method> const &allowed_methods)
{
    request.add_response_header("Allow", get_allow_header(allowed_methods).c_str());
    return std::make_unique<head_response>(http_status_code::no_content);
}

void add_cors_response_headers(request_i                      &request,
                               std::vector<http_method> const &allowed_methods,
                               char const allowed_headers[],
                               char const exposed_headers[])
{
    auto origin = request.get_http_header("Origin");
    if(!origin.empty())
    {
        // NOTE: Origin is reflected back intentionally (origin reflection).
        // The upstream webserver (reverse proxy) is responsible for validating the Origin
        // against an allowed-origin list before forwarding the request.
        request.add_response_header("Vary", "Origin");
        request.add_response_header("Access-Control-Allow-Origin", origin);
        // NOTE: Max-Age of 86400 s (24 h) is aligned with the WDD
        request.add_response_header("Access-Control-Max-Age", "86400");
        request.add_response_header("Access-Control-Allow-Credentials", "true");
        request.add_response_header("Access-Control-Allow-Methods",
            get_allow_header(allowed_methods).c_str());
        request.add_response_header("Access-Control-Allow-Headers", allowed_headers);
        request.add_response_header("Access-Control-Expose-Headers", exposed_headers);
    }
}

std::string get_allow_header(std::vector<http_method> const &allowed_methods)
{
    std::string value;
    for(auto method : allowed_methods)
    {
        if (!value.empty())
        {
            value += ", ";
        }
        value += get_method_name(method);
    }
    return value;
}

} // Namespace cors_handler
} // Namespace http
} // Namespace authserv
} // Namespace wago


//---- End of source file ------------------------------------------------------
