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
#include "pipc/rpc/ClientFireAndForget.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;

// clang-format off
/// @defgroup BT_rpc_ff_client_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_rpc_ff_client_b
///     :id: TS_BT_rpc_ff_client_b
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     - ReturnCode Client\::sendRequest(const ClientMsg\& reqMsg, ServerMsg\& repMsg)
///         - equivalence class testing method: applicable. Equivalence classes:
///             - nullptr
///             - reqMsg{} empty request
///             - reqMsg{val,...} (assuming that client is connected) valid request
///             - reqMsg{val,...} (assuming that client is NOT connected) valid request
///
///           The reqMsg{val,...} (while the client is connected) is tested in this BT. In other tests, namely UT_rpc (client), the other equi classes are involved and tested.
///
///         - boundary testing: not applicable, no limit values are considered.
///         - requirements testing: not applicable, no requirements are checked for RPC in PIPC. They are checked in COM, in tests.
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and expected behaviour of the function). Other functions of the class Client are as well tested in the Client code from rpc UT.
///
///     .. doxygengroup:: BT_rpc_ff_client_b_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class BT_rpc_ff_client_b : public testing::Test
{
public:
    using TestClient = rte::App<rpc::ClientFireAndForget<int16_t>>;

    BT_rpc_ff_client_b()
    {
        // Connected sockets need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b"), ReturnCode::kOk);
        listener_b_a.start();
    }

    ~BT_rpc_ff_client_b()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_a.stop();
    }

    /**
     * @brief The default MsgDispatcher from the transport runtime.
     */
    transport::MsgDispatcher& dispatcher = transport::Runtime::GetDispatcher();

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_b_a;
    network::Listener<transport::MsgDispatcher> listener_b_a{socket_b_a, dispatcher};

    /** @brief The client. */
    TestClient client{NegotiationProviderId};
};

// clang-format off
/// @addtogroup BT_rpc_ff_client_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Client B connecting to server, sending event, waiting for response from the server and analyzing the response content.**
///
/// **Test Steps**
///     #. create socket for client B
///     #. inform the provider that client B has become available
///     #. block pending until the client is connected to the server
///     #. notify when the client has managed to connect
///     #. construct the request: provide requestId and request body (number)
///     #. send the request to the server and make sure that the operation was successful
///     #. wait to receive a reply
///     #. wait for the client to reach the common point (end of execution) among with the other client/server.
///
/// **Expected Result:**
///     Client sends the request properly and receives NO response from the server, since it's a FireAndForget method.
///
/// @endverbatim
// clang-format on
TEST_F(BT_rpc_ff_client_b, Connect_Request)
{
    client.onProviderOnline(socket_b_a, ServerPort);
    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge.";
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected.
    Barrier.wait();

    // Send a request
    int16_t request;
    request = 12121;
    PIPC_LOG_INFO() << "Sending request.";
    ASSERT_EQ(client.sendRequest(request), ReturnCode::kOk);

    // Wait until the server is finished.
    Barrier.wait();
}
