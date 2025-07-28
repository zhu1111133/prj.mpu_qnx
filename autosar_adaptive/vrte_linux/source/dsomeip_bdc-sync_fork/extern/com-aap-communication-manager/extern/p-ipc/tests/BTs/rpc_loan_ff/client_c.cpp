#include "common.hpp"
#include "pipc/rpc/LoanClientFireAndForget.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace rpc;
using namespace pipc::pimp;

/**
 * @brief Some simple BT for a loan F&F RPC pattern.
 */
class BT_client_c : public testing::Test
{
public:
    using TestClient = rte::App<rpc::LoanClientFireAndForget<int16_t>>;

    BT_client_c()
    {
        // Connected sockets need to be available at the beginning of the test case
        Barrier.wait();
        EXPECT_EQ(socket_c_a.connect("sock_a_c", ConnectionMode::kStraight, 0), ReturnCode::kOk);
        listener_b_a.start();
    }

    ~BT_client_c()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_b_a.stop();
    }

    /** @brief The standalone runtime. */
    rte::StandaloneRuntime& runtime = rte::StandaloneRuntime::GetInstance(2);

    /** @brief One socket & listener for each process we communicate with. */
    network::Socket socket_c_a;
    network::Listener<transport::MsgDispatcher> listener_b_a{socket_c_a, runtime.getDispatcher()};

    /** @brief The client. */
    TestClient client{NegotiationProviderId};
};

/** @test Connect->Request->Reply pattern.
 *
 * Wait until we are connected, then send a request
 * and assert we receive the expected reply.
 */
TEST_F(BT_client_c, Connect_Request_Reply)
{
    client.onProviderOnline(socket_c_a, ServerPort);
    // Wait until we are connected.
    // We don't have a callback for this, so we have to spin.
    PIPC_LOG_INFO() << "Waiting for connection acknowledge." << std::endl;
    while (!client.isConnected())
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    // Notify that we are connected
    Barrier.wait();

    // Send a request
    int16_t request;
    request = 23232;
    PIPC_LOG_INFO() << "Sending request." << std::endl;
    ASSERT_EQ(client.sendRequest(request), ReturnCode::kOk);

    // Wait until the server is finished.
    Barrier.wait();
}
