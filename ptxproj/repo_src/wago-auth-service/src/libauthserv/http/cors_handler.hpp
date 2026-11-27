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
///  \brief    Utility functions to handle CORS requests.
///
///  \author   MaWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_LIBAUTHSERV_HTTP_CORS_HANDLER_HPP_
#define SRC_LIBAUTHSERV_HTTP_CORS_HANDLER_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/authserv/http/request_i.hpp"

#include <memory>
#include <string>
#include <vector>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace authserv {
namespace http {
namespace cors_handler {

std::unique_ptr<response_i> get_options_response(request_i                      &request,
                                                 std::vector<http_method> const &allowed_methods);
void add_cors_response_headers(request_i                      &request,
                               std::vector<http_method> const &allowed_methods,
                               char const allowed_headers[],
                               char const exposed_headers[]);
std::string get_allow_header(std::vector<http_method> const &allowed_methods);

} // Namespace cors_handler
} // Namespace http
} // Namespace authserv
} // Namespace wago


#endif // SRC_LIBAUTHSERV_HTTP_CORS_HANDLER_HPP_
//---- End of source file ------------------------------------------------------
