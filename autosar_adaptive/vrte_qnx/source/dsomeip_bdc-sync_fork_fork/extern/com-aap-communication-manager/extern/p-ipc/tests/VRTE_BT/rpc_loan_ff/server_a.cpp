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

#include "common.hpp"
#include "pipc/rpc/LoanServerFireAndForget.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_server_a_rpc_loan_ff_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Pipc_Sa_Server_BT
///     :id: BT_server_a_rpc_loan_ff
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     - bool pipc::rpc::LoanServerFireAndForget = LoanServer<void, TRequest, RpcRequestsQueueSize>::processNextRequest()
///         - equivalence class testing: not applicable, the function does not have any parameter
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the fact that
///           the requests queue should be empty)
///
///     .. doxygengroup:: BT_server_a_rpc_loan_ff_Test_Cases
///         :project: PIPC
/// @endverbatim
class BT_server_a_rpc_loan_ff : public testing::Test
{
public:
    using TestServer = rte::App<rpc::LoanServerFireAndForget<int16_t>>;

    BT_server_a_rpc_loan_ff()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b", 0600, 1), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c", 0600, 2), ReturnCode::kOk);
        listener_a_c.start();

        PIPC_LOG_INFO() << "Transport is set up and reachable";

        // Registering a callback upon Request Reception
        auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                      [](BT_server_a_rpc_loan_ff& obj) {
                                                          PIPC_LOG_INFO() << "Calling executor. ";
                                                          obj.server.processNextRequest(utils::NoLock{});
                                                      },
                                                      *this});
        EXPECT_EQ(ret, ReturnCode::kOk);

        // Testing Executor registration and startOffer()
        server.registerExecutor({pipc::utils::CreateWithLambda{},
                                 [](BT_server_a_rpc_loan_ff& obj, const int16_t& request) { obj.executor(request); },
                                 *this});
        EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
        PIPC_LOG_INFO() << "Server is ready";
        Barrier.wait();
    }

    ~BT_server_a_rpc_loan_ff()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
        listener_a_c.stop();
    }

    void executor(const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";
        signal.post();
    }

    /** @brief The standalone runtime. */
    rte::StandaloneRuntime& runtime = rte::StandaloneRuntime::GetInstance(0);

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_b;
    network::Listener<transport::MsgDispatcher> listener_a_b{socket_a_b, runtime.getDispatcher()};

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_c;
    network::Listener<transport::MsgDispatcher> listener_a_c{socket_a_c, runtime.getDispatcher()};

    /** @brief Signal to notify ourselves when we have received a request. */
    utils::FastSemaphore signal{0, false};

    /** @brief The server. */
    TestServer server{NegotiationProviderId};
};

/// @addtogroup BT_server_a_rpc_loan_ff_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Connect, request, no reply test**
///
/// **Test Steps**
///
///     #. Create two sockets in the constructor of the test
///     #. Wait for the clients to connect
///     #. The server processes first request
///     #. The server processes the second request
///     #. Check that there are no more incoming requests
///
/// **Expected Result:**
///
///     Server can receive requests from the clients and does not send a reply back because of the Fire&Forget pattern
/// @endverbatim
TEST_F(BT_server_a_rpc_loan_ff, Connect_Request_No_Reply)
{
    // Wait until the clients are connected
    Barrier.wait();
    // Wait for two requests received
    signal.wait();
    signal.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest());
    // Notify the clients that we are done
    Barrier.wait();
}
