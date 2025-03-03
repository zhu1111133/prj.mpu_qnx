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
#include "pipc/rpc/ServerFireAndForget.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_rpc_ff_server_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_rpc_ff_server_a
///     :id: TS_BT_rpc_ff_server_a
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     - bool pipc\::rpc\::ServerFireAndForget\<TRequest, RpcRequestsQueueSize\>\::processNextRequest()
///
///         - equivalence class testing method: applicable, classes identified are:
///
///             - call with empty queue
///             - call with queue containing elements (not full)
///
///           In this BT, only the first case is tested. The second case is tested in ServerFireAndForget_UT.
///
///         - boundary testing: not applicable, method has no limit values that are being tested.
///         - requirements testing: not applicable, this is just the constructor of the test class
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the fact that
///           the requests queue should be empty)
///
///     .. doxygengroup:: BT_rpc_ff_server_a_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_rpc_ff_server_a : public testing::Test
{
public:
    using TestServer = rte::App<rpc::ServerFireAndForget<int16_t>>;
    using Executor   = pipc::utils::Command<void(utils::Placeholder&, const int16_t&)>;

    BT_rpc_ff_server_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();

        PIPC_LOG_INFO() << "Transport is set up and reachable";

        // Registering a callback upon Request Reception
        auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                      [](BT_rpc_ff_server_a& obj) {
                                                          PIPC_LOG_INFO() << "Calling executor. ";
                                                          obj.server.processNextRequest(utils::NoLock{});
                                                      },
                                                      *this});
        EXPECT_EQ(ret, ReturnCode::kOk);

        // Testing Executor registration and startOffer()
        server.registerExecutor(
            Executor::create<decltype(&BT_rpc_ff_server_a::executor), &BT_rpc_ff_server_a::executor>(*this));
        EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
        PIPC_LOG_INFO() << "Server is ready";
        Barrier.wait();
    }

    ~BT_rpc_ff_server_a()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
        listener_a_c.stop();
    }

    /**
     * @brief Callback for server
     * @param request The request received on the socket
     * @return void No return.
     */
    void executor(const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";
        signal.post();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_b;
    network::Listener<transport::MsgDispatcher> listener_a_b{socket_a_b, dispatcher};

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_a_c;
    network::Listener<transport::MsgDispatcher> listener_a_c{socket_a_c, dispatcher};

    /** @brief Signal to notify ourselves when we have received a request. */
    utils::FastSemaphore signal{0, false};

    /** @brief The server. */
    TestServer server{NegotiationProviderId};
};

/// @addtogroup BT_rpc_ff_server_a_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Server A is listening and accepting the 2 clients, b and c.**
///
/// **Test Steps**
///
///     #. create socket on server A to accept client B
///     #. create socket on server A to accept client C
///     #. wait until both clients B and C are connected and send the requests (block pending)
///     #. block pending until both requests are intercepted by the server
///     #. construct the response: provide response (doubled number from request that was received)
///     #. after receiving both requests and sending responses, make sure no requests are received further.
///
/// **Expected Result:**
///
///     Server receives exactly 2 requests and does not send the response back (fireAndForget method is involved in this
///     test).
///
/// @endverbatim
TEST_F(BT_rpc_ff_server_a, Connect_Request)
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
