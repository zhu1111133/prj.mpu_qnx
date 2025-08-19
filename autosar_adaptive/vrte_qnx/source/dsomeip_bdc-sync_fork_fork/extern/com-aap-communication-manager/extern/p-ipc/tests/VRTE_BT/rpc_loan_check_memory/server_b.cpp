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
#include "pipc/rpc/LoanServer.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_rpc_loan_check_memory_server_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_rpc_loan_check_memory_server_b
///     :id: TS_BT_rpc_loan_check_memory_server_b
///     :status: accepted
///     :tests:
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     -  bool pipc\::rpc\::LoanServerUntyped\<VoidReply, VoidRequest, RpcRequestsQueueSize\>\::processNextRequest()
///
///         - equivalence class testing method: applicable, classes identified are:
///
///             - call with empty queue
///             - call with queue containing elements (not full)
///
///           In this BT, only the first case is tested. The second case is tested in LoanServer_UT.
///
///         - boundary testing: it is applicable, the number of loans is set to MAX LOANS in the server configuration.
///         - requirements testing: not applicable, this is just the constructor of the test class
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the fact that
///           the requests queue should be empty)
///
///     .. doxygengroup:: BT_rpc_loan_check_memory_server_b_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_rpc_loan_check_memory_server_b : public testing::Test
{
public:
    using TestServer = rte::App<rpc::LoanServer<int32_t, int16_t>>;
    using Executor   = pipc::utils::Command<void(utils::Placeholder&, int32_t&, const int16_t&)>;

    BT_rpc_loan_check_memory_server_b()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_b_d.create("sock_b_d", 0600, 3), ReturnCode::kOk);
        listener_b_d.start();

        PIPC_LOG_INFO() << "Transport is set up and reachable";

        // Registering a callback upon Request Reception
        auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                      [](BT_rpc_loan_check_memory_server_b& obj) {
                                                          PIPC_LOG_INFO() << "Calling executor. ";
                                                          obj.server.processNextRequest(pipc::utils::NoLock{});
                                                      },
                                                      *this});
        EXPECT_EQ(ret, ReturnCode::kOk);

        // Testing Executor registration and startOffer()
        server.registerExecutor(Executor::create<decltype(&BT_rpc_loan_check_memory_server_b::executor),
                                                 &BT_rpc_loan_check_memory_server_b::executor>(*this));
        EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
        PIPC_LOG_INFO() << "Server is ready";
        Barrier.wait();
    }

    ~BT_rpc_loan_check_memory_server_b()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_d.stop();
    }

    /**
     * @brief Callback for server
     * @param reply The reply sent on the socket
     * @param request The request received on the socket
     */

    void executor(int32_t& reply, const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";

        reply = request * 2;
    }

    /** @brief The standalone runtime. */
    rte::StandaloneRuntime& runtime = rte::StandaloneRuntime::GetInstance(2);

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_b_d;
    network::Listener<transport::MsgDispatcher> listener_b_d{socket_b_d, runtime.getDispatcher()};

    /** @brief The server. */
    TestServer server{NegotiationProviderIdB};
};

/// @addtogroup BT_rpc_loan_check_memory_server_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Server B is listening and accepting the 2 clients, b and c.**
///
/// **Test Steps**
///
///     #. create socket on server B to accept client C
///     #. create socket on server B to accept client D
///     #. wait until both clients C and D are connected and send the requests (block pending)
///     #. block pending until both requests are intercepted by the server
///     #. construct the response: provide response (doubled number from request that was received)
///     #. after receiving both requests and sending responses, make sure no requests are received further.
///
/// **Expected Result:**
///
///     Server receives exactly 2 requests and is able to send the response back.
///
/// @endverbatim
TEST_F(BT_rpc_loan_check_memory_server_b, Connect_Request_Reply)
{
    // Wait until the clients are connected
    Barrier.wait();
    // Wait for the clients to notify they have received a reply
    Barrier.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest());
}
