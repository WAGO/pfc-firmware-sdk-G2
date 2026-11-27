//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project pfc-wstd.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
///  \file
///
///  \brief    This file is used to compile wago/tsr.hpp header file
///            in order to check its syntactic correctness.
///            Do not add other files in order to avoid interactions of their
///            respective includes.
///
///  \author   WAGO GmbH & Co. KG
///-----------------------------------------------------------------------------


#include <wago/tsr.hpp>

std::string_view const wago::test::tsr_default_team = "my team";
