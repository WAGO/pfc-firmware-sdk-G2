//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include <string>

#include <gtest/gtest.h>

// Rename main() to avoid linker conflict with gtest's own main()
int config_remote_logging_main(int argc, char **argv);
#define main config_remote_logging_main
#include "config-tool/config_remote_logging.cpp"
#undef main

TEST(config_remote_logging, ApplyArgument_shall_apply_host_without_decoding)
{
  cfg_remote_logging cfg = {.state = "", .host = "initial", .port = 0};

  ApplyArgument("host=my collector.example.org", cfg);

  EXPECT_EQ("my collector.example.org", cfg.host);
  EXPECT_EQ("", cfg.state);
  EXPECT_EQ(0, cfg.port);
}

TEST(config_remote_logging, ApplyArgument_shall_throw_for_unknown_key)
{
  cfg_remote_logging cfg;
  try
  {
    ApplyArgument("foo=bar", cfg);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Invalid property: foo", std::string(e.what()));
  }
}

TEST(config_remote_logging, ApplyArgument_shall_throw_for_non_numeric_port_suffix)
{
  cfg_remote_logging cfg;
  try
  {
    ApplyArgument("port=514abc", cfg);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Invalid port number: 514abc", std::string(e.what()));
  }
}

TEST(config_remote_logging, ApplyArgument_shall_accept_port_boundaries)
{
  cfg_remote_logging cfg = {
      .state = STATE_ACTIVE,
      .host = "logs.example.org",
      .port = 514,
  };

  EXPECT_NO_THROW(ApplyArgument("port=1", cfg));
  EXPECT_EQ(1, cfg.port);

  EXPECT_NO_THROW(ApplyArgument("port=65535", cfg));
  EXPECT_EQ(65535, cfg.port);
}

TEST(config_remote_logging, ApplyArgument_shall_reject_port_out_of_range)
{
  cfg_remote_logging cfg = {
      .state = STATE_ACTIVE,
      .host = "logs.example.org",
      .port = 514,
  };

  try
  {
    ApplyArgument("port=65536", cfg);
    FAIL() << "Expected std::runtime_error";
  }
  catch (const std::runtime_error& e)
  {
    EXPECT_EQ("Invalid port number: 65536", std::string(e.what()));
  }
}

TEST(config_remote_logging, ApplyArgument_with_port_zero_shall_fail_validation)
{
  cfg_remote_logging cfg = {
      .state = STATE_ACTIVE,
      .host = "logs.example.org",
      .port = 514,
  };

  EXPECT_NO_THROW(ApplyArgument("port=0", cfg));
  EXPECT_EQ(0, cfg.port);
}
