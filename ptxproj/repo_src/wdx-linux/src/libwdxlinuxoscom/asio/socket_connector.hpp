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
///  \brief    Implementation of socket connection using BOOST asio.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_HPP_
#define SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "socket_connector_i.hpp"

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace com {

/// Real implementation that delegates to boost::asio
class socket_connector final : public socket_connector_i
{
public:
    socket_connector() = default;
    ~socket_connector() noexcept override = default;

    void async_connect(protocol::socket    &socket,
                       protocol::endpoint const &endpoint,
                       connect_callback          callback) override
    {
        socket.async_connect(endpoint, callback);
    }
};


} // Namespace com
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago


#endif // SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_HPP_
//---- End of source file ------------------------------------------------------
