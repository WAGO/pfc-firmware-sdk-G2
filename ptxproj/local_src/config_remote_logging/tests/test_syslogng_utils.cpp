//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include <filesystem>
#include <fstream>
#include <string>

#include <gtest/gtest.h>

#include "syslogng_utils.hpp"

using namespace wago::remote_logging;

namespace {

std::string WriteTempSyslogConfig(const std::string& fileName, const std::string& content)
{
  const std::filesystem::path path = std::filesystem::temp_directory_path() / fileName;
  std::ofstream output(path);
  output << content;
  output.close();
  return path.string();
}

} // namespace

TEST(syslogng_utils, ParseSyslogNgConfig_shall_extract_host_and_port)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_ok.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"logs.example.org\"\n"
      "    port(10514)\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n");

  const cfg_remote_logging cfg = ParseSyslogNgConfig(path, STATE_ACTIVE);

  EXPECT_EQ(STATE_ACTIVE, cfg.state);
  EXPECT_EQ("logs.example.org", cfg.host);
  EXPECT_EQ(10514, cfg.port);

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_throw_for_invalid_port)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_bad_port.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"logs.example.org\"\n"
      "    port(99999)\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n");

  try
  {
    ParseSyslogNgConfig(path, "inactive");
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ(std::string("Invalid port number in config file: ") + path, std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_throw_when_host_is_missing)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_missing_host.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "    port(10514)\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n");

  try
  {
    ParseSyslogNgConfig(path, STATE_ACTIVE);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("config validation: 'host' value is empty", std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_throw_when_port_is_missing)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_missing_port.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"logs.example.org\"\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n");

  try
  {
    ParseSyslogNgConfig(path, STATE_ACTIVE);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("config validation: 'port' value is out of valid range", std::string(e.what()));
  }

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_ignore_noise_and_order_variations)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_with_noise.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "  transport(\"udp\")\n"
      "  template(\"not-the-host\")\n"
      "  network(\"collector.example.org\"\n"
      "    port(1514)\n"
      "  );\n"
      "};\n");

  const cfg_remote_logging cfg = ParseSyslogNgConfig(path, "inactive");

  EXPECT_EQ("collector.example.org", cfg.host);
  EXPECT_EQ(1514, cfg.port);

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_ignore_commented_out_configuration)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_with_commented_config.conf",
      "# destination d_remote_log_server_supported_by_wago {\n"
      "#   network(\"commented.example.org\"\n"
      "#     port(9999)\n"
      "#     transport(\"udp\")\n"
      "#   );\n"
      "# };\n"
      "\n"
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"active.example.org\"\n"
      "    port(514)\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n");

  const cfg_remote_logging cfg = ParseSyslogNgConfig(path, STATE_ACTIVE);

  EXPECT_EQ("active.example.org", cfg.host);
  EXPECT_EQ(514, cfg.port);

  std::filesystem::remove(path);
}

TEST(syslogng_utils, ParseSyslogNgConfig_shall_ignore_inline_comments)
{
  const std::string path = WriteTempSyslogConfig(
      "config_remote_logging_parse_with_inline_comments.conf",
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"logs.example.org\" # comment here\n"
      "    port(1514) # another comment\n"
      "    transport(\"udp\") # transport comment\n"
      "  );\n"
      "};\n");

  const cfg_remote_logging cfg = ParseSyslogNgConfig(path, "inactive");

  EXPECT_EQ("logs.example.org", cfg.host);
  EXPECT_EQ(1514, cfg.port);

  std::filesystem::remove(path);
}

TEST(syslogng_utils, GenerateSyslogNgConfigContent_shall_write_network_host_on_same_line)
{
  const cfg_remote_logging cfg = {
      .state = STATE_ACTIVE,
      .host = "syslog.example.com",
      .port = 514,
  };

  const std::string content = GenerateSyslogNgConfigContent(cfg);
  const std::string expected =
      "# auto-generated file\n"
      "# do not edit manually, otherwise remote logging may stop working\n\n"
      "destination d_remote_log_server_supported_by_wago {\n"
      "  network(\"syslog.example.com\"\n"
      "    port(514)\n"
      "    transport(\"udp\")\n"
      "  );\n"
      "};\n\n"
      "log {\n"
      "  source(s_early);\n"
      "  source(s_local);\n"
      "  source(s_kernellog);\n"
      "  source(s_udp);\n"
      "  destination(d_remote_log_server_supported_by_wago);\n"
      "};\n";

  EXPECT_EQ(expected, content);
}

TEST(syslogng_utils, StripComments_shall_remove_hash_and_everything_after)
{
  EXPECT_EQ("  network(\"logs.example.org\" ", StripComments("  network(\"logs.example.org\" # this is a comment"));
  EXPECT_EQ("  port(514) ", StripComments("  port(514) # port comment"));
  EXPECT_EQ("destination d_remote_log_server_supported_by_wago { ", StripComments("destination d_remote_log_server_supported_by_wago { # destination comment"));
}

TEST(syslogng_utils, StripComments_shall_return_full_line_when_no_comment)
{
  std::string line = "  network(\"logs.example.org\"";
  EXPECT_EQ(line, StripComments(line));
  line = "  port(514)";
  EXPECT_EQ(line, StripComments(line));
  line = "";
  EXPECT_EQ(line, StripComments(line));
}

TEST(syslogng_utils, strip_comments_shall_return_empty_for_full_comment_line)
{
  EXPECT_EQ("", StripComments("# this is a full comment line"));
  EXPECT_EQ("", StripComments("#comment"));
}
