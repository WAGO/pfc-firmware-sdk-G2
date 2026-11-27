//------------------------------------------------------------------------------
// Copyright (c) 2021-2025 WAGO GmbH & Co. KG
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
///  \brief    Boost ASIO testserver send/receive some simple responses.
///
///  \author   PEn: WAGO GmbH & Co. KG
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "common/adapter_i.hpp"
#include "common/receiver_i.hpp"
#include "asio/asio_server.hpp"

#include <wc/structuring.h>
#include <wc/assertion.h>
#include <wc/log.h>

#include <memory>
#include <iostream>
#include <csignal>
#include <cassert>

//------------------------------------------------------------------------------
// variables' and constants' definitions
//------------------------------------------------------------------------------
namespace {

std::atomic<bool> shutdown_requested(false);

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// function implementation
//------------------------------------------------------------------------------
extern "C"
{
static void myhandler(int WC_UNUSED_PARAM(arg))
{
    shutdown_requested = true;
}
}


using wago::wdx::linuxos::com::adapter_i;
using wago::wdx::linuxos::com::receiver_i;
using wago::wdx::linuxos::com::message_data;
using wago::wdx::linuxos::com::asio_server;
using wago::wdx::linuxos::com::connection_handler;

class my_echo_service : public receiver_i
{
private:
    std::unique_ptr<adapter_i> adapter_m;

public:
    my_echo_service(std::unique_ptr<adapter_i> adapter)
    : adapter_m(std::move(adapter))
    {

    }

    ~my_echo_service() noexcept override
    {

    }

    void receive(message_data message) override
    {
        std::cout << "Got a message of " << message.size() << " bytes" << std::endl;
        adapter_m->send(std::move(message), [](std::string error_message){
            if(!error_message.empty())
            {
                std::cout << "Failed to send echo: " << error_message << std::endl;
            }
            else
            {
                std::cout << "Echo sent" << std::endl;
            }
        });
    }
};
}

int main(int WC_UNUSED_PARAM(argc), char ** WC_UNUSED_PARAM(argv)) // parasoft-suppress CERT_CPP-ERR50-d-3 "Minimal log handling in catch for main necessary"
{
    try 
    {
        // Setup signals for shutdown request
        struct sigaction act;
        sigemptyset(&act.sa_mask);
        act.sa_flags = 0;
        act.sa_handler = myhandler;
        // parasoft-begin-suppress CERT_C-CON37-a "Only used to react on signals from outside this process."
        sigaction(SIGINT, &act, nullptr);
        sigaction(SIGTERM, &act, nullptr);
        // parasoft-end-suppress CERT_C-CON37-a

        std::cout << "Testserver started" << std::endl;

        char const socket_path[] = "/tmp/wdx.asio.test.socket";
        unlink(socket_path);
        asio_server server("ASIO test server", socket_path);

        server.start([](std::unique_ptr<adapter_i> adapter){
            return std::make_unique<my_echo_service>(std::move(adapter));
        });

        while(!shutdown_requested)
        {
            bool const something_done = server.run_once(100);
            WC_UNUSED_DATA(something_done);
            //std::cout << "ASIO server did " << (something_done ? "something" : "nothing") << std::endl;
        }
    }
    catch(std::exception const &e)
    {
        wc_log(fatal, "Terminated due to a critical program failure: " + std::string(e.what()));
        std::terminate();
    }
    catch(...)
    {
        wc_log(fatal, "Terminated due to a critical program failure: unknown exception");
        std::terminate();
    }
}

void wc_log_output(log_level_t  const WC_UNUSED_PARAM(log_level),
                   char const * const message) noexcept
{
    std::cout << "Log: " << message << std::endl;
}

log_level_t wc_get_log_level() noexcept
{
    return log_level_t::debug;
}

GNUC_DIAGNOSTIC_PUSH
GNUC_DIAGNOSTIC_IGNORE("-Wsuggest-attribute=noreturn")
void wc_Fail(char const * const szReason, // parasoft-suppress CERT_CPP-DCL60-a "Intentional: each executable provides its own wc_Fail definition, they are never linked together"
             char const * const szFile,
             char const * const szFunction,
             int const line)
{
    std::string problem = szReason;
    problem += " [";
    problem += "from ";
    problem += szFile;
    problem += " in function ";
    problem += szFunction;
    problem += ", line ";
    problem += std::to_string(line);
    problem += "]";

    // Log problem
    std::cerr << problem << std::endl;

    // Trigger standard assert
    assert(false);
}
GNUC_DIAGNOSTIC_POP


//---- End of source file ------------------------------------------------------
