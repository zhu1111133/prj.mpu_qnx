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

#include "Barrier.hpp"
#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/rpc/Client.hpp"
#include "pipc/rpc/Server.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;
using namespace rpc;

/// @defgroup BT_sd_loopback_rpc_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_loopback_rpc
///     :id: TS_BT_sd_loopback_rpc
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_interface
///
///     **Test Design**
///
///         Main scope of this test is to check the the calling of doUnregistration() and threadSync() of the PIPC
///         components before the destructor is called. See related Defect fix 30925 and Defect 30919
///
///     **Test techniques rationale:**
///
///         - equivalence classes testing: not applicable due to the design of the BT
///         - boundary testing: not applicable, due to the scope of this BT
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, testing of the destruction sequence and the calls of methods right before
///           the destructor
///
///     .. doxygengroup:: BT_sd_loopback_rpc_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_sd_loopback_rpc : public testing::Test
{
public:
    using TestServer = sd::App<Server<uint8_t, void>>;
    using TestClient = sd::App<Client<uint8_t, void>>;
    using Executor   = pipc::utils::Command<void(utils::Placeholder&, uint8_t&)>;

    BT_sd_loopback_rpc()
    {
        // Set up the server to process requests synchronously
        EXPECT_EQ(server.registerExecutor(
                      Executor::create<decltype(&BT_sd_loopback_rpc::executor), &BT_sd_loopback_rpc::executor>(*this)),
                  ReturnCode::kOk);
        EXPECT_EQ(server.registerRequestReceivedCbk(
                      {pipc::utils::CreateWithLambda{},
                       [](BT_sd_loopback_rpc& obj) { obj.server.processNextRequest(utils::NoLock{}); },
                       *this}),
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
        PIPC_LOG_DEBUG() << "Server: Request received.";
    }

    /** @brief The client's request received callback. */
    void onReplyReceived(const pipc::utils::Optional<uint8_t>& reply, RequestId)
    {
        PIPC_LOG_DEBUG() << "Client: Reply received.";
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

/// @addtogroup BT_sd_loopback_rpc_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Destruction ThreadSync**
///
/// **Test Steps**
///
///     #. In the main thread, a rpc client is constructed and sends a request to a rpc server.
///     #. The thread then waits on a signal, which is posted by the client's request received callback in a pimp thread
///     #. After receiving the signal, the client gets immediately destroyed and a boolean flag clientDestroyed is set,
///        which represents the destruction.
///     #. After posting the signal, the request received callback stalls for one second,
///        checks the clientDestroyed flag and then returns.
///
/// **Expected Result:**
///
///     #. The main thread is also stalled for one second, so that the request received
///        callback finishes before destruction of the client. Also the clientDestroyed flag
///        is false in the request received callback.
///
/// @endverbatim
TEST_F(BT_sd_loopback_rpc, Destruction_ThreadSync)
{
    {
        TestClient client{providerId,
                          Client<uint8_t, void>::ReplyReceivedCbk::create(
                              [](decltype(*this)& obj,
                                 const pipc::utils::Optional<uint8_t>& reply,
                                 RequestId requestId) { obj.onReplyReceived(reply, requestId); },
                              *this),
                          sd::Runtime::GetInstance()};

        PIPC_LOG_DEBUG() << "Waiting for connection.";
        do
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        } while (client.getSessionLayer().getState() != protocol::LayerState::kValid);
        PIPC_LOG_DEBUG() << "Client is connected.";

        RequestId requestId;
        ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);

        PIPC_LOG_DEBUG() << "Waiting for signal.";
        signal.wait();
    }
    clientDestroyed = true;
    PIPC_LOG_DEBUG() << "Client destroyed.";
}
