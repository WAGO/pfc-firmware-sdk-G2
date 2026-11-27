//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#include "syslogng_utils.hpp"
#include <cstdlib>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <charconv>
#include <limits>
#include <cctype>
#include <cstring>
#include <sstream>

namespace wago::remote_logging
{

static bool FileExists(const std::string &path)
{
  auto ec = std::error_code{};
  const auto s = std::filesystem::status(path, ec);
  return !ec && std::filesystem::is_regular_file(s);
}

// Removes comments (everything from '#' onwards) from a line
std::string StripComments(const std::string &line)
{
  const std::string::size_type commentPos = line.find('#');
  if (commentPos != std::string::npos) {
    return line.substr(0, commentPos);
  }
  return line;
}

cfg_remote_logging ParseSyslogNgConfig(const std::string &path, const std::string &state)
{
  std::ifstream input(path.c_str());
  if (!input.good()) {
    throw std::runtime_error("Failed to open: " + path);
  }

  cfg_remote_logging config = {.state = state, .host = "", .port = 0};
  std::string line;
  while (std::getline(input, line)) {
    // Skip comment lines and remove inline comments
    const std::string activeLine = StripComments(line);

    if (config.host.empty()) {
      const std::string::size_type networkStart = activeLine.find("network(");
      if (networkStart != std::string::npos) {
        const std::string::size_type firstQuote = activeLine.find('"', networkStart);
        const std::string::size_type secondQuote = activeLine.find('"', firstQuote + 1);
        if ((firstQuote != std::string::npos) && (secondQuote != std::string::npos)) {
          config.host = activeLine.substr(firstQuote + 1, secondQuote - firstQuote - 1);
        }
      }
    }

    if (config.port == 0) {
      const std::string::size_type portStart = activeLine.find("port(");
      const bool isStandalonePortToken =
          (portStart != std::string::npos)
          && ((portStart == 0)
              || !std::isalnum(static_cast<unsigned char>(activeLine[portStart - 1])));
      if (isStandalonePortToken) {
        const std::string::size_type valueStart = portStart + std::strlen("port(");
        const std::string::size_type valueEnd = activeLine.find(')', valueStart);
        if (valueEnd != std::string::npos) {
          const std::string value = activeLine.substr(valueStart, valueEnd - valueStart);
          std::uint32_t parsedPort = 0;
          const auto [ptr, ec] = std::from_chars(value.data(), value.data() + value.size(), parsedPort);
          if ((ec == std::errc{}) && (ptr == (value.data() + value.size())) && (parsedPort >= 1U)
              && (parsedPort <= std::numeric_limits<std::uint16_t>::max())) {
            config.port = static_cast<std::uint16_t>(parsedPort);
          } else {
            throw std::runtime_error("Invalid port number in config file: " + path);
          }
        }
      }
    }

    if (!config.host.empty() && config.port != 0) {
      break; // found required values, no need to continue parsing
    }
  }

  config.validate();
  return config;
}

std::string GenerateSyslogNgConfigContent(const cfg_remote_logging &config)
{
  std::ostringstream ss;
  ss << "# auto-generated file\n";
  ss << "# do not edit manually, otherwise remote logging may stop working\n";
  ss << "\n";
  ss << "destination d_remote_log_server_supported_by_wago {\n";
  ss << "  network(\"" << config.host << "\"\n";
  ss << "    port(" << config.port << ")\n";
  ss << "    transport(\"udp\")\n";
  ss << "  );\n";
  ss << "};\n\n";
  ss << "log {\n";
  ss << "  source(s_early);\n";
  ss << "  source(s_local);\n";
  ss << "  source(s_kernellog);\n";
  ss << "  source(s_udp);\n";
  ss << "  destination(d_remote_log_server_supported_by_wago);\n";
  ss << "};\n";
  return ss.str();
}

void ApplyConfigToSyslogNg(cfg_remote_logging &config)
{
  bool activeBefore = FileExists(ACTIVE_CONFIG_FILE);
  const std::string newContent = GenerateSyslogNgConfigContent(config);
  std::string tempFile = std::string(ACTIVE_CONFIG_FILE);
  std::string finalFile = std::string(INACTIVE_CONFIG_FILE);
  if (config.state == STATE_ACTIVE)
  {
    tempFile = std::string(INACTIVE_CONFIG_FILE);
    finalFile = std::string(ACTIVE_CONFIG_FILE);
  }

  {
    std::ofstream ofs(tempFile, std::ios::out | std::ios::trunc);
    ofs << newContent;
    if (!ofs)
    {
      throw std::runtime_error("write failed: " + tempFile);
    }
  }

  if (std::rename(tempFile.c_str(), finalFile.c_str()) != 0)
  {
    throw std::runtime_error("rename failed: " + tempFile + " -> " + finalFile);
  }

  bool activeAfter = FileExists(ACTIVE_CONFIG_FILE);
  if (activeAfter || (activeBefore && !activeAfter))
  {
    const int result = std::system("/etc/init.d/syslog-ng reload >/dev/null 2>&1");
    if (result != 0)
    {
      throw std::runtime_error("Failed to reload syslog-ng with result: " + std::to_string(result));
    }
  }
}

} // namespace wago::remote_logging
