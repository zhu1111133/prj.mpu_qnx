#include "common.hpp"
#include "pipc/rpc/LoanClient.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;
using namespace pipc::pimp;

/**
 * @brief Some simple BT for a loan RPC pattern.
 */
class BT_client_b : public testing::Test
{
public:
    using TestClient = rte::App<rpc::LoanClient<int32_t, int16_t>>;
    using Reply      = loan::SamplePtr<int32_t>;

    BT_client_b()
    {
        // Connected sockets need to be available at the beginning of the test case
        Barrier.wait();
        EXPECT_EQ(socket_b_a.connect("sock_a_b", ConnectionMode::kStraight, 0), ReturnCode::kOk);
        listener_b_a.start();
    }

    /**
     * @brief Callback used for our client.
     *
     * @remark
     * Test is still simple, we use hard-coded expectations in
     * this callback.
     */
    void receiveReply(Reply&& reply, RequestId requestId)
    {
        EXPECT_TRUE(reply);
        PIPC_LOG_INFO() << "Received a reply with value " << *reply << std::endl;
        // We send only one request, so requestId must be 0
        EXPECT_EQ(requestId, 0);
        // sent 12121 - expecting to receive the value doubled
        EXPECT_EQ(*reply, 24242);
        signal.post();
    }

    ~BT_client_b()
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
    TestClient client{NegotiationProviderId,
                      [this](Reply&& result, RequestId requestId) { receiveReply(std::move(result), requestId); }};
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
