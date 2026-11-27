//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "cfg_remote_logging.hpp"

#include <fstream>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

using namespace wago::remote_logging;


TEST(cfg_remote_logging, from_shall_succeed) {
    nlohmann::json j = R"EOF({
        "state": "active",
        "host": "myhost.example.org",
        "port": 51451
    })EOF"_json;
    cfg_remote_logging config;

    j.get_to(config);

    EXPECT_EQ("active", config.state);
    EXPECT_EQ("myhost.example.org", config.host);
    EXPECT_EQ(51451, config.port);
}

TEST(cfg_remote_logging, from_shall_throw_if_config_file_does_not_exist)
{
    try
    {
        cfg_remote_logging::from("/tmp/this_file_should_not_exist_98123123.json");
        EXPECT_TRUE(false) << "Expected exception to be thrown";
    }
    catch (const std::exception& e)
    {
        EXPECT_EQ("[json.exception.parse_error.101] parse error at line 1, column 1: attempting to parse an empty input; check that your input string or stream contains the expected JSON", ::std::string(e.what()));
    }
}

TEST(cfg_remote_logging, from_shall_throw_if_state_is_missing)
{
    nlohmann::json j = R"EOF({})EOF"_json;
    cfg_remote_logging config;
    try
    {
        j.get_to(config);
        EXPECT_TRUE(false) << "Expected exception to be thrown";
    }
    catch (const std::exception& e)
    {
        EXPECT_EQ("parsing config: 'state' not found", ::std::string(e.what()));
    }
}

TEST(cfg_remote_logging, from_shall_throw_if_host_is_missing) {
    nlohmann::json j = R"EOF({
        "state": "active"
    })EOF"_json;
    cfg_remote_logging config;
    try
    {
        j.get_to(config);
        EXPECT_TRUE(false) << "Expected exception to be thrown";
    }
    catch (const std::exception& e)
    {
        EXPECT_EQ("parsing config: 'host' not found", ::std::string(e.what()));
        EXPECT_EQ("active", config.state);
    }
}

TEST(cfg_remote_logging, from_shall_throw_if_port_is_missing) {
    nlohmann::json j = R"EOF({
        "state": "inactive",
        "host": "somehost"
    })EOF"_json;
    cfg_remote_logging config;
    try
    {
        j.get_to(config);
        EXPECT_TRUE(false) << "Expected exception to be thrown";
    }
    catch (const std::exception& e)
    {
        EXPECT_EQ("parsing config: 'port' not found", ::std::string(e.what()));
        EXPECT_EQ("inactive", config.state);
        EXPECT_EQ("somehost", config.host);
    }
}

TEST(cfg_remote_logging, validate_shall_succeed) {
    cfg_remote_logging config = {
        .state = "active",
        .host = "myhost.beispiel.de",
        .port = 54321
    };
    EXPECT_NO_THROW(config.validate());
    config.port = 65535;
    EXPECT_NO_THROW(config.validate());
}

TEST(cfg_remote_logging, validate_shall_throw) {
    cfg_remote_logging config = {
        .state = "active",
        .host = "myhost.beispiel.de",
        .port = 54321
    };
    config.state = "invalid_state";
    EXPECT_ANY_THROW(config.validate());
    config.state = "inactive";
    config.host = "";
    EXPECT_ANY_THROW(config.validate());
    config.host = "myhost.beispiel.de";
    config.port = 0;
    EXPECT_ANY_THROW(config.validate());
}