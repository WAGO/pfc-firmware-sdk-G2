//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Functions for trimming strings.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------



#include <wago/string_trim.hpp>

#include <algorithm>
#include <cctype>


namespace wago {
namespace {


using namespace std::literals::string_literals;


const std::string whitespaces = " \f\n\r\t\v"s;


} // namespace


void trim_front(std::string& str)
{
    auto pos = str.find_first_not_of(whitespaces);
    if (std::string::npos != pos)
        str.erase(0, pos);
    else
        str.clear();
}


void trim_back(std::string& str)
{
    auto pos = str.find_last_not_of(whitespaces);

    if (std::string::npos != pos)
        str.erase(1 + pos);
    else
        str.clear();
}


void trim(std::string& str)
{
    trim_front(str);
    trim_back(str);
}


std::string trimmed_front(const std::string& str)
{
    auto pos = str.find_first_not_of(whitespaces);

    if (std::string::npos != pos)
        return str.substr(pos);
    else
        return std::string();
}


std::string trimmed_back(const std::string& str)
{
    auto pos = str.find_last_not_of(whitespaces);

    if (std::string::npos != pos)
        return str.substr(0, 1 + pos);
    else
        return std::string();
}


std::string trimmed(const std::string& str)
{
    auto front_pos = str.find_first_not_of(whitespaces);
    if (front_pos == std::string::npos)
        return std::string();
    
    auto back_pos = str.find_last_not_of(whitespaces);
    return str.substr(front_pos, back_pos - front_pos + 1);
}


} // namespace wago
