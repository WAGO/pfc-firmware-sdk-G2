//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "cfg_remote_logging.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <fstream>
#include <limits>
#include <string>

namespace wago::remote_logging
{

namespace
{

std::uint16_t parse_as_uint16(const nlohmann::json& j, const std::string& key)
{
    std::int32_t result = 0;
    try {
        j.at(key).get_to(result);
    } catch (nlohmann::json::out_of_range&) {
        throw std::runtime_error("parsing config: '" + key + "' not found");
    }

    if (result < std::numeric_limits<uint16_t>::min() || result > std::numeric_limits<uint16_t>::max()) {
        throw std::runtime_error("parsing config: '" + key + "' value is out of valid range");
    }

    return static_cast<uint16_t>(result);
}

std::string parse_as_string( const nlohmann::json& json_data, const std::string& field_name) {
    std::string result;
    try {
        json_data.at(field_name).get_to(result);
    } catch (nlohmann::json::out_of_range&) {
        throw std::runtime_error("parsing config: '" + field_name + "' not found");
    }

    return result;
}

} // namespace

cfg_remote_logging cfg_remote_logging::from(std::string config_file_path)
{
    std::ifstream file_stream(config_file_path);
    nlohmann::json data = nlohmann::json::parse(file_stream);
    cfg_remote_logging config;
    data.get_to(config);
	config.validate();
    return config;
}

void cfg_remote_logging::validate()
{
	if (state != STATE_ACTIVE && state != STATE_INACTIVE) {
		throw std::runtime_error("config validation: 'state' value is invalid");
	}

	if (host.empty()) {
		throw std::runtime_error("config validation: 'host' value is empty");
	}

	if (port < 1 || port > std::numeric_limits<uint16_t>::max()) {
		throw std::runtime_error("config validation: 'port' value is out of valid range");
	}
}

void from_json(const nlohmann::json& j, cfg_remote_logging& config)
{
	config.state = parse_as_string(j, "state");
	config.host = parse_as_string(j, "host");
	config.port = parse_as_uint16(j, "port");
}

void to_json(nlohmann::json& j, const cfg_remote_logging& config)
{
    j = nlohmann::json{{"state", config.state},
					   {"host", config.host},
					   {"port", config.port}};
}

} // namespace wago::remote_logging
