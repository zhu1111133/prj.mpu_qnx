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
#include "pipc/rpc/LoanClient.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;
using namespace pipc::pimp;

/// @defgroup BT_rpc_loan_client_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_rpc_loan_client_b
///     :id: TS_BT_rpc_loan_client_b
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Extended Test Method Rational**
///
///     - ReturnCode LoanClient\::sendRequest(const ClientMsg\& reqMsg, ServerMsg\& repMsg)
///
///         - equivalence class testing method: applicable. Equivalence classes:
///
///             - nullptr
///             - reqMsg{} empty request
///             - reqMsg{val,...} (assuming that client is connected) valid request
///             - reqMsg{val,...} (assuming that client is NOT connected) valid request
///
///           The reqMsg{val,...} (while the client is connected) is tested in this BT. In other tests, namely UT_rpc
///           (client), the other equi classes are involved and tested.
///
///         - boundary testing: not applicable, no limit values are considered.
///         - requirements testing: not applicable, no requirements are checked for RPC in PIPC. They are checked in
///           COM, in tests.
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and
///           expected behaviour of the function). Other functions of the class Client are as well tested in the Client
///           code from rpc UT.
///
///     .. doxygengroup:: BT_rpc_loan_client_b_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_rpc_loan_client_b : public testing::Test
{
public:
    using TestClient = rte::App<rpc::LoanClient<int32_t, int16_t>>;
    using Reply      = loan::SamplePtr<int32_t>;

    BT_rpc_loan_client_b()
    {
        // Connected sockets need to be available at the beginning of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b", ConnectionMode::kStraight, 0), ReturnCode::kOk);
        listener_b_a.start();
    }

    /**
     * @brief Callback for client
     * @param reply The reply received on the socket
     * @param requestId The request ID that is part of the reply
     * @return void No return.
     */
    void receiveReply(Reply&& reply, RequestId requestId)
    {
        EXPECT_TRUE(reply);
        PIPC_LOG_INFO() << "Received a reply with value " << *reply;
        // We send only one request, so requestId must be 0
        EXPECT_EQ(requestId, 0);
        // sent 12121 - expecting to receive the value doubled
        EXPECT_EQ(*reply, 24242);
        signal.post();
    }

    ~BT_rpc_loan_client_b()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_a.stop();
    }

    /** @brief The standalone runtime. */
    rte::StandaloneRuntime& runtime = rte::StandaloneRuntime::GetInstance(1);

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_b_a;
    network::Listener<transport::MsgDispatcher> listener_b_a{socket_b_a, runtime.getDispatcher()};

    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    /** @brief The client. */
    loan::ClientConfiguration clientConfiguration{sizeof(pipc::rpc::Sample<uint32_t, uint16_t>), MAX_LOANS};
    TestClient client{NegotiationProviderId,
                      rpc::LoanClient<int32_t, int16_t>::ReplyReceivedCbk::create(
                          [](BT_rpc_loan_client_b& obj, Reply&& result, RequestId requestId, bool) {
                              obj.receiveReply(std::move(result), requestId);
                          },
                          *this),
                      clientConfiguration};
};

/// @addtogroup BT_rpc_loan_client_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Client B waits until provider becomes online, connects to the server, sends the event, waiting for
/// response from the server and analyzing the response content.**
///
/// **Test Steps**
///
///     #. create socket for client B
///     #. inform the provider that client B has become available and wait for the provider to become online.
///     #. block pending until the client is connected to the server, try to connect with a poll rate of 10 seconds
///        (every 10 seconds attempting to connect)
///     #. notify when the client has managed to connect
///     #. construct the request: provide requestId and request body (number)
///     #. send the request to the server and make sure that the operation was successful
///     #. wait to receive a reply
///     #. wait for the client to reach the common point (end of execution) among with the other client/server.
///
/// **Expected Result:**
///
///     Client sends the request properly and receives the valid response back, from the server.
///
/// @endverbatim
TEST_F(BT_rpc_loan_client_b, Connect_Request_Reply)
{
    client.onProviderOnline(socket_b_a, ServerPort);
    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge.";
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected
    Barrier.wait();

    // Send a request and wait until our receive callback has been called, then we can quit.
    RequestId requestId;
    int16_t request;
    request = 12121;
    PIPC_LOG_INFO() << "Sending request.";
    ASSERT_EQ(client.sendRequest(request, requestId), ReturnCode::kOk);

    signal.wait();
    // Notify that we have received the reply
    Barrier.wait();
}
