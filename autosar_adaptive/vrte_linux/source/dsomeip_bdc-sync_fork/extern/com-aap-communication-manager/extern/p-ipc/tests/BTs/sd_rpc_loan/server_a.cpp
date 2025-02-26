/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#include "pipc/rpc/LoanServer.hpp"

// Other includes
#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

class BT_server_a : public testing::Test
{
public:
    using TestServer = sd::App<rpc::LoanServer<int32_t, int16_t>>;
    using Executor   = pipc::utils::Command<void*, void(void*, int32_t&, const int16_t&)>;

    static void SetUpTestSuite()
    {
        // Verify that we can run this app without root privileges
        SwitchToNonRoot(9998);
        sd::Runtime::GetInstance("server_a");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRoot();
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
    auto& sdRuntime = sd::Runtime::GetInstance();

    // Set up the server
    TestServer server{NegotiationProviderId, sdRuntime};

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

    // last sync to ensure that the clients unlinking to the file deleted it before the server goes out of scope
    Barrier.wait();
}
