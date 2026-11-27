//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#ifndef WAGO_CONFIG_REMOTE_LOGGING_SYSLOGNG_UTILS_HPP_
#define WAGO_CONFIG_REMOTE_LOGGING_SYSLOGNG_UTILS_HPP_

#include "cfg_remote_logging.hpp"
#include <string>

namespace wago::remote_logging
{

// Configuration file paths
static constexpr const char* ACTIVE_CONFIG_FILE = "/etc/syslog-ng.conf.d/remote_logging.conf";
static constexpr const char* INACTIVE_CONFIG_FILE = "/etc/syslog-ng.conf.d/remote_logging.conf.inactive";

/**
 * Remove comments from a line (everything from '#' onwards)
 * 
 * @param line The line to process
 * @return Line without comments
 */
std::string StripComments(const std::string &line);

/**
 * Parse syslog-ng configuration file and extract remote logging settings
 * 
 * @param path Path to the configuration file
 * @param state The state to assign ("active" or "inactive")
 * @return Parsed cfg_remote_logging configuration
 * @throws std::runtime_error if file cannot be opened or parsed
 */
cfg_remote_logging ParseSyslogNgConfig(const std::string &path, const std::string &state);

/**
 * Generate syslog-ng configuration content from cfg_remote_logging
 * 
 * @param config The configuration to generate
 * @return Configuration content as string
 */
std::string GenerateSyslogNgConfigContent(const cfg_remote_logging &config);

/**
 * Write configuration file to active/inactive target and reload syslog-ng when needed
 *
 * @param config The validated configuration to apply
 * @throws std::runtime_error on write/rename/reload errors
 */
void ApplyConfigToSyslogNg(cfg_remote_logging &config);

} // namespace wago::remote_logging

#endif // WAGO_CONFIG_REMOTE_LOGGING_SYSLOGNG_UTILS_HPP_
