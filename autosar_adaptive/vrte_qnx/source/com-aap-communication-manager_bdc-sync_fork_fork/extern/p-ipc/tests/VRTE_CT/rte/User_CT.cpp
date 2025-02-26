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
#define protected public
#include "pipc/rte/User.hpp"
#undef private
#undef protected
#include "Matchers.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using transport::MakePort;
using namespace session;
using namespace protocol;

using namespace testing;

/// @defgroup CT_rte_User_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_rte_User
///     :id: TS_CT_rte_User
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         Scope of this test is to test how RTE works in pipc, it tests various scenarios of connecting to the provider.
///         In first case, connection is requested and established, and in the end the provider becomes offline, checking
///         the connection is not active anymore. In the second case, it is based on the first case, with a difference, that
///         in the end the socket is closed (not the provider) and is checked that the connection is not active anymore.
///         In the last case, only the request to connect is sent and provider becomes offline (forceful) and does not wait
///         for the acknowledgement from the server, testing that connection is not available anymore.
///         Test that starting and closing a connection between a provider and a server works. For disconnecting, uses various
///         methods, that are: provider becoming offline, closing the socket. In addition, its checked that disconnecting works fine also
///         for the case when acknowledgement is not yet intercepted from the other side.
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
///     .. doxygengroup:: CT_rte_User_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class CT_rte_User : public testing::Test
{
public:
    using User         = rte::User<protocol::mock::Mock_DefaultLayer>;
    using UserEndpoint = rte::UserEndpoint<protocol::mock::Mock_DefaultLayer>;

    CT_rte_User() : endpoint(user.endpoint_)
    {
    }

    network::Socket socket;
    ProviderId providerId{1, 3, 37};
    User user{providerId};
    UserEndpoint& endpoint;
};

/// @addtogroup CT_rte_User_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Disconnect via user class after having set up a connection at the endpoint.**
///
/// **Test Steps**
///     #. Get provider information. Set the source port to 20 and make sure that it is in idle state for now.
///     #. Connect to the endpoint. Make sure that server is busy.
///     #. Receive an acknowledge for the connection. Set the source and destination ports to 10, and 20 respectively, with no session ID.
///     #. Include session ID 123 in the payload, and confirm that the endpoint has a valid Connection ACK layer.
///     #. Make sure the response is received properly.
///     #. Disconnect and confirm the client (provider) has become offline.
///
/// **Expected Result:**
///     Client attempts to connect, receives ACK back from the server, connects successfully and then after disconnecting (the provider), client (provider) becomes offline.
///
/// @endverbatim
TEST_F(CT_rte_User, AppUser_Disconnect_Via_ProviderOffline_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(20);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive an acknowledge
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(10);
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(20);
    pdu.header().sessionId                        = NO_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(123));
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_, 123);

    // Disconnect afterwards via user class
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kInvalid));
    user.onProviderOffline();
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}

/// @addtogroup CT_rte_User_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Disconnect via user class after having set up a connection at the endpoint.**
///
/// **Test Steps**
///     #. Get provider information. Set the source port to 20 and make sure that it is in idle state for now.
///     #. Connect to the endpoint. Make sure that server is busy.
///     #. Receive an acknowledge for the connection. Set the source and destination ports to 10, and 20 respectively, with no session ID.
///     #. Include session ID 123 in the payload, and confirm that the endpoint has a valid Connection ACK layer.
///     #. Make sure the response is received properly.
///     #. Close the socket and confirm the client (provider) has become offline.
///
/// **Expected Result:**
///     Client attempts to connect, receives ACK back from the server, connects successfully and then after disconnecting (the socket), client (provider) becomes offline.
///
/// @endverbatim
TEST_F(CT_rte_User, AppUser_Disconnect_Via_SocketOffline_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(20);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive an acknowledge
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(10);
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(20);
    pdu.header().sessionId                        = NO_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(123));
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_, 123);

    // Disconnect afterwards via user class
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kInvalid));
    user.onSocketOffline(socket);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kInvalid);
}

/// @addtogroup CT_rte_User_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Disconnect via user class after having set up a connection at the endpoint.**
///
/// **Test Steps**
///     #. Get provider information. Set the source port to 20 and make sure that it is in idle state for now.
///     #. Connect to the endpoint. Make sure that server is busy.
///     #. Receive an acknowledge for the connection. Set the source and destination ports to 10, and 20 respectively, with no session ID.
///     #. Include session ID 123 in the payload, and confirm that the endpoint has a valid Connection ACK layer.
///     #. Make sure the response is received properly.
///     #. Unregister the user and make sure it becomes offline.
///
/// **Expected Result:**
///     Client attempts to connect, receives ACK back from the server, connects successfully and then after unregistering the provider, client (provider) becomes offline.
///
/// @endverbatim
TEST_F(CT_rte_User, AppUser_Send_Disconnect_Message_On_Destruction_After_Setting_Up_A_Connection)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(20);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Receive an acknowledge
    UserEndpoint::Message<ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = MakePort(10);
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = MakePort(20);
    pdu.header().sessionId                        = NO_SESSION_ID;
    pdu.payload().emplace<ProviderMsgs::ConnectionAcknowledge>(static_cast<SessionId>(123));
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kValid));
    ASSERT_EQ(endpoint.receive(pdu, socket), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kValid);
    ASSERT_EQ(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kSession)>().sessionId_, 123);

    // Disconnect afterwards via user class destruction
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}

/// @addtogroup CT_rte_User_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Disconnect via user class before receiving acknowledge.**
///
/// **Test Steps**
///     #. Get provider information.
///     #. Set the socket and source port.
///     #. Make sure at this step that connection is not active.
///     #. Request a connection (send the request to the server). Make sure request was sent successfully  and connection is busy.
///     #. Disconnect before getting the acknowledge from the server and establishing the connection.
///
/// **Expected Result:**
///     Request is sent successfully, connection is busy, successfully disconnects before receiving the acknowledge back from the server.
///
/// @endverbatim
TEST_F(CT_rte_User, AppUser_Send_Disconnect_Message_On_Destruction_During_Connection_Setup)
{
    // Get Provider info
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(),
                onNotification_(LayerStateChange::kIdle));
    user.onProviderOnline(socket, 10);
    endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kTransport)>().setSrcPort(20);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kIdle);

    // Request a connection
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(endpoint.requestConnection(), ReturnCode::kOk);
    ASSERT_EQ(endpoint.getConnectionState(), LayerState::kBusy);

    // Disconnect before getting the acknowledge
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}
