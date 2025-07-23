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
#include "pipc/rpc/LoanServer.hpp"

// Other includes
#include "common.hpp"
#include "pipc/rpc/Sample.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_sd_rpc_loan_AppErr_server_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_rpc_loan_AppErr_server_a
///     :id: TS_BT_sd_rpc_loan_AppErr_server_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rationale**
///
///     - inline bool pipc::rpc::LoanServerUntyped<false, false, 64UL>::processNextRequest()
///
///         - equivalence class testing method: applicable, classes identified are:
///
///             - call with empty queue
///             - call with queue containing elements
///
///         - interface testing: applicable, we test the public function *processNextRequest* of LoanServerUntyped class.
///
///     - inline pipc::ReturnCode pipc::rpc::LoanServerUntyped<false, false, 64UL>::startOffer()
///
///         - equivalence class testing method: not applicable, we test only the positive case when startOffer() is
///           successful.
///         - interface testing: applicable, we test the public function *startOffer* of LoanServerUntyped class.
///
///     - inline void pipc::rpc::LoanServerBase<64UL>::reply(pipc::rpc::RequestMsg<pipc::loan::LoanId> rpcRequest, bool
///       valid, bool isApError, pipc::utils::NoLock)
///
///         - equivalence class testing method: applicable, classes identified are:
///
///             - send response with AppErr flag set to false
///             - send response with AppErr flag set to true
///
///         - interface testing: applicable, we test the public function *reply* of LoanServerBase class.
///
///    .. doxygengroup:: BT_sd_rpc_loan_AppErr_server_a_Test_Cases
///     :project: PIPC
///
/// @endverbatim
class BT_sd_rpc_loan_AppErr_server_a : public testing::Test
{
public:
    using TestServer = sd::App<rpc::LoanServer<int32_t, int16_t>>;
    using Executor   = pipc::utils::Command<void(utils::Placeholder&, int32_t&, const int16_t&)>;
    using RpcRequest = pipc::rpc::RequestMsg<pipc::loan::LoanId>;

    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9998);
        sd::Runtime::GetInstance("server_a");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }

    void executor(int32_t& reply, const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";
        reply = request * 2;
    }
};

/// @addtogroup BT_sd_rpc_loan_AppErr_server_a_Test_Cases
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
///     #. Server sends a response with AppErr flag set to false to client B.
///     #. Server sends a response with AppErr flag set to true to client C.
///     #. Wait for the clients to notify they have received a reply.
///     #. Verify that the server stops receiving requests from clients.
///
/// **Expected Result:**
///
///      Server receives exactly 2 requests and is able to send the response back with different AppErr flag for each
///      client.
///
/// @endverbatim
TEST_F(BT_sd_rpc_loan_AppErr_server_a, Connect_Request_Reply)
{
    auto& sdRuntime = sd::Runtime::GetInstance();

    // Set up the server
    TestServer server{NegotiationProviderId, sdRuntime};

    auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                  [](TestServer& server) {
                                                      RpcRequest request;
                                                      std::pair<int32_t*, int16_t*> dataPtrs;
                                                      PIPC_LOG_INFO() << "Calling getNextPendingRequest. ";
                                                      server.getNextPendingRequest(request, dataPtrs, utils::NoLock{});

                                                      // If the sent request is an even number, we set the AppErr flag
                                                      // to false (Client B), otherwise set it to true (Client C).
                                                      *dataPtrs.first % 2 == 0
                                                          ? server.reply(request, true, false, utils::NoLock{})
                                                          : server.reply(request, true, true, utils::NoLock{});
                                                  },
                                                  server});
    EXPECT_EQ(ret, ReturnCode::kOk);

    ret = server.registerExecutor(
        Executor::create<decltype(&BT_sd_rpc_loan_AppErr_server_a::executor), &BT_sd_rpc_loan_AppErr_server_a::executor>(
            *static_cast<BT_sd_rpc_loan_AppErr_server_a*>(this)));

    EXPECT_EQ(ret, ReturnCode::kOk);
    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    PIPC_LOG_INFO() << "Server is ready";

    // Wait until the clients are connected
    Barrier.wait();
    // Wait for the clients to notify they have received a reply
    Barrier.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest(utils::NoLock{}));

    // last sync to ensure that the clients unlinking to the file deleted it before the server goes out of scope
    Barrier.wait();
}
