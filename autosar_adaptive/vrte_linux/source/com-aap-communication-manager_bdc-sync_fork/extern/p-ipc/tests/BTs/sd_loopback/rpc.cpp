/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "Barrier.hpp"
#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/rpc/Client.hpp"
#include "pipc/rpc/Server.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;
using namespace rpc;

/**
 * @brief Binary tests for RPC classes.
 */
class BT_sd_loopback_rpc : public testing::Test
{
public:
    using TestServer = sd::App<Server<uint8_t, void>>;
    using TestClient = sd::App<Client<uint8_t, void>>;
    using Executor   = pipc::utils::Command<void*, void(void*, uint8_t&)>;

    BT_sd_loopback_rpc()
    {
        // Set up the server to process requests synchronously
        EXPECT_EQ(server.registerExecutor(Executor::Create<BT_sd_loopback_rpc, &BT_sd_loopback_rpc::executor>(this)),
                  ReturnCode::kOk);
        EXPECT_EQ(server.registerRequestReceivedCbk([this]() { server.processNextRequest(utils::NoLock{}); }),
                  ReturnCode::kOk);
        EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    }

    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("sd_loopback");
    }

    /** @brief The server's executor. */
    void executor(uint8_t& val)
    {
        val = 42U;
        PIPC_LOG_DEBUG() << "Server: Request received." << std::endl;
    }

    /** @brief The client's request received callback. */
    void onReplyReceived(const pipc::utils::Optional<uint8_t>& reply, RequestId)
    {
        PIPC_LOG_DEBUG() << "Client: Reply received." << std::endl;
        EXPECT_EQ(reply, 42U);
        signal.post();
        std::this_thread::sleep_for(std::chrono::seconds(1));
        ASSERT_FALSE(clientDestroyed);
    }

    /** @brief ProviderId of the RPC relation. */
    session::ProviderId providerId{12, 10, 1};
    /** @brief Server sending the reply. */
    TestServer server{providerId, sd::Runtime::GetInstance()};
    /** @brief A signal. */
    utils::FastSemaphore signal{0, false};
    /** @brief A flag to check whether the client destructor has already finished. */
    bool clientDestroyed{false};
};

/**
 * @test Correct functionality of the SD Runtime's thread sync mechanism during object destruction.
 *
 * In the main thread, a rpc client is constructed and sends a request to a rpc server.
 * The thread then waits on a signal, which is posted by the client's
 * request received callback in a pimp thread. After receiving the signal, the
 * client gets immediately destroyed and a boolean flag clientDestroyed is set, which represents the destruction.
 *
 * After posting the signal, the request received callback stalls for one second,
 * checks the clientDestroyed flag and then returns.
 *
 * Expectation:
 * The main thread is also stalled for one second, so that the request received
 * callback finishes before destruction of the client. Also the clientDestroyed flag
 * is false in the request received callback.
 */
TEST_F(BT_sd_loopback_rpc, Destruction_ThreadSync)
{
    {
        TestClient client{providerId,
                          [this](const pipc::utils::Optional<uint8_t>& reply, RequestId requestId) {
                              onReplyReceived(reply, requestId);
                          },
                          sd::Runtime::GetInstance()};

        PIPC_LOG_DEBUG() << "Waiting for connection." << std::endl;
        do
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        } while (client.getSessionLayer().getState() != protocol::LayerState::kValid);
        PIPC_LOG_DEBUG() << "Client is connected." << std::endl;

        RequestId requestId;
        ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);

        PIPC_LOG_DEBUG() << "Waiting for signal." << std::endl;
        signal.wait();
    }
    clientDestroyed = true;
    PIPC_LOG_DEBUG() << "Client destroyed." << std::endl;
}
