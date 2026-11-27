//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

#include <gtest/gtest.h>

// Rename main() to avoid linker conflict with gtest's own main().
int backup_remote_logging_main(int argc, char **argv);
#define main backup_remote_logging_main
#include "backup_restore/backup_restore.cpp"
#undef main

namespace
{

char ProgramName[] = "backup_remote_logging";

std::string WriteTempBackupFile(const std::string& fileName, const std::string& content)
{
  const std::filesystem::path path = std::filesystem::temp_directory_path() / fileName;
  std::ofstream output(path);
  output << content;
  output.close();
  return path.string();
}

} // namespace

TEST(backup_restore, parse_arguments_without_command_shall_return_help)
{
  char* argv[] = {ProgramName, nullptr};

  const parsed_args args = parse_arguments(static_cast<int>(std::size(argv) - 1), argv);

  EXPECT_EQ(backup_command::help, args.command);
  EXPECT_TRUE(args.backup_path.empty());
}

TEST(backup_restore, parse_arguments_help_shall_succeed)
{
  char arg1[] = "--help";
  char* argv[] = {ProgramName, arg1, nullptr};

  const parsed_args args = parse_arguments(static_cast<int>(std::size(argv) - 1), argv);

  EXPECT_EQ(backup_command::help, args.command);
  EXPECT_TRUE(args.backup_path.empty());
}

TEST(backup_restore, parse_arguments_param_count_shall_succeed)
{
  char arg1[] = "--param-count";
  char* argv[] = {ProgramName, arg1, nullptr};

  const parsed_args args = parse_arguments(static_cast<int>(std::size(argv) - 1), argv);

  EXPECT_EQ(backup_command::param_count, args.command);
}

TEST(backup_restore, parse_arguments_param_count_with_extra_arg_shall_throw)
{
  char arg1[] = "--param-count";
  char arg2[] = "extra";
  char* argv[] = {ProgramName, arg1, arg2, nullptr};

  try
  {
    parse_arguments(static_cast<int>(std::size(argv) - 1), argv);
    FAIL() << "Expected std::invalid_argument";
  }
  catch (const std::invalid_argument& e)
  {
    EXPECT_EQ("--param-count does not accept additional arguments", std::string(e.what()));
  }
}

TEST(backup_restore, parse_arguments_save_shall_capture_path)
{
  char arg1[] = "--save";
  char arg2[] = "/tmp/backup.txt";
  char* argv[] = {ProgramName, arg1, arg2, nullptr};

  const parsed_args args = parse_arguments(static_cast<int>(std::size(argv) - 1), argv);

  EXPECT_EQ(backup_command::backup, args.command);
  EXPECT_EQ("/tmp/backup.txt", args.backup_path);
}

TEST(backup_restore, parse_arguments_save_without_path_shall_throw)
{
  char arg1[] = "--save";
  char* argv[] = {ProgramName, arg1, nullptr};

  try
  {
    parse_arguments(static_cast<int>(std::size(argv) - 1), argv);
    FAIL() << "Expected std::invalid_argument";
  }
  catch (const std::invalid_argument& e)
  {
    EXPECT_EQ("--save command requires backup file path", std::string(e.what()));
  }
}

TEST(backup_restore, parse_arguments_restore_shall_capture_path)
{
  char arg1[] = "--restore";
  char arg2[] = "/tmp/backup.txt";
  char* argv[] = {ProgramName, arg1, arg2, nullptr};

  const parsed_args args = parse_arguments(static_cast<int>(std::size(argv) - 1), argv);

  EXPECT_EQ(backup_command::restore, args.command);
  EXPECT_EQ("/tmp/backup.txt", args.backup_path);
}

TEST(backup_restore, parse_arguments_restore_without_path_shall_throw)
{
  char arg1[] = "--restore";
  char* argv[] = {ProgramName, arg1, nullptr};

  try
  {
    parse_arguments(static_cast<int>(std::size(argv) - 1), argv);
    FAIL() << "Expected std::invalid_argument";
  }
  catch (const std::invalid_argument& e)
  {
    EXPECT_EQ("--restore command requires backup file path", std::string(e.what()));
  }
}

TEST(backup_restore, parse_arguments_unknown_command_shall_throw)
{
  char arg1[] = "--bad-arg";
  char* argv[] = {ProgramName, arg1, nullptr};

  try
  {
    parse_arguments(static_cast<int>(std::size(argv) - 1), argv);
    FAIL() << "Expected std::invalid_argument";
  }
  catch (const std::invalid_argument& e)
  {
    EXPECT_EQ("Unknown command: --bad-arg", std::string(e.what()));
  }
}

TEST(backup_restore, handle_backup_missing_file_shall_throw)
{
  const std::string path = "/tmp/backup_remote_logging_missing_target_should_not_exist_98123123";
  std::filesystem::remove(path);

  try
  {
    handle_backup(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Failed to open backup file: " + path, std::string(e.what()));
  }
}

TEST(backup_restore, handle_backup_without_active_and_inactive_config_shall_throw)
{
  if (std::filesystem::exists(ACTIVE_CONFIG_FILE) || std::filesystem::exists(INACTIVE_CONFIG_FILE))
  {
    GTEST_SKIP() << "System config file exists, cannot verify missing-config test case deterministically.";
  }

  const std::string path = WriteTempBackupFile("backup_remote_logging_empty_target_for_missing_config.txt", "");
  try
  {
    handle_backup(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Missing syslog-ng remote logging configuration file", std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(backup_restore, handle_restore_missing_file_shall_throw)
{
  const std::string path = "/tmp/backup_remote_logging_missing_file_should_not_exist_98123123";

  try
  {
    handle_restore(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Failed to open backup file: " + path, std::string(e.what()));
  }
}

TEST(backup_restore, handle_restore_without_version_shall_succeed_without_changes)
{
  const std::string path = WriteTempBackupFile(
      "backup_remote_logging_missing_version.txt",
      "some.other.key=value\n"
      "remote_logging.config={\"state\":\"active\",\"host\":\"logs.example.org\",\"port\":514}\n");

  EXPECT_NO_THROW(handle_restore(path));

  std::filesystem::remove(path);
}

TEST(backup_restore, handle_restore_with_unsupported_version_shall_throw)
{
  const std::string path = WriteTempBackupFile(
      "backup_remote_logging_unsupported_version.txt",
      "remote_logging.version=2\n"
      "remote_logging.config={}\n");

  try
  {
    handle_restore(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Unsupported remote logging backup format version: 2", std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(backup_restore, handle_restore_with_missing_config_shall_throw)
{
  const std::string path = WriteTempBackupFile(
      "backup_remote_logging_missing_config.txt",
      "remote_logging.version=1\n");

  try
  {
    handle_restore(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Missing remote logging configuration within backup file", std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(backup_restore, handle_restore_with_invalid_json_shall_throw_parse_error)
{
  const std::string path = WriteTempBackupFile(
      "backup_remote_logging_invalid_json.txt",
      "remote_logging.version=1\n"
      "remote_logging.config={not-json}\n");

  EXPECT_THROW(handle_restore(path), nlohmann::json::parse_error);

  std::filesystem::remove(path);
}

TEST(backup_restore, handle_restore_with_invalid_config_payload_shall_throw)
{
  const std::string path = WriteTempBackupFile(
      "backup_remote_logging_invalid_payload.txt",
      "remote_logging.version=1\n"
      "remote_logging.config={}\n");

  try
  {
    handle_restore(path);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("parsing config: 'state' not found", std::string(e.what()));
  }

  std::filesystem::remove(path);
}
