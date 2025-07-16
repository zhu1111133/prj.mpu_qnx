/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#include "pipc/rpc/Client.hpp"

// Other includes
#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;

/**
 * @brief Some simple BT for a RPC pattern.
 */
class BT_client_c : public testing::Test
{
public:
    using TestClient = sd::App<rpc::Client<int32_t, int16_t>>;
    using Reply      = utils::Optional<int32_t>;

    BT_client_c()
    {
        sd::Runtime::GetInstance("client_c");
    }

    ~BT_client_c()
    {
    }
};

/** @test Connect->Request->Reply pattern.
 *
 * Wait until we are connected, then send a request
 * and assert we receive the expected reply.
 */
TEST_F(BT_client_c, Connect_Request_Reply)
{
    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    auto replyReceivedCbk = [&signal](const Reply& reply, RequestId requestId) {
        EXPECT_TRUE(reply.hasValue());
        PIPC_LOG_INFO() << "Received a reply with value " << reply.value() << std::endl;
        // We send only one request, so requestId must be 0
        EXPECT_EQ(requestId, 0);
        // sent 23232 - expecting to receive the value doubled
        EXPECT_EQ(reply.value(), 46464);
        signal.post();
    };

    /** @brief The client. */
    TestClient client{NegotiationProviderId, replyReceivedCbk, sd::Runtime::GetInstance()};

    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge." << std::endl;
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected
    Barrier.wait();

    // Send a request and wait until our receive callback has been called, then we can quit.
    RequestId requestId;
    int16_t request;
    request = 23232;
    PIPC_LOG_INFO() << "Sending request." << std::endl;
    ASSERT_EQ(client.sendRequest(request, requestId), ReturnCode::kOk);

    signal.wait();
    // Notify that we have received the reply
    Barrier.wait();
}
