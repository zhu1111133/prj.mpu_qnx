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

#include "common.hpp"

#include "gtest/gtest.h"
#include <iostream>

/// @defgroup BT_sd_rpc_loan_abort_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_rpc_loan_abort
///     :id: TS_BT_sd_rpc_loan_abort
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///    .. doxygengroup:: BT_sd_rpc_loan_abort_Test_Cases
///     :project: PIPC
///
/// @endverbatim

/// @addtogroup BT_sd_rpc_loan_abort_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Rpc Client and Server can successfully communicate after an abort**
///
/// **Test Steps**
///     #. Set up a server on app1 and app2 with different provider ids and offer them.
///     #. Set up a client on app1 and app2 and connect app1 to app2 and app2 to app1.
///     #. Do a request from both apps.
///     #. Make app2 abort.
///     #. Send dummy messages to app2 listener socket which is still alive.
///     #. Restart app2 and repeat test scenario.
///
/// **Expected Result:**
///      Clients receive replies before and after abort.
///
/// @endverbatim
TEST(BT_sd_rpc_loan_abort, Connect_Request_Reply)
{
    auto& sdRuntime = sd::Runtime::GetInstance("app1");

    // Set up the server
    TestServer server{providerId1, sdRuntime};
    startServer(server);

    /** @brief Signal to notify ourselves when we have received a reply. */
    utils::FastSemaphore signal{0, false};

    auto replyReceivedCbk = RpcClient::ReplyReceivedCbk::create(
        [](utils::FastSemaphore& signal, loan::SamplePtr<Reply>&& reply, RequestId requestId, bool) {
            EXPECT_TRUE(reply);
            PIPC_LOG_INFO() << "Received a reply with value " << *reply;
            // We send 2 requests, so requestId must be 0/1
            EXPECT_LE(requestId, 1);
            // sent 123 - expecting to receive the value doubled
            EXPECT_EQ(*reply, 246);
            signal.post();
        },
        signal);

    /** @brief The client. */
    TestClient client{providerId2, std::move(replyReceivedCbk), sdRuntime};

    auto scenario = [&]() {
        // Wait until we are connected
        waitClientStatus(client, true);
        // Notify that we are connected
        Barrier.wait();
        // Wait until the other app client is connected
        Barrier.wait();
        // Wait for the other app client to notify it has received a reply
        Barrier.wait();
        // There should be no more pending requests
        EXPECT_FALSE(server.processNextRequest());
        // Do a request to other app server
        doClientRequest(client, 123, signal);
    };
    scenario();

    // Wait until we are disconnected
    waitClientStatus(client, false);

    // Listener socket of app1-app2
    auto procSocket = client.endpoint_.getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().getSocket();

    // Fill socket queue with dummy messages
    for (int i = 0; i < 3; ++i)
    {
        RequestMsg<pipc::loan::LoanId> msg;
        protocol::internal::Datagram<decltype(msg), network::PtpLayer::Header, transport::PtpLayer::DataHeader> pdu;
        pdu.payload() = msg;
        procSocket->tx_->queue.template try_emplace<decltype(pdu)>(pdu);
    }

    // Notify other app to repeat scenario
    BarrierAppAborted1.wait();

    // Repeat
    scenario();
}
