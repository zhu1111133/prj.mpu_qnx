#include "common.hpp"
#include "pipc/rpc/ServerFireAndForget.hpp"

#include "gtest/gtest.h"
#include <iostream>

class BT_server_a : public testing::Test
{
public:
    using TestServer = rte::App<rpc::ServerFireAndForget<int16_t>>;
    using Executor   = pipc::utils::Command<void*, void(void*, const int16_t&)>;

    BT_server_a()
    {
        // Created sockets need to be available at the beginning
        // of the test case
        EXPECT_EQ(socket_a_b.create("sock_a_b"), ReturnCode::kOk);
        listener_a_b.start();
        EXPECT_EQ(socket_a_c.create("sock_a_c"), ReturnCode::kOk);
        listener_a_c.start();

        PIPC_LOG_INFO() << "Transport is set up and reachable" << std::endl;

        // Registering a callback upon Request Reception
        auto ret = server.registerRequestReceivedCbk([this]() {
            PIPC_LOG_INFO() << "Calling executor. " << std::endl;
            server.processNextRequest(utils::NoLock{});
        });
        EXPECT_EQ(ret, ReturnCode::kOk);

        // Testing Executor registration and startOffer()
        server.registerExecutor(Executor::Create<BT_server_a, &BT_server_a::executor>(this));
        EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
        PIPC_LOG_INFO() << "Server is ready" << std::endl;
        Barrier.wait();
    }

    ~BT_server_a()
    {
        // Shut down the listeners before the sockets get destroyed
        listener_a_b.stop();
        listener_a_c.stop();
    }

    void executor(const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << "." << std::endl;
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

/** @test Connect->Request->Reply pattern.
 *
 * Wait until clients are connected, then process a request
 * and end when they have received the reply.
 */
TEST_F(BT_server_a, Connect_Request_Reply)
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
