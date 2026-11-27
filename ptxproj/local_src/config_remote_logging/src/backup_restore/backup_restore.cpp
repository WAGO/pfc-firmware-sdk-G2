//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <filesystem>
#include <fstream>
#include <nlohmann/json.hpp>

#include "cfg_remote_logging.hpp"
#include "syslogng_utils.hpp"

namespace fs = std::filesystem;

using namespace wago::remote_logging;

namespace
{
  constexpr const char* BACKUP_KEY_REMOTE_LOGGING_VERSION = "remote_logging.version=";
  constexpr const char* BACKUP_KEY_REMOTE_LOGGING_CONFIG = "remote_logging.config=";
  constexpr const char* REMOTE_LOGGING_FORMAT_VERSION = "1";
}

static void ShowHelpText(void)
{
  const std::string help_text = {R"(
      Usage: backup_remote_logging --help
             backup_remote_logging --param-count
             backup_remote_logging --save <backup-path>
             backup_remote_logging --restore <backup-path>

      Supported commands:
        --help          Display this help message
        --param-count   Display number of supported operations
        --save          Backup remote logging configuration to specified backup file
        --restore       Restore remote logging configuration from backup file
      )"};

  std::cout << help_text;
}

enum class backup_command
{
  help,
  backup,
  restore,
  param_count,
};

struct parsed_args
{
  backup_command command = backup_command::help;
  std::string backup_path;
};

static parsed_args parse_arguments(int argc, char **argv)
{
  parsed_args args;
  if (argc < 2) {
    args.command = backup_command::help;
    return args;
  }

  std::string cmd = argv[1];

  if (cmd == "--help") {
    args.command = backup_command::help;
  } else if (cmd == "--param-count") {
    if (argc != 2) {
      throw std::invalid_argument("--param-count does not accept additional arguments");
    }
    args.command = backup_command::param_count;
  } else if (cmd == "--save") {
    if (argc >= 3) {
      args.command = backup_command::backup;
      args.backup_path = argv[2];
    } else {
      throw std::invalid_argument("--save command requires backup file path");
    }
  } else if (cmd == "--restore") {
    args.command = backup_command::restore;
    if (argc >= 3) {
      args.backup_path = argv[2];
    } else {
      throw std::invalid_argument("--restore command requires backup file path");
    }
  } else {
    throw std::invalid_argument("Unknown command: " + cmd);
  }

  return args;
}

static void handle_backup(const std::string &backup_path)
{
  ::std::ifstream in_stream(backup_path);
  if (not in_stream.good())
  {
    throw std::runtime_error("Failed to open backup file: " + backup_path);
  }
  in_stream.close();

  cfg_remote_logging config;
  if (fs::exists(ACTIVE_CONFIG_FILE)) {
    config = ParseSyslogNgConfig(ACTIVE_CONFIG_FILE, STATE_ACTIVE);
  } else if (fs::exists(INACTIVE_CONFIG_FILE)) {
    config = ParseSyslogNgConfig(INACTIVE_CONFIG_FILE, STATE_INACTIVE);
  } else {
    throw std::runtime_error("Missing syslog-ng remote logging configuration file");
  }

  // Convert to JSON
  nlohmann::json data_json = config;
  
  // Write backup file with key-value format
  std::ofstream backup_file(backup_path, std::ios::app);
  if (!backup_file.good()) {
    throw std::runtime_error("Failed to open backup file: " + backup_path);
  }
  backup_file << BACKUP_KEY_REMOTE_LOGGING_VERSION << REMOTE_LOGGING_FORMAT_VERSION << std::endl;
  backup_file << BACKUP_KEY_REMOTE_LOGGING_CONFIG << data_json.dump() << std::endl;
  backup_file.close();
}

static void handle_restore(const std::string &backup_path)
{
  ::std::ifstream backup_file(backup_path);
  if (!backup_file.good()) {
    throw std::runtime_error("Failed to open backup file: " + backup_path);
  }

  std::string version;
  std::string jsonConfig;
  std::string line;
  while (std::getline(backup_file, line))
  {
    if (line.compare(0, std::strlen(BACKUP_KEY_REMOTE_LOGGING_VERSION), BACKUP_KEY_REMOTE_LOGGING_VERSION) == 0)
    {
      version = line.substr(std::strlen(BACKUP_KEY_REMOTE_LOGGING_VERSION));
        continue;
    }

    if (line.compare(0, std::strlen(BACKUP_KEY_REMOTE_LOGGING_CONFIG), BACKUP_KEY_REMOTE_LOGGING_CONFIG) == 0)
    {
      jsonConfig = line.substr(std::strlen(BACKUP_KEY_REMOTE_LOGGING_CONFIG));
        continue;
    }

    if (!version.empty() && !jsonConfig.empty())
    {
        break; // Found both, no need to continue reading
    }
  }
  backup_file.close();

  if (version.empty())
  {
    return; // Missing version indicates backup from the firmware without remote logging support
  }

  if (version != REMOTE_LOGGING_FORMAT_VERSION)
  {
    throw std::runtime_error("Unsupported remote logging backup format version: " + version);
  }

  if (jsonConfig.empty())
  {
    throw std::runtime_error("Missing remote logging configuration within backup file");
  }

  cfg_remote_logging config;
  nlohmann::json::parse(jsonConfig).get_to(config);
  config.validate();
  ApplyConfigToSyslogNg(config);
}

int main(int argc, char **argv)
{
  try
  {
    parsed_args args = parse_arguments(argc, argv);
    if (args.command == backup_command::help) {
      ShowHelpText();
      ::std::exit(0);
    }

    if (args.command == backup_command::param_count) {
      std::cout << 3 << std::endl;
      ::std::exit(0);
    }

    if (args.command == backup_command::backup) {
      handle_backup(args.backup_path);
      ::std::exit(0);
    }

    if (args.command == backup_command::restore) {
      handle_restore(args.backup_path);
      ::std::exit(0);
    }
  }
  catch (const std::exception &e)
  {
    ::std::cerr << e.what() << std::endl;
    ::std::exit(1);
  }

  return 0;
}
