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

#include "mockins/pipc/network/Socket.hpp"
#define private public
#include "pipc/rte/UserEndpoint.hpp"
#undef private
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using transport::MakePort;
using namespace session;
using namespace protocol;

using namespace testing;

// clang-format off
/// @defgroup CT_rte_UserEndpoint_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UserEndpoint_CT
///     :id: TS_CT_rte_UserEndpoint
///     :status: accepted
///     :tests: SC_PIPC_RTE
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
///         In this BT, only the first equi class is present and being tested. However, in Client CT, the first case is also being tested.
///         
///         - interface testing: applicable. The function is tested for its return code, reflecting the success (or failure) of the operation.
///
///     - LayerState getConnectionState()
///         - equivalence classes testing: applicable. Following equi classes are identified:
///             - getConnectionState() -> kValid layer is valid
///             - getConnectionState() -> kInvalid layer is unusable (eg. broken socket, denied connection)
///             - getConnectionState() -> kIdle not valid yet, but can request to trigger a validation (eg. invalid session)
///             - getConnectionState() -> kBusy connection is busy (eg. pending connection)
///
///         For the current BT, only first and last equi classes are involved. Further, for the rest of the classes, they are tested in CT and UT rte.
///         - interface testing: applicable, the function is tested in different cases (mentioned above).
///
///     - template<size_t N> inline auto getLayer() -> decltype(std::get<N>(layers\_))&
///         - equivalence classes testing: applicable. Following equi classes are identified:
///             - getLayer() -> protocol::LayerType::kApp current layer is at application level
///             - getLayer() -> protocol::LayerType::kTransport current layer is at transport level
///             - getLayer() -> protocol::LayerType::kSession current layer is at session level
///             - getLayer() -> protocol::LayerType::kNetwork current layer is at network level
///             - getLayer() -> error in case of invalid layer being set at class level.
///
///            In this BT, most of the equi classes are involved, excepting the last one, the error case. However, the rest of them are tested in UT pub sub.
///
///         - interface testing: applicable. This BT showcases the change of internal state of the application, triggered by receiving notification, depending on the layer type.
///
///     .. doxygengroup:: CT_rte_UserEndpoint_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on
class UserEndpoint_CT : public testing::Test
{
public:
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    UserEndpoint_CT()
    {
        endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_ = 10;
        endpoint.getNetworkLayer().init(socket);
        endpoint.getTransportLayer().init(10, 20);
        endpoint.getSessionLayer().init(ProviderId{1, 3, 37}, LayerState::kIdle);
    }

    network::Socket socket;
    UserEndpoint endpoint;
};

/// @addtogroup CT_rte_UserEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a message for the app layer.**
///
/// **Test Steps**
///     #. Set the destination and source ports to 20 and 10, respectively.
///     #. Set the session ID and the payload.
///     #. Receive the app layer with correct session ID (expect no errors in this case)
///     #. Set an incorrect session ID.
///     #. Receive the app layer with incorrect session ID (expect error in this case)
///
/// **Expected Result:**
///     For valid session ID, expect response back (the app layer). For invalid session ID, expect Error Return code.
///
/// @endverbatim
TEST_F(UserEndpoint_CT, Receive_AppLayer)
{
    // PIPC_LOG_DEBUG() << "Receive app layer (correct session Id):" ;
    UserEndpoint::Message<uint32_t> msg;
    msg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(20);
    msg.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(10);
    msg.getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = 10;
    msg.payload()                                                                 = 42;
    auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    EXPECT_CALL(appLayer, receive_);
    ASSERT_EQ(endpoint.receive(msg, socket), ReturnCode::kOk);

    // PIPC_LOG_DEBUG() << "Receive app layer (incorrect session Id):" ;
    msg.getHeader<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId = 9;
    ASSERT_EQ(endpoint.receive(msg, socket), ReturnCode::kSessionError);
}

// clang-format off
/// @addtogroup CT_rte_UserEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Request a connection and receive an acknowledge.**
///
/// **Test Steps**
///     #. Make sure that layer is idle at beginning.
///     #. Set source port and destination port to 10 and 20 respectively
///     #. Request a connection, after that make sure layer is busy.
///     #. Mark that no session ID is used in header.
///     #. Add session ID 123 to body.
///     #. Receive an acknowledge and make sure layer is valid.
///     #. Check that received session ID is 123.
///
/// **Expected Result:**
///     Request a connection, receive the acknowledge, connection is successful, correct parameters are set and proper session ID is received back.
///
/// @endverbatim
// clang-format on
TEST_F(UserEndpoint_CT, Connect_Ok)
{
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive an acknowledge
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(10);
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(20);
    pdu.header().sessionId                                                        = NO_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(123));
    auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    EXPECT_CALL(appLayer, onNotification_);
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_, 123);
}

/// @addtogroup CT_rte_UserEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send a connection request and receive a deny.**
///
/// **Test Steps**
///     #. Make sure that layer is idle at beginning.
///     #. Request a connection, after that make sure layer is busy.
///     #. Set source port and destination port to 10 and 20 respectively.
///     #. Mark that no session ID is used in header.
///     #. Receive a denial
///     #. Check that connection is not valid (request was denied).
///
/// **Expected Result:**
///     Request a connection, mark that it should be denied, verify the connection is not valid anymore.
///
/// @endverbatim
TEST_F(UserEndpoint_CT, SessionUser_Connection_Request_Deny)
{
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive a denial
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(10);
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(20);
    pdu.header().sessionId                                                        = NO_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionDeny>();
    auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();
    EXPECT_CALL(appLayer, onNotification_);
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}
