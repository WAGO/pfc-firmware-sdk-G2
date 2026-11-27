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


#include <wago/types.hpp>

#include <cxxabi.h>

#include <cstdlib>


namespace wago {


std::string demangle(const std::string& name)
{
    int status;

    char* const dname = abi::__cxa_demangle(name.c_str(), 0, 0, &status);

    if (0 != status || nullptr == dname)
        return std::string();

    std::string sname(dname);
    std::free(dname);

    return sname;
}


} // namespace wago
