//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2025 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file     wago/export.hpp
///
///  \brief    Elements (macros mainly) related to linkage and symbol visibility
///            in binary files (libraries, executables).
///  Please note that defined macros are using C++ attribute notation scheme.
///  These attributes are defined in GNU gcc project, however, they are also
///  supported by clang. Additional info (e.g. about attributes):
///  https://gcc.gnu.org/onlinedocs/gcc/Function-Attributes.html
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#ifndef WAGO_EXPORT_HPP
#define WAGO_EXPORT_HPP


///
/// Attribute (macro) declaring symbol's linkage to be default, externally visible.
/// The macro might be useful in cases when an overall visibility is set to hidden
/// for a given binary (using -fvisibility=hidden linker flag).
/// It is equivalent to GNU's __attribute__((visibility ("default"))).
/// @code
/// // To export a class add the attribute between 'class' keyword and class name:
/// class W_EXPORT a_class [...]
///
/// // To export a function or a member function (a method) add the attribute
/// // in front of the function declaration:
/// W_EXPORT int a_function(void) [...]
/// @endcode
///
#define W_EXPORT [[gnu::visibility("default")]]


///
/// Attribute (macro) declaring symbol's linkage to be hidden, externally invisible.
/// The macro might be useful in cases when an overall visibility is set to default
/// for a given binary (default setting or using -fvisibility=default linker flag).
/// It is equivalent to GNU's __attribute__((visibility ("hidden"))).
/// @code
/// // To hide a class add the attribute between 'class' keyword and class name:
/// class W_LOCAL a_class [...]
///
/// // To hide a function or a member function (a method) add the attribute
/// // in front of the function declaration:
/// W_LOCAL int a_function(void) [...]
/// @endcode
///
#define W_LOCAL [[gnu::visibility("hidden")]]


//
// Pragmas changing linkage/visibility setting locally for a compilation unit.
// GNU version example.
//
// #pragma GCC visibility push(default)
// #pragma GCC visibility pop
//


#endif // WAGO_EXPORT_HPP
