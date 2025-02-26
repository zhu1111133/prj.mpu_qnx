//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#include "pipc/rpc/Server.hpp"

// Other includes
#include "common.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_sd_rpc_server_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_rpc_server_a
///     :id: TS_BT_sd_rpc_server_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rationale**
///
///     - bool pipc::rpc::Server<TRequest, RpcRequestsQueueSize>::processNextRequest()
///
///         - equivalence class testing method: applicable, classes identified are:
///
///             - call with empty queue
///             - call with queue containing elements
///
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the fact that
///           the requests queue should be empty)
///
///     - inline pipc::ReturnCode pipc::rpc::Server<int32_t, int16_t>::startOffer()
///
///         - equivalence class testing method: not applicable, we test only the positive case when startOffer() is
///           successful.
///         - interface testing: applicable, *startOffer()* is a public function of Server.
///
///     .. doxygengroup:: BT_sd_rpc_server_a_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_sd_rpc_server_a : public testing::Test
{
public:
    using TestServer = sd::App<rpc::Server<int32_t, int16_t>>;
    using Executor   = pipc::utils::Command<void(utils::Placeholder&, int32_t&, const int16_t&)>;

    BT_sd_rpc_server_a()
    {
        sd::Runtime::GetInstance("server_a");
    }

    ~BT_sd_rpc_server_a()
    {
    }
    void executor(int32_t& reply, const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";
        reply = request * 2;
    }
};

/// @addtogroup BT_sd_rpc_server_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Server starts offering services and processing requests received from clients**
///
/// **Test Steps**
///
///     #. Set up the server.
///     #. Configure a callback to process requests received from clients.
///     #. Server starts offering services.
///     #. Wait until the clients are connected.
///     #. Receive 2 requests from 2 clients.
///     #. Server sends a response to each client with double the value received from it.
///     #. Wait for the clients to notify they have received a reply.
///     #. Verify that the server stops receiving requests from clients.
///
/// **Expected Result:**
///
///      Server receives exactly 2 requests and is able to send the response back.
///
/// @endverbatim
TEST_F(BT_sd_rpc_server_a, Connect_Request_Reply)
{
    // Set up the server
    TestServer server{NegotiationProviderId, sd::Runtime::GetInstance()};

    auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                  [](decltype(server)& server) {
                                                      PIPC_LOG_INFO() << "Calling executor. ";
                                                      server.processNextRequest(utils::NoLock{});
                                                  },
                                                  server});
    EXPECT_EQ(ret, ReturnCode::kOk);

    ret = server.registerExecutor(
        Executor::create<decltype(&BT_sd_rpc_server_a::executor), &BT_sd_rpc_server_a::executor>(
            *static_cast<BT_sd_rpc_server_a*>(this)));
    EXPECT_EQ(ret, ReturnCode::kOk);

    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    PIPC_LOG_INFO() << "Server is ready";

    // Wait until the clients are connected
    Barrier.wait();
    // Wait for the clients to notify they have received a reply
    Barrier.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest());
}
