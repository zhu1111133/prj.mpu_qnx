//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Unit Under Test
#define private public
#include "pipc/rte/ProviderEndpoint.hpp"
#undef private

// Other includes
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace network;

using transport::GetPort;
using transport::MakePort;
using transport::PtpLayer;
using namespace transport;
using namespace rte;
using namespace session;
using namespace protocol::mock;

static constexpr Port ProviderSrcPort = 10;
static constexpr Port User0SrcPort    = 11;
// static constexpr Port User1SrcPort    = 12;
static constexpr ProviderId MyProviderId{1, 2, 3};

/// @defgroup CT_rte_ProviderEndpoint_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_rte_ProviderEndpoint
///     :id: TS_CT_rte_ProviderEndpoint
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         This test is referring to multiple request-response patterns while referring to app layers that can confirm the connection status.
///         Multiple scenarios are tested, the first consists of receiving a reply if the session ID is correct and not receiving a reply if the
///         session ID is not correct. Further, two more cases are tested, when sending a connection request and the reply comes back, and
///         in the end connection is established while in the last case, the request to connect is denied and the connection is not established.
///         Multiple connect -> request -> reply patterns are tested to check the functionality and status of app layers, as well as sending
///         requests and receiving replies. Some subscribers are also involved, and it is validated that after closing the corresponding sockets
///         that they use as groups for communication, they are not valid anymore.
///
///     *Extended test techniques rationale*
///
///     - ReturnCode receive(PtpEndpoint<TArgs...>& endpoint, TMsg& msg)
///         - equivalence class testing: applicable. equi classes that are identified here:
///             - receive(endpoint, msg) receive a message from a valid (connected endpoint)
///             - receive(endpointI, msg) receive a message from an invalid (not connected endpoint)
///             - receive(endpoint, msgI) receive an invalid message from a valid (connected endpoint)
///             - receive(endpointI, msgI) receive an invalid message from an invalid (not connected endpoint)
///           
///           In this CT, only first equi class is being tested. In other tests, like ProviderEndpoint_UT (protocol UT), it is being tested as well. Other equi classes are not tested.
///         - interface testing: applicable. The return code of the operation is checked.
///
///     - bool pipc::protocol::EndpointEntry<TEndpoint>::isValid()
///         - equivalence class testing: applicable. equi classes that are identified here:
///             - isValid() -> true meaning that the endpoint entry is valid
///             - isValid() -> false meaning that the endpoint entry is not valid (refCounter is too big)
///
///           Both equi classes are being tested in this CT.
///
///         - interface testing: applicable. The return code of the status of the endpoint (being validated) is returned.
///
///     .. doxygengroup:: CT_rte_ProviderEndpoint_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class CT_rte_ProviderEndpoint : public testing::Test
{
public:
    using Endpoint     = ProviderEndpoint<6U, protocol::DefaultLayer, Mock_DefaultLayer>;
    using UserEndpoint = Endpoint::PtpEndpoint;

    CT_rte_ProviderEndpoint()
    {
        // We need to set the state to offering manually
        endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().state_ = protocol::LayerState::kValid;
        endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().init(MyProviderId);
        endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(ProviderSrcPort);
    }

    network::Socket user0Socket;
    network::Socket user1Socket;
    /** @brief Unit Under Test. */
    Endpoint endpoint;
};

/// @addtogroup CT_rte_ProviderEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a connection request and acknowledge it.**
///
/// **Test Steps**
///     #. Include the source and destination port in the message header for the request.
///     #. State that NO session ID should be included.
///     #. Similarly for the response, include the source and destination port, in the header. State that no session ID should be used.
///     #. Send the request and make sure connection is successful.
///
/// **Expected Result:**
///     Once connection request and reply are initialised and created, connection should be successful.
///
/// @endverbatim
TEST_F(CT_rte_ProviderEndpoint, Receive_ConnectionRequest_Ok)
{
    // Receive a connection request.
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> requestMsg;
    requestMsg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(User0SrcPort);
    requestMsg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(ProviderSrcPort);
    requestMsg.header().sessionId                                                        = NO_SESSION_ID;
    requestMsg.payload().emplace<UserMsgs::ConnectionRequest>(MyProviderId);

    // This shall be the reply of the provider.
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> replyMsg;
    replyMsg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(ProviderSrcPort);
    replyMsg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(User0SrcPort);
    replyMsg.header().sessionId                                                        = NO_SESSION_ID;
    replyMsg.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(0));

    // TODO: We need operator== for TrivialVariant.
    // EXPECT_CALL(user0Socket, send_(Contains(replyMsg)));
    EXPECT_CALL(user0Socket, trySend_);
    auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    EXPECT_CALL(appLayer, onNotification_(protocol::LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(requestMsg, user0Socket), ReturnCode::kOk);
    // auto& providerLayer = endpoint.getSessionLayer();
    // ASSERT_EQ(providerLayer.users_[0].connectionState, ConnectionState::kConnected);
}

/// @addtogroup CT_rte_ProviderEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a connection request and acknowledge it.**
///
/// **Test Steps**
///     #. Allocate endpoints for the 6 subscribers that are used.
///     #. For each subscriber, initialise the socket and set the source port for it.
///     #. Check that endpoints are valid.
///     #. Disconnect first socket (for subscribers 0, 2, 4)
///     #. Make sure that endpoints for the subscribers 0, 2, 4 are not valid anymore (since socket was closed)
///     #. Disconnect second socket (for subscribers 1, 3, 5)
///     #. Make sure that endpoints for the subscribers 1, 3, 5 are not valid anymore (since socket was closed)
///
/// **Expected Result:**
///     Endpoints are allocated for all 6 subscribers. In the initial case, all endpoints are valid.
///     After closing first socket (used by subscribers 0, 2, 4) the endpoints for subscribers 0, 2,
///     4 become invalid. After closing second socket (used by subscribers 1, 3, 5) the endpoints for
///     subscribers 1, 3, 5 become invalid.
///
/// @endverbatim
TEST_F(CT_rte_ProviderEndpoint, Disconnect_ForwardNotification_OK)
{
    // Allocate endpoints.
    protocol::EndpointId subscriberIdx;

    auto subscriber0 = endpoint.allocate(subscriberIdx);
    auto subscriber1 = endpoint.allocate(subscriberIdx);
    auto subscriber2 = endpoint.allocate(subscriberIdx);
    auto subscriber3 = endpoint.allocate(subscriberIdx);
    auto subscriber4 = endpoint.allocate(subscriberIdx);
    auto subscriber5 = endpoint.allocate(subscriberIdx);

    // Set sockets
    subscriber0->getNetworkLayer().init(user0Socket);
    subscriber0->getTransportLayer().setSrcPort(ProviderSrcPort);
    subscriber1->getNetworkLayer().init(user1Socket);
    subscriber1->getTransportLayer().setSrcPort(ProviderSrcPort);
    subscriber2->getNetworkLayer().init(user0Socket);
    subscriber2->getTransportLayer().setSrcPort(ProviderSrcPort);
    subscriber3->getNetworkLayer().init(user1Socket);
    subscriber3->getTransportLayer().setSrcPort(ProviderSrcPort);
    subscriber4->getNetworkLayer().init(user0Socket);
    subscriber4->getTransportLayer().setSrcPort(ProviderSrcPort);
    subscriber5->getNetworkLayer().init(user1Socket);
    subscriber5->getTransportLayer().setSrcPort(ProviderSrcPort);

    // Check endpointEntries before calling disconnect.
    EXPECT_TRUE(endpoint.endpointEntries_[0].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[1].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[2].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[3].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[4].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[5].isValid());

    EXPECT_CALL(endpoint.getAppLayer(), onNotification_).Times(3);

    EXPECT_CALL(user0Socket, getName).WillRepeatedly(testing::Return(pipc::utils::StringView{""}));
    // Disconnect socket 0.
    endpoint.disconnect(user0Socket);

    EXPECT_FALSE(endpoint.endpointEntries_[0].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[1].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[2].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[3].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[4].isValid());
    EXPECT_TRUE(endpoint.endpointEntries_[5].isValid());

    // Reset Mock Layer.
    testing::Mock::VerifyAndClearExpectations(&(endpoint.getAppLayer()));
    EXPECT_CALL(endpoint.getAppLayer(), onNotification_).Times(3);

    EXPECT_CALL(user1Socket, getName).WillRepeatedly(testing::Return(pipc::utils::StringView{""}));
    // Disconnect socket 1.
    endpoint.disconnect(user1Socket);

    EXPECT_FALSE(endpoint.endpointEntries_[0].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[1].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[2].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[3].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[4].isValid());
    EXPECT_FALSE(endpoint.endpointEntries_[5].isValid());
}
