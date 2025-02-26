//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "RootlessExecution.hpp"
#include "SharedBarrier.hpp"
#include "pipc/Config.hpp"

#define protected public
#include "pipc/rpc/LoanClient.hpp"
#undef protected

#include "pipc/rpc/LoanServer.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"

using namespace pipc;
using namespace rpc;

static SharedBarrier Barrier{"barrier_2_procs", 2};
static SharedBarrier BarrierAppAborted1{"barrier_abort_2_1", 2};
static session::ProviderId providerId1{1, 33, 7};
static session::ProviderId providerId2{2, 2, 8};

using RpcClient  = rpc::LoanClient<int32_t, int16_t>;
using TestClient = sd::App<RpcClient>;
using RpcServer  = rpc::LoanServer<int32_t, int16_t>;
using TestServer = sd::App<RpcServer>;
using Reply      = int32_t;
using Executor   = pipc::utils::Command<void(utils::Placeholder&, int32_t&, const int16_t&)>;

class MethodExecutor
{
public:
    void executor(int32_t& reply, const int16_t& request)
    {
        PIPC_LOG_INFO() << "Executing a request with value " << request << ".";
        reply = request * 2;
    }
};

static inline void startServer(TestServer& server)
{
    auto ret = server.registerRequestReceivedCbk({pipc::utils::CreateWithLambda{},
                                                  [](TestServer& server) {
                                                      PIPC_LOG_INFO() << "Calling executor. ";
                                                      server.processNextRequest(utils::NoLock{});
                                                  },
                                                  server});
    EXPECT_EQ(ret, ReturnCode::kOk);

    MethodExecutor methodExecutor;
    ret = server.registerExecutor(Executor::create<decltype(&MethodExecutor::executor), &MethodExecutor::executor>(
        *static_cast<MethodExecutor*>(&methodExecutor)));

    EXPECT_EQ(ret, ReturnCode::kOk);

    EXPECT_EQ(server.startOffer(), ReturnCode::kOk);
    PIPC_LOG_INFO() << "Server is ready";
}

static inline void waitClientStatus(TestClient& client, bool connect)
{
    while (!(client.isConnected() == connect))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

static inline void doClientRequest(TestClient& client, int16_t request, utils::FastSemaphore& sem)
{
    // Send a request and wait until our receive callback has been called, then we can quit.
    RequestId requestId;
    PIPC_LOG_INFO() << "Sending request.";
    ASSERT_EQ(client.sendRequest(request, requestId), ReturnCode::kOk);

    sem.wait();
    // Notify that we have received the reply
    Barrier.wait();
}

static inline void app2Scenario(bool abort)
{
    auto& sdRuntime = sd::Runtime::GetInstance("app2");

    TestServer server{providerId2, sdRuntime};
    startServer(server);

    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    auto replyReceivedCbk = RpcClient::ReplyReceivedCbk::create(
        [](utils::FastSemaphore& signal, loan::SamplePtr<Reply>&& reply, RequestId requestId, bool) {
            EXPECT_TRUE(reply);
            PIPC_LOG_INFO() << "Received a reply with value " << *reply;
            // We send only one request, so requestId must be 0
            EXPECT_EQ(requestId, 0);
            // sent 12121 - expecting to receive the value doubled
            EXPECT_EQ(*reply, 24242);
            signal.post();
        },
        signal);

    /** @brief The client. */
    TestClient client{providerId1, std::move(replyReceivedCbk), sdRuntime};

    // Wait until we are connected
    waitClientStatus(client, true);

    // Notify that we are connected
    Barrier.wait();

    // Wait until the other app client is connected
    Barrier.wait();

    doClientRequest(client, 12121, signal);

    // Wait for the other app client to notify it has received a reply
    Barrier.wait();
    // There should be no more pending requests
    EXPECT_FALSE(server.processNextRequest());

    PIPC_LOG_INFO() << "finish scenario";

    if (abort)
    {
        // Abort with exit code 0
        _Exit(0);
    }
}