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
///  \brief    Utilities related to types.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_TYPES_HPP
#define WAGO_TYPES_HPP


#include <string>
#include <typeinfo>


namespace wago {


///
/// Returns demangled version of an input name or empty string on error.
///
std::string demangle(const std::string& name);


///
/// Returns demangled name of type 'T' corresponding to the passed parameter.
/// @code
/// std::vector<int> vec;
/// 
/// std::cout << "type: " << wago::type_name(vec) << std::endl;
///
/// // Output:
/// type: std::vector<int, std::allocator<int> >
/// @endcode
/// Please note that the parameter is neither copied nor moved. rvalues are also acceptable:
/// @code
/// std::cout << "type: " << wago::type_name(1.0) << std::endl;
///
/// // Output:
/// type: double
/// @endcode
///
template <typename T>
inline std::string type_name(T&&) {
    return demangle(typeid(T).name());
}


///
/// Returns demangled name of type 'T'.
/// @code
/// std::cout << "type: " << wago::type_name<std::vector<int>>() << std::endl;
///
/// // Output:
/// type: std::vector<int, std::allocator<int> >
/// @endcode
///
template <typename T>
inline std::string type_name() {
    return demangle(typeid(T).name());
}


} // namespace wago


#endif // WAGO_TYPES_HPP
