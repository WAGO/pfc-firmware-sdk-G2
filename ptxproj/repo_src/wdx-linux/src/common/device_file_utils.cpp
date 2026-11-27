//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project wdx-linux.
//
// Copyright (c) 2025-2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Shared utilities for device file handling across different
///            targets.
///
///  \note     This file is part of the public libwdxlinuxoscom API (header in
///            inc/wago/wdx/linuxos/com/) but resides in src/common/ because it
///            uses the filesystem singleton from system_abstraction. The common
///            object library is linked into both the shared libwdxlinuxoscom and
///            the static libwdxlinuxosserv, ensuring a single filesystem
///            instance across the process — required for mock-based unit testing.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/linuxos/com/device_file_utils.hpp"
#include "system_abstraction.hpp"
#include "string_utils.hpp"

#include <algorithm>
#include <set>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace com {
//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------
static constexpr char const replacement_in_ordernumber = '_';
static constexpr size_t     sanitized_version_length   = 6; // "XX.YY.ZZ" -> "XXYYZZ"

static bool is_valid_sanitized_version(std::string const &version)
{
    return version.size() == sanitized_version_length
        && std::all_of(version.begin(), version.end(), ::isdigit);
}
static std::set<char> allowed_chars = { 'a','b','c','d','e','f','g','h','i','j','k','l','m',  // parasoft-suppress CERT_CPP-ERR58-a-2 CERT_CPP-ERR50-f-3 "Set construction does not throw."
                                        'n','o','p','q','r','s','t','u','v','w','x','y','z',
                                        'A','B','C','D','E','F','G','H','I','J','K','L','M',
                                        'N','O','P','Q','R','S','T','U','V','W','X','Y','Z',
                                        '1','2','3','4','5','6','7','8','9','0','-','_' };

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------

namespace {

void make_string_file_path_safe(std::string &file_path_part, char const replacement)
{
    std::replace_if(file_path_part.begin(), file_path_part.end(), [](char c){
        return (allowed_chars.find(c) == allowed_chars.end());
    }, replacement);
}

void make_string_file_path_safe(std::string &file_path_part)
{
    file_path_part.erase(std::remove_if(file_path_part.begin(), file_path_part.end(), [](char c){
        return (allowed_chars.find(c) == allowed_chars.end());
    }), file_path_part.end());
}

std::string detect_device_file_path(std::string const &directory, std::string const &filename)
{
    std::string file_path = directory + "/" + filename;
    if (linuxos::sal::filesystem::get_instance().is_file_existing(file_path))
    {
        return file_path;
    }
    return "";
}

} // anonymous namespace

std::string find_best_matching_device_file(std::string const &directory,
                                           std::string const &order_number,
                                           std::string const &firmware_version,
                                           std::string const &extension)
{
    std::string safe_order_number = order_number;
    make_string_file_path_safe(safe_order_number, replacement_in_ordernumber);

    std::string safe_firmware_version = firmware_version;
    make_string_file_path_safe(safe_firmware_version);

    // 1. Try exact match: <ordernumber>_V<firmware_version><extension>
    std::string exact_filename = safe_order_number + "_V" + safe_firmware_version + extension;
    std::string file_path = detect_device_file_path(directory, exact_filename);
    if (!file_path.empty())
    {
        return file_path;
    }

    // 2. Try best older firmware version with same major
    auto version_parts = split_string(firmware_version, '.');
    if (!version_parts.empty() && is_valid_sanitized_version(safe_firmware_version))
    {
        std::string major_part = version_parts[0];
        make_string_file_path_safe(major_part);

        if (!major_part.empty())
        {
            std::string const filename_prefix = safe_order_number + "_V" + major_part;
            std::string const glob_pattern    = directory + "/" + filename_prefix + "*" + extension;
            auto        const candidates      = linuxos::sal::filesystem::get_instance().glob(glob_pattern);

            std::string version_offset_prefix = safe_order_number + "_V";
            std::string best_version;
            std::string best_path;

            for (auto const &candidate_path : candidates)
            {
                auto pos = candidate_path.rfind('/');
                std::string filename = (pos != std::string::npos) ? candidate_path.substr(pos + 1) : candidate_path;

                std::string candidate_version = filename.substr(version_offset_prefix.size(),
                                                                filename.size() - version_offset_prefix.size() - extension.size());

                // Candidate must also be exactly 6 digits
                if (!is_valid_sanitized_version(candidate_version))
                {
                    continue;
                }

                if (candidate_version >= safe_firmware_version)
                {
                    continue;
                }

                if (candidate_version > best_version)
                {
                    best_version = candidate_version;
                    best_path = candidate_path;
                }
            }

            if (!best_path.empty())
            {
                return best_path;
            }
        }
    }

    // 3. Try fallback: <ordernumber><extension>
    std::string base_filename = safe_order_number + extension;
    return detect_device_file_path(directory, base_filename);
}

} // Namespace com
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago

//---- End of source file ------------------------------------------------------
