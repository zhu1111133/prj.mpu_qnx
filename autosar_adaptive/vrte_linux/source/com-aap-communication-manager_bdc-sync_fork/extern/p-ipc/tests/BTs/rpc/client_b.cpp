#include "common.hpp"
#include "pipc/rpc/Client.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;

/**
 * @brief Some simple BT for a RPC pattern.
 */
class BT_client_b : public testing::Test
{
public:
    using TestClient = rte::App<rpc::Client<int32_t, int16_t>>;
    using Reply      = utils::Optional<int32_t>;

    BT_client_b()
    {
        // Connected sockets need to be available at the beginning
        // of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b"), ReturnCode::kOk);
        listener_b_a.start();
    }

    /**
     * @brief Callback used for our client.
     *
     * @remark
     * Test is still simple, we use hard-coded expectations in
     * this callback.
     */
    void receiveReply(const Reply& reply, RequestId requestId)
    {
        EXPECT_TRUE(reply.hasValue());
        PIPC_LOG_INFO() << "Received a reply with value " << reply.value() << std::endl;
        // We send only one request, so requestId must be 0
        EXPECT_EQ(requestId, 0);
        // sent 12121 - expecting to receive the value doubled
        EXPECT_EQ(reply.value(), 24242);
        signal.post();
    }

    ~BT_client_b()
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

    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    /** @brief The client. */
    TestClient client{NegotiationProviderId,
                      [this](const Reply& result, RequestId requestId) { receiveReply(result, requestId); }};
};

/** @test Connect->Request->Reply pattern.
 *
 * Wait until we are connected, then send a request
 * and assert we receive the expected reply.
 */
TEST_F(BT_client_b, Connect_Request_Reply)
{
    client.onProviderOnline(socket_b_a, ServerPort);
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
    request = 12121;
    PIPC_LOG_INFO() << "Sending request." << std::endl;
    ASSERT_EQ(client.sendRequest(request, requestId), ReturnCode::kOk);

    signal.wait();
    // Notify that we have received the reply
    Barrier.wait();
}
