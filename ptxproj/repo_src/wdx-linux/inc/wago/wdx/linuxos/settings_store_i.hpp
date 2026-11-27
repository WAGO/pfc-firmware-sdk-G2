//------------------------------------------------------------------------------
// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at http://mozilla.org/MPL/2.0/.
//
// This file is part of project wdx-linux.
//
// Copyright (c) 2026 WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    WAGO parameter service settings store interface.
///
///  \author   FHa: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef INC_WAGO_WDX_LINUXOS_SETTINGS_STORE_I_HPP_
#define INC_WAGO_WDX_LINUXOS_SETTINGS_STORE_I_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/wda/settings_store_i.hpp"

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {

class settings_store_i : public wago::wdx::wda::settings_store_i
{
    WC_INTERFACE_CLASS(settings_store_i)

public:
    static constexpr char const wdx_token_lifetime[] = "wdx-token-lifetime";
    static constexpr char const wdx_token_min_renewal_age[] = "wdx-token-min-renewal-age";
};


} // Namespace linuxos
} // Namespace wdx
} // Namespace wago


#endif // INC_WAGO_WDX_LINUXOS_SETTINGS_STORE_I_HPP_
//---- End of source file ------------------------------------------------------
