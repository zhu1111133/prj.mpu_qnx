/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "pipc/rpc/Server.hpp"

// Other includes
#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

class BT_server_a : public testing::Test
{
public:
    using TestServer = sd::App<rpc::Server<int32_t, int16_t>>;
    using Executor   = pipc::utils::Command<void*, void(void*, int32_t&, const int16_t&)>;

    BT_server_a()
    {
        sd::Runtime::GetInstance("server_a");
    }

    ~BT_server_a()
    {
    }
    void executor(int32_t& reply, const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << "." << std::endl;
        reply = request * 2;
    }
};

/** @test Connect->Request->Reply pattern.
 *
 * Wait until clients are connected, then process a request
 * and end when they have received the reply.
 */
TEST_F(BT_server_a, Connect_Request_Reply)
{
    // Set up the server
    TestServer server{NegotiationProviderId, sd::Runtime::GetInstance()};

    auto ret = server.registerRequestReceivedCbk([&server]() {
        PIPC_LOG_INFO() << "Calling executor. " << std::endl;
        server.processNextRequest(utils::NoLock{});
    });
    EXPECT_EQ(ret, ReturnCode::kOk);

    ret = server.registerExecutor(Executor::Create<BT_server_a, &BT_server_a::executor>(this));
    EXPECT_EQ(ret, ReturnCode::kOk);

    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    PIPC_LOG_INFO() << "Server is ready" << std::endl;

    // Wait until the clients are connected
    Barrier.wait();
    // Wait for the clients to notify they have received a reply
    Barrier.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest());
}
