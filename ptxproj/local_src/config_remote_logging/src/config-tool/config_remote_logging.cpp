//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "cfg_remote_logging.hpp"
#include "cmdline_options.hpp"
#include "syslogng_utils.hpp"

#include <cstring>
#include <cctype>
#include <cerrno>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <charconv>

using namespace wago::remote_logging;

static void ShowHelpText(void)
{
  const ::std::string help_text = {R"(
      Usage: config_remote_logging get
             config_remote_logging get --json
             config_remote_logging set property1=value1 [property2=value2 ...]
             config_remote_logging --help
      
      Supported properties:
        state=active|inactive
        host=<server-name-or-ip>
        port=<1..65535>
      )"};

  ::std::cout << help_text;
}

static bool FileExists(const std::string &path)
{
  auto ec = std::error_code{};
  const auto s = std::filesystem::status(path, ec);
  return !ec && std::filesystem::is_regular_file(s);
}

static cfg_remote_logging LoadSyslogNgConfigAndValidate()
{
  if (FileExists(ACTIVE_CONFIG_FILE))
  {
    return ParseSyslogNgConfig(ACTIVE_CONFIG_FILE, STATE_ACTIVE);
  }
  else if (FileExists(INACTIVE_CONFIG_FILE))
  {
    return ParseSyslogNgConfig(INACTIVE_CONFIG_FILE, STATE_INACTIVE);
  }

  throw std::runtime_error("Failed to determine remote logging config source");
}

static void PrintToStdout(const cfg_remote_logging &cfg, const bool asJson)
{
  if (asJson)
  {
    const nlohmann::json jsonConfig = cfg;
    ::std::cout << jsonConfig.dump();
  }
  else
  {
    ::std::ostringstream ss;
    ss << "state=" << cfg.state << std::endl;
    ss << "host=" << cfg.host << std::endl;
    ss << "port=" << cfg.port << std::endl;
    ::std::cout << ss.str();
  }
}

static void ApplyArgument(const std::string &arg, cfg_remote_logging &cfg)
{
  ::std::string property;
  ::std::string value;
  ::std::string::size_type sep = arg.find('=');
  if (sep == ::std::string::npos)
  {
    throw std::runtime_error(::std::string("Invalid argument: ") + arg + " (expected property=value)");
  }

  property = arg.substr(0, sep);
  value = arg.substr(sep + 1);
  if (property.empty())
  {
    throw std::runtime_error(::std::string("Invalid argument: ") + arg + " (property is empty)");
    return;
  }

  if (property == "state")
  {
    cfg.state = value;
    return;
  }

  if (property == "host")
  {
    cfg.host = value;
    return;
  }

  if (property == "port")
  {
    uint16_t portValue;
    auto [ptr, ec] = ::std::from_chars(value.data(),
                                    value.data() + value.size(),
                                    portValue);
    if ((ec == std::errc{}) && (ptr == (value.data() + value.size())))
    {
      cfg.port = portValue;
      return;
    }

    throw std::runtime_error(::std::string("Invalid port number: ") + value);
  }

  throw std::runtime_error(::std::string("Invalid property: ") + property);
}

int main(int argc, char **argv)
{
  try
  {
    parsed_cli_args parsedArgs = parse_cli_args(argc, argv);
    if (parsedArgs.command == cli_command::help)
    {
      ShowHelpText();
      ::std::exit(0);
    }

    if (parsedArgs.command == cli_command::get)
    {
        const cfg_remote_logging config = LoadSyslogNgConfigAndValidate();
        PrintToStdout(config, parsedArgs.json_output);
        ::std::exit(0);
    }

    if (parsedArgs.command == cli_command::set)
    {
      cfg_remote_logging config = LoadSyslogNgConfigAndValidate();
      for (const std::string &arg : parsedArgs.set_arguments)
      {
        ApplyArgument(arg, config);
      }

      config.validate();
      ApplyConfigToSyslogNg(config);
      ::std::exit(0);
    }
  }
  catch (const std::exception &e)
  {
    ::std::ofstream last_error;
    last_error.open("/tmp/last_error.txt");
    if (last_error.good()) {
      last_error << e.what();
      last_error.flush();
      last_error.close();
    }
    ::std::exit(1);
  }

  return 0;
}
