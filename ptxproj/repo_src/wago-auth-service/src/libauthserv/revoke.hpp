//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project auth-service.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Revoke endpoint of the WEB-API frontend.
///
///  \author   MWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_LIBAUTHSERV_REVOKE_HPP_
#define SRC_LIBAUTHSERV_REVOKE_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace authserv {

class oauth_token_handler_i;
class settings_store_i;
namespace http {
class request_i;
}

void process_revoke_request(http::request_i             &request,
                            oauth_token_handler_i       &token_handler,
                            settings_store_i      const &settings_store);


} // Namespace authserv
} // Namespace wago


#endif // SRC_LIBAUTHSERV_REVOKE_HPP_
//---- End of source file ------------------------------------------------------
