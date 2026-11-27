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


#ifndef WAGO_STRING_TRIM_HPP
#define WAGO_STRING_TRIM_HPP


#include <string>


namespace wago {


///
/// Removes whitespaces from the beginning of the string.
///
void trim_front(std::string& str);


///
/// Removes whitespaces from the end of the string.
///
void trim_back(std::string& str);


///
/// Removes whitespaces from the beginning and the end of the string.
///
void trim(std::string& str);


///
/// Returns a copy of the input string with whitespaces removed from the beginning of the string.
///
std::string trimmed_front(const std::string& str);


///
/// Returns a copy of the input string with whitespaces removed from the end of the string.
///
std::string trimmed_back(const std::string& str);


///
/// Returns a copy of the input string with whitespaces removed from the beginning and the end of the string.
///
std::string trimmed(const std::string& str);


} // namespace wago


#endif // WAGO_STRING_TRIM_HPP
