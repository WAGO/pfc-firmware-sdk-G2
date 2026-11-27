//------------------------------------------------------------------------------
// Copyright (c) 2020-2026 WAGO GmbH & Co. KG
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
///  \brief    Test Boost ASIO context implementation.
///
///  \author   PEn: WAGO GmbH & Co. KG
///  \author   FHa: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "asio/asio_context.hpp"
#include "asio/asio_adapter.hpp"
#include <wago/tsr.hpp>

#include <gtest/gtest.h>

#include <chrono>
#include <future>
#include <thread>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
using wago::wdx::linuxos::com::asio_context;
using wago::wdx::linuxos::com::driver_i;
using wago::wdx::linuxos::com::receiver_i;
using wago::wdx::linuxos::com::asio_adapter;
using wago::wdx::linuxos::com::message_data;

//------------------------------------------------------------------------------
// concrete test derivation
//------------------------------------------------------------------------------
class test_context : public asio_context, public receiver_i
{
private:
    class test_receiver : public receiver_i
    {
    private:
        receiver_i &context_receiver_m;

    public:
        test_receiver(receiver_i &context_receiver) noexcept : context_receiver_m(context_receiver) {}
        void receive(message_data message) override
        {
            context_receiver_m.receive(message);
        }
    };

public:
    std::shared_ptr<test_receiver> receiver;
    bool                           disconnected = false;
    message_data                   received_data;

public:
    test_context() : asio_context(std::make_shared<boost::asio::io_context>()), receiver(std::make_shared<test_receiver>(*this)) {}

    boost::asio::io_context& get_io_context() { return *context_m; }

    void receive_data(message_data data)
    {
        on_receive(data, "", std::make_shared<asio_adapter>(*context_m));
    }
    void receive_error()
    {
        on_receive(message_data(), "Test error", std::make_shared<asio_adapter>(*context_m));
    }

private:
    std::shared_ptr<receiver_i> get_receiver(std::shared_ptr<asio_adapter>) override
    {
        return receiver;
    }

    void on_disconnect(std::shared_ptr<asio_adapter>) override
    {
        disconnected = true;
    }

    void receive(message_data message) override
    {
        received_data = message;
    }
};

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------
TEST(asio_context, construct_delete)
{
    test_context context;
}

TEST(asio_context, driver_run)
{
    test_context context;
    driver_i &driven_context = context;

    driven_context.stop();
    EXPECT_FALSE(driven_context.run());
}

TEST(asio_context, driver_run_once)
{
    test_context context;
    driver_i &driven_context = context;

    driven_context.stop();
    EXPECT_FALSE(driven_context.run_once());
}

TEST(asio_context, driver_run_once_with_timeout)
{
    uint32_t const test_timeout_ms = 100;
    test_context context;
    driver_i &driven_context = context;

    // Without a prior stop, run_once with timeout should wait for the timeout duration
    auto const before       = std::chrono::system_clock::now();
    EXPECT_FALSE(driven_context.run_once(test_timeout_ms));
    auto const after        = std::chrono::system_clock::now();
    auto const run_duration = after - before;
    EXPECT_LE(test_timeout_ms, std::chrono::duration_cast<std::chrono::milliseconds>(run_duration).count());

    driven_context.stop(); // clean up for next test
}

TEST(asio_context, driver_run_once_with_timeout_after_stop)
{
    uint32_t const test_timeout_ms = 100;
    test_context context;
    driver_i &driven_context = context;

    // After stop, run_once should return immediately without waiting
    // (This verifies that the stop request is honored even when run_once was 
    // called exactly when the context was stopped)
    driven_context.stop();
    auto const before       = std::chrono::system_clock::now();
    EXPECT_FALSE(driven_context.run_once(test_timeout_ms));
    auto const after        = std::chrono::system_clock::now();
    auto const run_duration = after - before;
    EXPECT_GT(test_timeout_ms, std::chrono::duration_cast<std::chrono::milliseconds>(run_duration).count());
}

TEST(asio_context, receive_data)
{
    message_data test_data = { 0x11, 0x38, 0x25 };

    test_context context;
    context.receive_data(test_data);
    EXPECT_FALSE(context.disconnected);
    ASSERT_EQ(test_data.size(), context.received_data.size());
    for(size_t i = 0; i < test_data.size(); ++i)
    {
        EXPECT_EQ(test_data.at(i), context.received_data.at(i));
    }
}

TEST(asio_context, receive_error)
{
    test_context context;
    context.receive_error();
    EXPECT_TRUE(context.disconnected);
    EXPECT_EQ(0, context.received_data.size());
}

TEST(asio_context, stop_before_run_with_pending_work)
{
    wago::test::tsr::build_tsr("b42b1b02-55dd-41f0-a194-cc4c9ba90307")
        .set_objective("Tests that stop() called before run() is honored.")
        .set_description(
            "- Create an asio_context and add a work guard to keep it busy\n"
            "- Call stop() before run()\n"
            "- Launch run() asynchronously and verify it returns to honor the stop request")
        .link_item("WAT-38664")
        .apply(DISABLE_TSR_OUTPUT);

    // This test reproduces the race condition where stop() called while 
    // entering run(). The stop should be honored.
    test_context context;

    // Keep the io_context busy so run() would block if stop is not honored
    auto work_guard = boost::asio::make_work_guard(context.get_io_context());

    context.stop();
    auto future = std::async(std::launch::async, [&context]() { return context.run(); });
    auto status = future.wait_for(std::chrono::seconds(2));

    // Clean up in case run() was stuck
    if(status != std::future_status::ready)
    {
        work_guard.reset();
        context.stop();
        future.wait();
    }

    ASSERT_EQ(std::future_status::ready, status)
        << "run() did not return after stop() was called - race condition in restart/stop";
}

TEST(asio_context, stop_during_run_returns)
{
    test_context context;

    // Keep the io_context busy so run() would block if stop is not honored
    auto work_guard = boost::asio::make_work_guard(context.get_io_context());

    auto future = std::async(std::launch::async, [&context]() { return context.run(); });
    // Small delay to let run() enter context_m->run()
    std::this_thread::sleep_for(std::chrono::milliseconds(1));

    context.stop();
    auto status = future.wait_for(std::chrono::seconds(2));

    // Clean up in case run() was stuck
    if(status != std::future_status::ready)
    {
        work_guard.reset();
        context.stop();
        future.wait();
    }

    ASSERT_EQ(std::future_status::ready, status)
        << "run() did not return after stop()";
}

//---- End of source file ------------------------------------------------------
