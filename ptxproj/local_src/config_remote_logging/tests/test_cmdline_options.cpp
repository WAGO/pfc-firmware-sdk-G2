//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "cmdline_options.hpp"

#include <stdexcept>

#include <gtest/gtest.h>

using namespace wago::remote_logging;

TEST(cmdline_options, parse_help_shall_succeed)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "--help";
    char *argv[] = {arg0, arg1};

    const parsed_cli_args args = parse_cli_args(2, argv);

    EXPECT_EQ(cli_command::help, args.command);
    EXPECT_FALSE(args.json_output);
    EXPECT_TRUE(args.set_arguments.empty());
}

TEST(cmdline_options, parse_help_shall_decode_command)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "%2D%2Dhelp";
    char *argv[] = {arg0, arg1};

    const parsed_cli_args args = parse_cli_args(2, argv);

    EXPECT_EQ(cli_command::help, args.command);
    EXPECT_FALSE(args.json_output);
    EXPECT_TRUE(args.set_arguments.empty());
}

TEST(cmdline_options, parse_get_with_json_shall_succeed)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "get";
    char arg2[] = "--json";
    char *argv[] = {arg0, arg1, arg2};

    const parsed_cli_args args = parse_cli_args(3, argv);

    EXPECT_EQ(cli_command::get, args.command);
    EXPECT_TRUE(args.json_output);
    EXPECT_TRUE(args.set_arguments.empty());
}

TEST(cmdline_options, parse_get_shall_decode_json_option)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "get";
    char arg2[] = "%2D%2Djson";
    char *argv[] = {arg0, arg1, arg2};

    const parsed_cli_args args = parse_cli_args(3, argv);

    EXPECT_EQ(cli_command::get, args.command);
    EXPECT_TRUE(args.json_output);
    EXPECT_TRUE(args.set_arguments.empty());
}

TEST(cmdline_options, parse_invalid_get_combination_shall_throw)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "get";
    char arg2[] = "state=active";
    char *argv[] = {arg0, arg1, arg2};

    EXPECT_THROW(parse_cli_args(3, argv), std::runtime_error);
}

TEST(cmdline_options, parse_set_with_properties_shall_succeed)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "set";
    char arg2[] = "state=active";
    char arg3[] = "port=514";
    char *argv[] = {arg0, arg1, arg2, arg3};

    const parsed_cli_args args = parse_cli_args(4, argv);

    EXPECT_EQ(cli_command::set, args.command);
    EXPECT_FALSE(args.json_output);
    ASSERT_EQ(2u, args.set_arguments.size());
    EXPECT_EQ("state=active", args.set_arguments[0]);
    EXPECT_EQ("port=514", args.set_arguments[1]);
}

TEST(cmdline_options, parse_set_shall_decode_url_encoded_values)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "set";
    char arg2[] = "host=my%20collector.example.org";
    char arg3[] = "state=active";
    char *argv[] = {arg0, arg1, arg2, arg3};

    const parsed_cli_args args = parse_cli_args(4, argv);

    EXPECT_EQ(cli_command::set, args.command);
    ASSERT_EQ(2u, args.set_arguments.size());
    EXPECT_EQ("host=my collector.example.org", args.set_arguments[0]);
    EXPECT_EQ("state=active", args.set_arguments[1]);
}

TEST(cmdline_options, parse_set_shall_throw_for_invalid_url_encoding)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "set";
    char arg2[] = "host=%2G";
    char *argv[] = {arg0, arg1, arg2};

    try
    {
        parse_cli_args(3, argv);
        FAIL() << "Expected std::runtime_error";
    }
    catch (const std::runtime_error& e)
    {
        EXPECT_EQ("Failed to decode argument: host=%2G", std::string(e.what()));
    }
}

TEST(cmdline_options, parse_invalid_set_combination_with_json_shall_throw)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "set";
    char arg2[] = "--json";
    char *argv[] = {arg0, arg1, arg2};

    EXPECT_THROW(parse_cli_args(3, argv), std::runtime_error);
}

TEST(cmdline_options, parse_missing_command_shall_throw)
{
    char arg0[] = "config_remote_logging";
    char *argv[] = {arg0};

    EXPECT_THROW(parse_cli_args(1, argv), std::runtime_error);
}

TEST(cmdline_options, parse_shall_throw_for_invalid_url_encoding_in_command)
{
    char arg0[] = "config_remote_logging";
    char arg1[] = "%2G";
    char *argv[] = {arg0, arg1};

    try
    {
        parse_cli_args(2, argv);
        FAIL() << "Expected std::runtime_error";
    }
    catch (const std::runtime_error& e)
    {
        EXPECT_EQ("Failed to decode argument: %2G", std::string(e.what()));
    }
}

