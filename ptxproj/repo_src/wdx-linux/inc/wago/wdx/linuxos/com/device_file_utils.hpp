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
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

#ifndef INC_WAGO_WDX_LINUXOS_COM_DEVICE_FILE_UTILS_HPP_
#define INC_WAGO_WDX_LINUXOS_COM_DEVICE_FILE_UTILS_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "wago/wdx/linuxos/com/api.h"

#include <string>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace com {

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------

/// \brief Finds the best matching device file using firmware version fallback
///
/// Searches for a device file using the following priority:
/// 1. Exact match: <ordernumber>_V<firmware_version><extension>
/// 2. Best older firmware version with same major version
/// 3. Order-number-only fallback: <ordernumber><extension>
///
/// \param directory
///   Directory to search in
/// \param order_number
///   Device order number (will be made file path safe)
/// \param firmware_version
///   Device firmware version to match against (original, unsanitized)
/// \param extension
///   File extension (including the dot)
/// \return
///   Full path to the best matching file, or empty string if not found
WDXLINUXOSCOM_API std::string find_best_matching_device_file(std::string const &directory,
                                                             std::string const &order_number,
                                                             std::string const &firmware_version,
                                                             std::string const &extension);

} // Namespace com
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago

#endif // INC_WAGO_WDX_LINUXOS_COM_DEVICE_FILE_UTILS_HPP_

//---- End of header file ------------------------------------------------------
