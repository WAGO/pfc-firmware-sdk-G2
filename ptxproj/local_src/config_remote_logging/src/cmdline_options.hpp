//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#ifndef WAGO_CONFIG_REMOTE_LOGGING_CMDLINE_OPTIONS_HPP_
#define WAGO_CONFIG_REMOTE_LOGGING_CMDLINE_OPTIONS_HPP_

#include <string>
#include <vector>

namespace wago::remote_logging
{

enum class cli_command
{
  help,
  get,
  set,
};

struct parsed_cli_args
{
  cli_command command = cli_command::help;
  bool json_output = false;
  std::vector<std::string> set_arguments;
};

parsed_cli_args parse_cli_args(int argc, char **argv);

} // namespace wago::remote_logging

#endif // WAGO_CONFIG_REMOTE_LOGGING_CMDLINE_OPTIONS_HPP_
