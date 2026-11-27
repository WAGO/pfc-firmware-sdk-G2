//------------------------------------------------------------------------------
// Copyright (c) 2026 WAGO GmbH & Co. KG
//
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.  IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//------------------------------------------------------------------------------
//------------------------------------------------------------------------------
///  \file
///
///  \brief    Mock socket connector for testing error conditions.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------
#ifndef TEST_INC_MOCKS_MOCK_SOCKET_CONNECTOR_HPP_
#define TEST_INC_MOCKS_MOCK_SOCKET_CONNECTOR_HPP_

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "asio/socket_connector_i.hpp"

#include <boost/asio.hpp>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using wago::wdx::linuxos::com::socket_connector_i;
using wago::wdx::linuxos::com::protocol;
using wago::wdx::linuxos::com::connect_callback;
using boost::system::error_code;

/// Mock socket connector that can simulate specific error conditions
/// This is NOT a general-purpose google mock, but specifically designed for
/// testing the client's connection error behaviour.
class mock_socket_connector final : public socket_connector_i
{
private:
    error_code error_to_return_m;
    bool       use_real_connect_m;

public:
    mock_socket_connector()
    : error_to_return_m()
    , use_real_connect_m(true)
    { }

    ~mock_socket_connector() noexcept override = default;

    /// Set error code to return on next async_connect call
    void set_error(error_code error)
    {
        error_to_return_m = error;
        use_real_connect_m = false;
    }

    /// Reset to use real async_connect behavior
    void use_real_connect()
    {
        use_real_connect_m = true;
    }

    void async_connect(protocol::socket    &socket,
                       protocol::endpoint const &endpoint,
                       connect_callback          callback) override
    {
        if (use_real_connect_m)
        {
            // Delegate to real boost::asio implementation
            socket.async_connect(endpoint, callback);
        }
        else
        {
            // Simulate error by posting callback with error code
            boost::asio::post(socket.get_executor(), [callback, error = error_to_return_m]() {
                callback(error);
            });
        }
    }
};


#endif // TEST_INC_MOCKS_MOCK_SOCKET_CONNECTOR_HPP_
//---- End of source file ------------------------------------------------------
