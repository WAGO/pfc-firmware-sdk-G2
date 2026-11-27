//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "cmdline_options.hpp"

#include <cstdlib>
#include <cstring>
#include <memory>
#include <stdexcept>

extern "C" char* g_uri_unescape_string(const char* escaped_string, const char* illegal_characters);

namespace wago::remote_logging
{

namespace
{

std::string decode_argument(const std::string& raw_arg)
{
  auto result_cstr = std::unique_ptr<char, decltype(std::free)*>(g_uri_unescape_string(raw_arg.c_str(), ""), std::free);
  if (result_cstr != nullptr)
  {
    return std::string{result_cstr.get()};
  }

  throw std::runtime_error("Failed to decode argument: " + raw_arg);
}

} // namespace

parsed_cli_args parse_cli_args(int argc, char **argv)
{
  if (argc < 2)
  {
    throw std::runtime_error("No command provided");
  }

  const std::string command = decode_argument(argv[1]);
  if (command == "--help")
  {
    if (argc != 2)
    {
      throw std::runtime_error("Invalid parameter combination: --help does not accept additional arguments");
    }

    return parsed_cli_args{cli_command::help, false, {}};
  }

  if (command == "get")
  {
    parsed_cli_args args;
    args.command = cli_command::get;

    for (int i = 2; i < argc; ++i)
    {
      const std::string option = decode_argument(argv[i]);

      if (option == "--json")
      {
        if (args.json_output)
        {
          throw std::runtime_error("Invalid parameter combination: --json specified multiple times");
        }

        args.json_output = true;
      }
      else
      {
        throw std::runtime_error(std::string("Unknown option for get: ") + option);
      }
    }

    return args;
  }

  if (command == "set")
  {
    if (argc < 3)
    {
      throw std::runtime_error("No property/value arguments provided for set");
    }

    parsed_cli_args args;
    args.command = cli_command::set;

    for (int i = 2; i < argc; ++i)
    {
      const std::string option = decode_argument(argv[i]);

      if (option == "--json")
      {
        throw std::runtime_error("Invalid parameter combination: --json is only valid with get");
      }

      const std::string::size_type separator = option.find('=');
      if ((separator == std::string::npos) || (separator == 0))
      {
        throw std::runtime_error(std::string("Invalid argument for set: ") + option);
      }

      args.set_arguments.push_back(option);
    }

    return args;
  }

  throw std::runtime_error(std::string("Unknown command: ") + command);
}

} // namespace wago::remote_logging
