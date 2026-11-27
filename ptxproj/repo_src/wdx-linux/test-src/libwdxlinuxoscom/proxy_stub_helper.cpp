//------------------------------------------------------------------------------
// Copyright (c) 2020-2025 WAGO GmbH & Co. KG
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
///  \brief    Implementation of helper functions for proxy/stub interaction.
///
///  \author   MaHe: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "proxy_stub_helper.hpp"

#include <gtest/gtest.h>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using wago::wdx::linuxos::com::managed_object;
using wago::wdx::linuxos::com::data_input_stream;

using testing::Return;
using testing::Invoke;
using testing::AnyNumber;

//------------------------------------------------------------------------------
// function prototypes
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// class implementation
//------------------------------------------------------------------------------

proxy_stub_helper::proxy_stub_helper(mock_driver    &driver,
                                     mock_sender    &sender,
                                     managed_object &proxy_object,
                                     managed_object &stub_object)
: driver_mock(driver)
, sender_mock(sender)
, proxy(proxy_object)
, stub(stub_object)
{ }

proxy_stub_helper::roundtrip proxy_stub_helper::expect_roundtrip(bool is_async,
                                                                 int  number)
{
    return roundtrip_internal(is_async, number, number);
}

proxy_stub_helper::roundtrip proxy_stub_helper::expect_send_and_receive(bool is_async,
                                                                        int  number)
{
    return roundtrip_internal(is_async, number, 0);
}

proxy_stub_helper::roundtrip proxy_stub_helper::roundtrip_internal(bool is_async,
                                                                   int  proxy_stub_number,
                                                                   int  stub_proxy_number)
{
    roundtrip_run_helper();

    roundtrip_send_helper(proxy, &queue_for_stub, proxy_stub_number);
    roundtrip_send_helper(stub, &queue_for_proxy, stub_proxy_number);

    return [this, run_count=(is_async ? static_cast<size_t>((proxy_stub_number + stub_proxy_number)*2) : 0U)] {
        for(size_t i = 0; i < run_count; ++i)
        {
            driver_mock.run_once(0);
        }
    };
}

void proxy_stub_helper::roundtrip_run_helper()
{
    auto run_helper = [&](auto) {
        if (!queue_for_proxy.empty())
        {
            data_input_stream message_stream(*(queue_for_proxy.front()));
            proxy.handle_message(message_stream);
            queue_for_proxy.pop();
            return true;
        }
        else if (!queue_for_stub.empty())
        {
            data_input_stream message_stream(*(queue_for_stub.front()));
            stub.handle_message(message_stream);
            queue_for_stub.pop();
            return true;
        }
        return false;
    };

    EXPECT_CALL(driver_mock, run_once(testing::_))
        .Times(AnyNumber())
        .WillRepeatedly(Invoke([run_helper](auto timeout) { return run_helper(timeout); }));

    EXPECT_CALL(driver_mock, run())
        .Times(AnyNumber())
        .WillRepeatedly(Invoke([run_helper]() { return run_helper(0); }));
}

void proxy_stub_helper::roundtrip_send_helper(managed_object                            &object,
                                              std::queue<std::shared_ptr<message_data>> *messages_for_target,
                                              int                                        number)
{
    for(size_t i = 0; i < static_cast<size_t>(number); ++i)
    {
        EXPECT_CALL(sender_mock, send(testing::Ref(object), testing::_, testing::_))
            .WillOnce(Invoke([&, messages_for_target](auto const &,
                                                      auto const &message,
                                                      auto        sent_handler) {
                sent_handler("");
                auto message_for_target = std::make_shared<message_data>();
                message_for_target->insert(message_for_target->begin(), message.begin(), message.end());
                messages_for_target->push(message_for_target);
            }))
            .RetiresOnSaturation();
    }
}


//---- End of source file ------------------------------------------------------
