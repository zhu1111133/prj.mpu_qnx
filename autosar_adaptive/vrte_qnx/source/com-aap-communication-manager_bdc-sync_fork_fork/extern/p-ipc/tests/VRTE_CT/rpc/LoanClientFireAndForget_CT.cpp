//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins 1st prio
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
// Mockins 2nd prio
#include "agents/pipc/rte/StandaloneRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientFireAndForget.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "Messages.hpp"

// Other includes
#include "pipc/rte/App.hpp"

#include "gtest/gtest.h"

using namespace session;
using namespace protocol;
using namespace rpc;

using namespace testing;

namespace test
{
namespace rpc_ct
{
/**
 * @brief Basic function tests for a LoanClientFireAndForget.
 *
 * @defgroup CT_rpc_LoanClientFireAndForget_Tests
 * @verbatim embed:rst:leading-asterisks
 * .. test_spec:: LoanClientFireAndForget_CT
 *     :id: TS_CT_LoanClientFireAndForget
 *     :status: accepted
 *     :tests: SC_PIPC_RPC
 *     :tags: test_req_based
 *
 *         **Test Scope**
 *             TODO
 *
 *         **Test Design**
 *
 *            Testing the public APIs of LoanClientFireAndForget.
 * @endverbatim
 */
class LoanClientFireAndForget_CT : public testing::Test
{
public:
    LoanClientFireAndForget_CT()
    {
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), registerCbk).WillOnce(Return(clientPort));
        EXPECT_CALL(rte::StandaloneRuntime::GetInstance().getDispatcher(), unregisterCbk(clientPort));
    }

    /** @brief The socket to the server. */
    network::Socket socket;
    /** @brief The ProviderId used to connect to the server. */
    ProviderId providerId{1, 3, 37};

    const transport::Port serverPort   = 42;
    const transport::Port clientPort   = 1;
    const session::SessionId sessionId = 2;
};

/**
 * @test Common scenario with a TRequest = size_t.
 *
 * Initialize the client normally and send a request.
 */
TEST_F(LoanClientFireAndForget_CT, Request_OK)
{
    using TestClient = rte::App<LoanClientFireAndForget<size_t>>;
    TestClient client{providerId};

    // Initialize the client, will lead to connection request
    EXPECT_CALL(socket, trySend_(ContainsMsg(ConnectionRequestMsg(serverPort, clientPort, providerId))));
    client.onProviderOnline(socket, serverPort);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kBusy);

    // Receive a connection acknowledge
    auto pdu = ConnectionAcknowledgeMsg(client.endpoint_, serverPort, sessionId);
    ASSERT_EQ(client.endpoint_.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(client.endpoint_.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(client.getSessionLayer().sessionId_, sessionId);

    // Allocate a RPC request and send it
    {
        auto requestSample = client.allocate();
        ASSERT_TRUE(requestSample);
        loan::LoanId loanId{0, requestSample.getSampleId()};
        transport::Datagram<RequestMsg<loan::LoanId>> requestDatagram;
        requestDatagram.header().dstPort    = transport::MakePort(serverPort) | 1U;
        requestDatagram.payload().requestId = loanId.getSeqCnt();
        requestDatagram.payload().sessionId = sessionId;
        requestDatagram.payload().data      = loanId.get(0U);

        EXPECT_CALL(socket, trySend_(ContainsMsg(requestDatagram)));
        ASSERT_EQ(client.sendRequest(std::move(requestSample)), ReturnCode::kOk);
    }

    // Allocate a RPC request and send it
    {
        auto requestSample = client.allocate();
        ASSERT_TRUE(requestSample);
        loan::LoanId loanId{1, requestSample.getSampleId()};
        transport::Datagram<RequestMsg<loan::LoanId>> requestDatagram;
        requestDatagram.header().dstPort    = transport::MakePort(serverPort) | 1U;
        requestDatagram.payload().requestId = loanId.getSeqCnt();
        requestDatagram.payload().sessionId = sessionId;
        requestDatagram.payload().data      = loanId.get(0U);
        requestDatagram.payload().data      = loanId.get(0U);

        EXPECT_CALL(socket, trySend_(ContainsMsg(requestDatagram)));
        ASSERT_EQ(client.sendRequest(std::move(requestSample)), ReturnCode::kOk);
    }

    // Client destruction will lead to a disconnect notification
    EXPECT_CALL(socket, trySend_(ContainsMsg(DisconnectNotificationMsg(clientPort, serverPort))));
}

/**
 * @test Test constructor with custom sample configuration.
 */
TEST_F(LoanClientFireAndForget_CT, ConstructorSampleConfig)
{
    using TestClient = rte::App<LoanClientFireAndForget<size_t>>;
    loan::ClientConfiguration clientConfiguration{sizeof(size_t), 10U};
    TestClient client{providerId, clientConfiguration};
    ASSERT_EQ(client.samplePool_.stride_, clientConfiguration.sampleSize);
    ASSERT_EQ(client.samplePool_.sampleSlots_, clientConfiguration.sampleSlots);
}

} // namespace rpc_ct
} // namespace test
