//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#ifndef WAGO_CONFIG_REMOTE_LOGGING_HPP_
#define WAGO_CONFIG_REMOTE_LOGGING_HPP_

#include <nlohmann/json.hpp>
#include <string>

namespace wago::remote_logging
{

/*
Example for a json representation
{
  "state": "inactive",
  "host": "syslog.example.com",
  "port": 514
}
*/

// State constants
static constexpr const char* STATE_ACTIVE = "active";
static constexpr const char* STATE_INACTIVE = "inactive";

class cfg_remote_logging
{
public:

    /**
     * Create a `cfg_remote_logging` with values found in the config file at `config_file_path`.
     */
    static cfg_remote_logging from(std::string config_file_path);

    std::string state;
    std::string host;
    std::uint16_t port;

    void validate();
};

void from_json(const nlohmann::json& j, cfg_remote_logging& rlogging_config);
void to_json(nlohmann::json& j, const cfg_remote_logging& rlogging_config);

} // namespace wago::remote_logging
#endif // WAGO_CONFIG_REMOTE_LOGGING_HPP_
