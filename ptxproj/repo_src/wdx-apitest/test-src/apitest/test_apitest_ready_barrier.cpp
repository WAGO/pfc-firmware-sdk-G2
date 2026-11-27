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
///  \brief    Regression tests for the "APITest/Ready" readiness barrier.
///
///  These tests pin down the lifecycle contract of the APITest readiness
///  barrier that is analysed in
///  `junit-failure/analysis-apitest-ready-flaky.md`:
///
///  The `apitest` client registers the `APITest/Ready` provider as the very
///  last step of a long *asynchronous* registration chain. If that chain is
///  interrupted (which happens when the connection to `paramd` drops while the
///  chain is still in flight, e.g. during a `paramd` restart), the readiness
///  barrier is never registered and `APITest/Ready` stays unprovided
///  (core status 16 = parameter_not_provided). That is exactly the failure
///  observed for `APITestClientRequiredTest.testAPITestIsAvailable` on slower
///  targets (TP400, sometimes PFC300).
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// include files
//------------------------------------------------------------------------------
#include "apitest.hpp"
#include "defines.hpp"

#include <wago/wdx/linuxos/client/client.hpp>

#include <wago/wdx/test/mock_backend.hpp>
#include <wago/wdx/parameter_selector.hpp>
#include <wago/future.hpp>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <stdexcept>
#include <vector>

//------------------------------------------------------------------------------
// defines; structure, enumeration and type definitions
//------------------------------------------------------------------------------
namespace {

using ::testing::_;
using ::testing::Invoke;
using ::testing::NiceMock;

using wago::wdx::linuxos::apitest::apitest;
using wago::wdx::linuxos::apitest::g_api_test_id_ready;

using wago::wdx::parameter_id_t;
using wago::wdx::parameter_provider_call_mode;
using wago::wdx::parameter_provider_i;
using wago::wdx::provider_call_mode;
using wago::wdx::register_device_request;
using wago::wdx::register_file_provider_request;
using wago::wdx::register_file_provider_response;
using wago::wdx::response;
using wago::wdx::status_codes;

/// One recorded `register_parameter_providers` invocation.
struct parameter_registration
{
    parameter_provider_call_mode      mode;
    std::vector<parameter_provider_i*> providers;
};

/// True if the provider provides the `APITest/Ready` parameter definition.
bool provides_ready_barrier(parameter_provider_i *provider)
{
    auto const provided = provider->get_provided_parameters();
    for (auto const &selector : provided.selected_parameters)
    {
        if (selector.get_selected_id() == g_api_test_id_ready)
        {
            return true;
        }
    }
    return false;
}

//------------------------------------------------------------------------------
// test fixture
//------------------------------------------------------------------------------
class apitest_ready_barrier : public ::testing::Test
{
protected:
    NiceMock<wago::wdx::test::mock_backend> backend_m;

    /// All `register_parameter_providers` calls the client made, in order.
    std::vector<parameter_registration> parameter_registrations_m;

    /// If true, the (serialized) parameter-provider registration is answered
    /// with a connection error, modelling a `paramd` disconnect that interrupts
    /// the registration chain before the readiness barrier is registered.
    bool interrupt_registration_m = false;

    void SetUp() override
    {
        // register_devices: result is ignored by the client, but must be a valid future.
        ON_CALL(backend_m, register_devices(_))
            .WillByDefault(Invoke([](std::vector<register_device_request> requests) {
                return wago::resolved_future(std::vector<response>(requests.size(), response(status_codes::success)));
            }));

        // register_file_providers: always succeeds and hands out a dummy file id.
        ON_CALL(backend_m, register_file_providers(_, _))
            .WillByDefault(Invoke([](std::vector<register_file_provider_request> requests, provider_call_mode) {
                std::vector<register_file_provider_response> responses;
                responses.reserve(requests.size());
                for (size_t i = 0; i < requests.size(); ++i)
                {
                    register_file_provider_response response_value;
                    response_value.status             = status_codes::success;
                    response_value.registered_file_id = "test-file-id";
                    responses.push_back(response_value);
                }
                return wago::resolved_future(std::move(responses));
            }));

        // register_parameter_providers: record every call and, when requested,
        // fail the serialized batch to interrupt the chain.
        ON_CALL(backend_m, register_parameter_providers(_, _))
            .WillByDefault(Invoke([this](std::vector<parameter_provider_i*> providers,
                                         parameter_provider_call_mode       mode) -> wago::future<std::vector<response>> {
                parameter_registrations_m.push_back({ mode, providers });
                if (interrupt_registration_m && mode == parameter_provider_call_mode::serialized)
                {
                    return wago::resolved_future<std::vector<response>>(
                        std::make_exception_ptr(std::runtime_error("connection reset by peer")));
                }
                return wago::resolved_future(std::vector<response>(providers.size(), response(status_codes::success)));
            }));
    }

    /// Did any recorded registration contain the readiness barrier provider?
    bool ready_barrier_was_registered() const
    {
        for (auto const &registration : parameter_registrations_m)
        {
            for (auto *provider : registration.providers)
            {
                if (provides_ready_barrier(provider))
                {
                    return true;
                }
            }
        }
        return false;
    }
};

//------------------------------------------------------------------------------
// test implementation
//------------------------------------------------------------------------------

/// Happy path: when the whole registration chain completes, the readiness
/// barrier is registered, and it is registered *last* and *on its own* (the
/// "keep this as last registered parameter" contract in apitest.cpp).
TEST_F(apitest_ready_barrier, ready_barrier_is_registered_last_when_chain_completes)
{
    interrupt_registration_m = false;

    apitest client(backend_m, /*support_error_parameters=*/false);

    ASSERT_FALSE(parameter_registrations_m.empty()) << "no parameter providers were registered at all";
    EXPECT_TRUE(ready_barrier_was_registered()) << "APITest/Ready provider was never registered";

    // The readiness barrier must be the final registration and must be registered on its own.
    auto const &last_registration = parameter_registrations_m.back();
    ASSERT_EQ(last_registration.providers.size(), 1u)
        << "the last parameter registration is expected to be the single readiness barrier provider";
    EXPECT_TRUE(provides_ready_barrier(last_registration.providers.front()))
        << "the last registered provider is expected to be the APITest/Ready barrier";
}

/// If the registration chain is interrupted by a connection
/// drop before the tail is reached, the readiness barrier is never registered,
/// so `APITest/Ready` remains unprovided (parameter_not_provided) forever..
TEST_F(apitest_ready_barrier, ready_barrier_is_lost_when_chain_is_interrupted)
{
    interrupt_registration_m = true;

    apitest client(backend_m, /*support_error_parameters=*/false);

    // The chain started (other providers were offered for registration)...
    ASSERT_FALSE(parameter_registrations_m.empty()) << "no parameter providers were registered at all";
    // ...but the readiness barrier at the tail of the chain was never registered.
    EXPECT_FALSE(ready_barrier_was_registered())
        << "APITest/Ready was registered even though the registration chain was interrupted.";
}

/// Fix mechanism: after the initial registration chain was interrupted (barrier lost), a
/// reconnect that calls `apitest::reregister()` must re-establish the readiness
/// barrier. 
TEST_F(apitest_ready_barrier, reregister_reestablishes_ready_barrier_after_interruption)
{
    // Initial registration is interrupted at the serialized stage -> barrier lost.
    interrupt_registration_m = true;
    apitest client(backend_m, /*support_error_parameters=*/false);
    ASSERT_FALSE(ready_barrier_was_registered()) << "precondition: barrier must be lost after interruption";

    // Backend reconnects and the registration now succeeds; re-driving the
    // registration must re-establish the barrier.
    parameter_registrations_m.clear();
    interrupt_registration_m = false;
    client.register_providers();

    EXPECT_TRUE(ready_barrier_was_registered())
        << "reregister() did not re-establish the APITest/Ready barrier after a reconnect";
    ASSERT_FALSE(parameter_registrations_m.empty());
    auto const &last_registration = parameter_registrations_m.back();
    ASSERT_EQ(last_registration.providers.size(), 1u);
    EXPECT_TRUE(provides_ready_barrier(last_registration.providers.front()))
        << "after reregister() the readiness barrier must again be the last registration";
}

/// End-to-end reconnect behaviour of the *real* `apitest_client`, driven exactly
/// like the client framework (`libwdxlinuxosclient/main.cpp`) drives it on a
/// reconnect. 
TEST_F(apitest_ready_barrier, client_restores_ready_barrier_on_reconnect)
{
    auto client = wago::wdx::linuxos::client::create_client();
    wago::wdx::linuxos::client::init_args args{ backend_m };

    // First connect: the initial (asynchronous) registration chain is interrupted
    // at the serialized stage, so the readiness barrier is never registered.
    interrupt_registration_m = true;
    client->init(args);
    ASSERT_FALSE(ready_barrier_was_registered())
        << "precondition: barrier must be lost after the interrupted initial registration";

    // The backend reconnects and registration would now succeed. Observe only
    // what happens from the reconnect onwards.
    parameter_registrations_m.clear();
    interrupt_registration_m = false;

    // Mirror the client framework's reconnect branch (main.cpp), guarded by the
    // exact same switches, so this test exercises the real fix wiring.
    client->on_reconnect(args);

    // The readiness barrier must be readable again after a reconnect.
    EXPECT_TRUE(ready_barrier_was_registered())
        << "APITest/Ready was not restored on reconnect";
}

} // namespace

//---- End of source file ------------------------------------------------------
