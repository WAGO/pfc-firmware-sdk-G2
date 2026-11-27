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
///  \brief    Implementation of the revoke endpoint.
///
///  \author   MWi: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "revoke.hpp"
#include "definitions.hpp"
#include "oauth_error.hpp"
#include "system_abstraction.hpp"
#include "http/head_response.hpp"

#include "wago/authserv/http/request_i.hpp"
#include "wago/authserv/oauth_token_handler_i.hpp"
#include "wago/authserv/settings_store_i.hpp"

#include <wc/log.h>

#include <stdexcept>
#include <random>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace authserv {

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------
namespace {

std::random_device dev; // parasoft-suppress CERT_CPP-ERR58-a-2 CERT_CPP-ERR50-f-3 "Exception or termination is accepted"
std::mt19937 rng_revoke(dev()); // parasoft-suppress CERT_CPP-ERR58-a-2 CERT_CPP-ERR50-f-3 "Exception is not thrown in the use case"
std::uniform_int_distribution<std::mt19937::result_type> dist100(150,250); // parasoft-suppress CERT_CPP-ERR58-a-2 CERT_CPP-ERR50-f-3 "No knwon exceptions"
//Any unexcpected exception in the init code will be noticed in the correspondig unit-tests.
}

void process_revoke_request(http::request_i             &request,
                            oauth_token_handler_i       &token_handler,
                            settings_store_i      const &settings_store)
{
    try
    {
        bool const has_token = request.has_form_parameter(form_param_token);
        bool const has_client_id = request.has_form_parameter(form_param_client_id);
        if(has_token && has_client_id)
        {
            std::string const client_id = request.get_form_parameter(form_param_client_id);
            if(!settings_store.client_exists(client_id))
            {
                std::string const log_client_id = client_id.length() > max_client_id_log_length ?
                                                    client_id.substr(0, max_client_id_log_length) + "[...]" :
                                                    client_id;
                wc_log(log_level_t::warning, "Got token request with an invalid client ID \"" + log_client_id + "\"");
                throw oauth_error(oauth_error::error_type::invalid_client, "Invalid \"client_id\" parameter");
            }
            sal::system_clock::get_instance().sleep_for(dist100(rng_revoke));
            std::string const token = request.get_form_parameter(form_param_token);
            auto const result = token_handler.basic_check_token(token);
            if(!result.valid || result.expired)
            {
                wc_log(log_level_t::notice, "Got revoke request with invalid token" +
                                            std::string(result.expired ? " (expired)" : ""));
            }
            else
            {
                token_handler.revoke_token(token);
                if(result.client_id != client_id)
                {
                    wc_log(log_level_t::warning, "Got revoke request for token with client ID \"" + result.client_id + "\" instead of \"" + client_id + "\"");
                }
                wc_log(log_level_t::info, "Successfully revoked token");
            }
            request.respond(http::head_response(http::http_status_code::ok));
            return;
        }
        wc_log(log_level_t::warning, "Got revoke request without token or client ID parameter");
        throw oauth_error(oauth_error::error_type::invalid_request,
                          "Missing \"token\" or \"client_id\" parameter");
    }
    catch(oauth_error const &e)
    {
        wc_log(log_level_t::warning, std::string("OAuth error in revoke request: ") + e.what());
        request.respond(e.get_as_document());
    }
    catch(...)
    {
        wc_log(log_level_t::error, "Caught unexpected exception on revoke request");
        request.respond(http::head_response(http::http_status_code::internal_server_error));
    }
}

} // Namespace authserv
} // Namespace wago


//---- End of source file ------------------------------------------------------
