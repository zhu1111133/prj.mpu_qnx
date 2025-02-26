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

// Unit under Test
#include "pipc/rpc/Client.hpp"

// Other includes
#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;

/// @defgroup BT_sd_rpc_client_b_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_rpc_client_b
///     :id: TS_BT_sd_rpc_client_b
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Extended Test Method Rationale**
///
///     - ReturnCode Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
///
///         - equivalence class testing method: not applicable, we only test the positive case where clients send
///           sendRequest.
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and
///           expected behaviour of the function). Other functions of the class Client are as well tested in the Client
///           code from rpc UT.
///
///     .. doxygengroup:: BT_sd_rpc_client_b_Test_Cases
///        :project: PIPC
///
/// @endverbatim

class BT_sd_rpc_client_b : public testing::Test
{
public:
    using TestClient = sd::App<rpc::Client<int32_t, int16_t>>;
    using Reply      = utils::Optional<int32_t>;

    BT_sd_rpc_client_b()
    {
        sd::Runtime::GetInstance("client_b");
    }

    ~BT_sd_rpc_client_b()
    {
    }
};

/// @addtogroup BT_sd_rpc_client_b_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Client B connects to server, sends a request and waits for correct response from server**
///
/// **Test Steps**
///
///     #. Set up a callback for client for receiving and verifying response from server.
///     #. Set up a client.
///     #. Block pending until the client is connected to the server.
///     #. Notify when the client has managed to connect.
///     #. Construct the request: provide requestId(0) and request body(12121).
///     #. Send a request.
///     #. Wait to receive a response.
///     #. Check that the requestID is equal to 0 and the value of the request body is twice the value sent(24242).
///     #. Wait for the client to reach the common point (end of execution) among with the other client/server.
///
/// **Expected Result:**
///
///     Client sends the request properly and receives the valid response back with requestId equal to 0 and request
///     body equal to 24242, from the server.
///
/// @endverbatim
TEST_F(BT_sd_rpc_client_b, Connect_Request_Reply)
{
    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    auto replyReceivedCbk = rpc::Client<int32_t, int16_t>::ReplyReceivedCbk::create(
        [](utils::FastSemaphore& signal, const Reply& reply, RequestId requestId) {
            EXPECT_TRUE(reply.hasValue());
            PIPC_LOG_INFO() << "Received a reply with value " << reply.value();
            // We send only one request, so requestId must be 0
            EXPECT_EQ(requestId, 0);
            // sent 12121 - expecting to receive the value doubled
            EXPECT_EQ(reply.value(), 24242);
            signal.post();
        },
        signal);

    /** @brief The client. */
    TestClient client{NegotiationProviderId, std::move(replyReceivedCbk), sd::Runtime::GetInstance()};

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
