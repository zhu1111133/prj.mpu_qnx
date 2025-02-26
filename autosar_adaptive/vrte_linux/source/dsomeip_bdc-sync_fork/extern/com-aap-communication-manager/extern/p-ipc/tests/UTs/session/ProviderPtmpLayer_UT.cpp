/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/protocol/Protocol.hpp"
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"
#include "mockins/pipc/protocol/PtpEndpoint.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#define private public
#include "pipc/session/ProviderPtmpLayer.hpp"
#undef private

// Other includes
#include "pipc/network/PtmpLayer.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/session/ProviderPtmpLayer.hpp"
#include "pipc/session/ProviderPtpLayer.hpp"
#include "pipc/transport/PtmpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"

//#include <array>
#include <gtest/gtest.h>

using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace session;
using namespace ::testing;
using namespace transport;

static constexpr ProviderId MyProviderId{1, 2, 3};

/**
 * @brief Basic function test.
 */
class ProviderPtmpLayer_UT : public ::testing::Test
{
public:
    using Endpoint     = Mock_PtmpEndpoint<6U,
                                       network::PtpLayer,
                                       transport::PtpLayer,
                                       session::ProviderPtpLayer,
                                       Mock_DefaultLayer,
                                       network::PtmpLayer,
                                       transport::PtmpLayer,
                                       ProviderPtmpLayer,
                                       Mock_DefaultLayer>;
    using UserEndpoint = Endpoint::PtpEndpoint;

    ProviderPtmpLayer_UT()
    {
    }

    ProviderPtmpLayer providerPtmpLayer;
    network::Socket userSocket;
    Endpoint ptmpEndpoint;
};

/**
 * @test All actions & state transitions within onNotification.
 */
TEST_F(ProviderPtmpLayer_UT, onNotification)
{
    UserEndpoint userEndPoint;

    using S0 = LayerState;
    using S1 = LayerState;
    using E  = LayerStateChange;

    /** @brief Definition of a test case for onNotification. */
    struct OnNotificationTestCase
    {
        /** @brief The initial state of the layer. */
        LayerState stateIn;
        /** @brief The incoming state change notification. */
        LayerStateChange event;
        /** @brief The expected state of the layer. */
        LayerState stateOut;
    };

    // List of all cases we want to test
    // Invalid events are listed and tested, in this case the expected outputs are equal to the initial states
    OnNotificationTestCase testCases[] = {
        // No. 0
        {S0::kInvalid, E::kInvalid, S1::kInvalid},
        // No. 1
        {S0::kInvalid, E::kValid, S1::kInvalid},
        // No. 2
        {S0::kInvalid, E::kIdle, S1::kInvalid},
        // No. 3
        {S0::kValid, E::kInvalid, S1::kValid},
        // No. 4
        {S0::kValid, E::kValid, S1::kValid},
        // No. 5
        {S0::kValid, E::kIdle, S1::kValid},
        // No. 6
        {S0::kIdle, E::kInvalid, S1::kIdle},
        // No. 7
        {S0::kIdle, E::kValid, S1::kIdle},
        // No. 8
        {S0::kIdle, E::kIdle, S1::kIdle},
        // No. 9
        {S0::kBusy, E::kInvalid, S1::kInvalid},
        // No. 10
        {S0::kBusy, E::kValid, S1::kIdle},
        // No. 11
        {S0::kBusy, E::kIdle, S1::kBusy},
    };

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        std::cout << "TestCase no. " << i << std::endl;

        // Set the initial state
        providerPtmpLayer.state_ = testCase.stateIn;

        // Trigger the event
        providerPtmpLayer.onNotification<protocol::kSession>(ptmpEndpoint, testCase.event, userEndPoint);

        // Assert that the state of the layer is as expected
        ASSERT_EQ(providerPtmpLayer.getState(), testCase.stateOut);
    }
}

/**
 * @test Receiving a message with incorrect Session Id.
 */
TEST_F(ProviderPtmpLayer_UT, receive_incorrectSessionId)
{
    UserEndpoint::Message<UserMsg, protocol::kSession> receivedMsg;
    receivedMsg.header().sessionId = 5U;

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);
}

/**
 * @test Receiving a message with correct Session Id.
 */
TEST_F(ProviderPtmpLayer_UT, receive_correctSessionId)
{
    UserEndpoint userEndPoint;
    UserEndpoint::Message<UserMsg, protocol::kSession> receivedMsg;
    receivedMsg.header().sessionId = 5U;

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid, endpoint receive ok
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(&userEndPoint));
    EXPECT_CALL(userEndPoint, receive_).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);

    // the layer is in state kValid, but errot at receive in endpoint
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(&userEndPoint));
    EXPECT_CALL(userEndPoint, receive_).Times(1).WillOnce(Return(ReturnCode::kNetworkError));
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);
}

/**
 * @test Calling stopOffer.
 */
TEST_F(ProviderPtmpLayer_UT, stopOffer)
{
    // For the cases where provider is already not offering , stopOffer should not change the provider state
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kBusy);

    providerPtmpLayer.state_ = LayerState::kIdle;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kIdle);

    providerPtmpLayer.state_ = LayerState::kInvalid;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kInvalid);

    // Check for a provider with state kValid (offering)
    providerPtmpLayer.state_ = LayerState::kValid;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kIdle);
}

/**
 * @test Calling startOffer.
 */
TEST_F(ProviderPtmpLayer_UT, startOffer)
{
    // Offer request in progress or not allowed to offer
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kPermissionDenied);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kBusy);

    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kPermissionDenied);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kInvalid);

    // Ready to offer
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kValid);

    // Already offering
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kValid);
}

/**
 * @test Initialize provider and get the providerId.
 */
TEST_F(ProviderPtmpLayer_UT, providerId)
{
    ProviderId providerId{0x123, 0x0405, 0x67};
    providerPtmpLayer.init(providerId);
    EXPECT_EQ(providerPtmpLayer.getProviderId(), providerId);
}

/**
 * @test Test the equal operator for ProviderPtmpLayer::Header.
 */
TEST_F(ProviderPtmpLayer_UT, ProviderPtmpLayer_Header_equalOperator)
{
    // compare 2 ProviderPtmpLayer::Header instances with the same sessionId
    ProviderPtmpLayer::Header header1;
    ProviderPtmpLayer::Header header2;
    header1.sessionId = 5U;
    header2.sessionId = 5U;
    EXPECT_EQ((header1 == header2), true);

    // compare 2 ProviderPtmpLayer::Header instances with different sessionIds
    ProviderPtmpLayer::Header header3;
    header3.sessionId = 7U;
    EXPECT_EQ((header1 == header3), false);
}

/**
 * @test Receive a disconnect notification.
 */
TEST_F(ProviderPtmpLayer_UT, receive_disconnectNotification)
{
    UserEndpoint::Message<UserMsg, protocol::kSession> receivedMsg;
    UserEndpoint userEndPoint;
    receivedMsg.header().sessionId = INVALID_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::DisconnectNotification>();

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;

    // state kValid, user endpoint found , shall invalidate it
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(&userEndPoint));
    EXPECT_CALL(ptmpEndpoint, invalidate).Times(1);
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);

    // state kValid, user endpoint not found , shall not do any invalidation
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(ptmpEndpoint, invalidate).Times(0);
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);
}

/**
 * @test Receive a connection request with different providerID.
 */
TEST_F(ProviderPtmpLayer_UT, receive_connectionRequest_ProviderId_nOk)
{
    UserEndpoint::Message<UserMsg, protocol::kSession> receivedMsg;

    providerPtmpLayer.init(MyProviderId);

    ProviderId RequestProviderId{4, 5, 6};

    receivedMsg.header().sessionId = INVALID_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::ConnectionRequest>(RequestProviderId);

    // The layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, find_).Times(0);
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);
}

/**
 * @test Receive a connection request with the right ProviderId.
 */
TEST_F(ProviderPtmpLayer_UT, receive_connectionRequest_ProviderId_Ok)
{
    UserEndpoint::Message<UserMsg, protocol::kSession> receivedMsg;
    providerPtmpLayer.init(MyProviderId);

    receivedMsg.header().sessionId = INVALID_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::ConnectionRequest>(MyProviderId);

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;

    // state kValid, user endpoint isn't in the provider list
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(ptmpEndpoint, allocate).Times(1);
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);

    // state kValid, user endpoint is already in the provider list
    UserEndpoint userEndPoint;
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(&userEndPoint));
    EXPECT_CALL(ptmpEndpoint, allocate).Times(0);
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<protocol::kSession>(ptmpEndpoint, receivedMsg, userSocket), ReturnCode::kOk);
}
