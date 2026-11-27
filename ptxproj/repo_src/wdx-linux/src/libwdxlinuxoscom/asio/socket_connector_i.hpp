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
///  \brief    Interface for socket connection.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_I_HPP_
#define SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_I_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include <wc/structuring.h>
#include <boost/asio.hpp>
#include <functional>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace wago {
namespace wdx {
namespace linuxos {
namespace com {

using protocol = boost::asio::local::stream_protocol;
using boost::system::error_code;
using connect_callback = std::function<void(error_code)>;

/// Interface for socket connection operations to enable mocking in tests
class socket_connector_i {
    WC_INTERFACE_CLASS(socket_connector_i)

public:
    //------------------------------------------------------------------------------
    /// Perform asynchronous connect operation.
    ///
    /// \param socket
    ///   Socket to connect.
    /// \param endpoint
    ///   Endpoint to connect to.
    /// \param callback
    ///   Callback invoked when connection completes or fails.
    //------------------------------------------------------------------------------
    virtual void async_connect(protocol::socket    &socket,
                               protocol::endpoint const &endpoint,
                               connect_callback          callback) = 0;
};


} // Namespace com
} // Namespace linuxos
} // Namespace wdx
} // Namespace wago


#endif // SRC_LIBWDXLINUXOSCOM_ASIO_SOCKET_CONNECTOR_I_HPP_
//---- End of source file ------------------------------------------------------
