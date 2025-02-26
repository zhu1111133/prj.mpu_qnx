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
#include "pipc/network/PtpLayer.hpp"
#include "pipc/protocol/Message.hpp"
#include "pipc/protocol/PtpEndpoint.hpp"
#include "pipc/session/UserPtpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"
#undef private
#include "Matchers.hpp"
#include "pipc/protocol/DefaultLayer.hpp"

#include "gtest/gtest.h"
#include <iostream>

// The data we want to send
using Payload = uint8_t;

using namespace pipc;
using namespace network;
using transport::MakePort;
using transport::PtpLayer;
using namespace session;
using namespace protocol;

/// @defgroup CT_Protocol_PtpEndpoint
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PtpEndpoint_CT
///     :id: TS_CT_Protocol_PtpEndpoint
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         This component test verify the data transmission methods of PtpEndpoint on different OSI
///         layers, such as the app layer, network layer, session layer and protocol layer.
///
///     **Test techniques rationale:**
///         - **equivalence class testing** is applicable, we test that messages are routed correctly in the other intended layers such as app layer, network layer, session layer and transport layer.
///         - **boundary testing method** is not applicable, no boundary testing in scope of this CT.
///         - **requirement based method** no requirements are tested for PROTOCOL in PIPC. They are tested in COM, in UT.
///         - **interface testing** is applicable because we are checking data transmission methods of the PtpEndpoint
///             if it works correctly on app, network, session and transport layers.
/// 
///     **Extended Test Method Rational**
///         - ReturnCode send(const T& sdu)
///             - equivalence class testing method: is applicable, messages are send in different layers:
///                 - Network layer
///                 - Transport layer
///                 - Application layer
///                 - Session layer
///             - interface testing: is applicable, method of send messages is tested.
///
///         - ReturnCode sendDatagram(const T& msg)
///             - equivalence class testing method: not applicable, datagrams are send only in one layer.
///             - interface testing: is applicable, method of send datagram is tested.
///
///         .. doxygengroup::TS_CT_Protocol_PtpEndpoint_Test_Cases
///             :project: PIPC
/// @endverbatim
class PtpEndpoint_CT : public testing::Test 
{
public:
    using UserEndpoint = PtpEndpoint<network::PtpLayer, transport::PtpLayer, UserPtpLayer, DefaultLayer>;

    PtpEndpoint_CT()
    {
        endpoint.getNetworkLayer().init(socket);
        endpoint.getTransportLayer().init(10, 20);
        endpoint.getSessionLayer().init(ProviderId{1, 3, 37});
        endpoint.getSessionLayer().sessionId_ = 10;
    }

    network::Socket socket;
    UserEndpoint endpoint;
};

/// @addtogroup TS_CT_Protocol_PtpEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send message on network layer.**
///
/// **Test Steps**
///     #. Create message for Network layer
///     #. Set message payload
///     #. Send message on network layer
///     #. Check if message is transmitted correctly on network layer
///
///
/// **Expected Result:**
///     Message is transmitted correctly on network layer
///
/// @endverbatim
TEST_F(PtpEndpoint_CT, Send_NetworkLayer)
{
    Message<uint8_t, 0, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.payload() = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, static_cast<size_t>(protocol::LayerType::kNetwork)>(42);
}

/// @addtogroup TS_CT_Protocol_PtpEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send message on transport layer.**
///
/// **Test Steps**
///     #. Create message for transport layer
///     #. Set dstPort, srcPort and payload for message
///     #. Send message on transport layer
///     #. Check if message is transmitted correctly on transport layer
///
/// **Expected Result:**
///     Message is transmitted correctly on transport layer
///
/// @endverbatim
TEST_F(PtpEndpoint_CT, Send_TransportLayer)
{
    Message<uint8_t, 1, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().dstPort = transport::MakePort(10);
    msg.template getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(20);
    msg.payload()                                                                          = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, static_cast<size_t>(protocol::LayerType::kTransport)>(42);
}

/// @addtogroup TS_CT_Protocol_PtpEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send a datagram on the transport layer.**
///
/// **Test Steps**
///     #. Create datagram
///     #. Send datagram on transport layer
///     #. Check if datagram is transmitted correctly on transport layer
///
/// **Expected Result:**
///     Datagram is transmitted correctly on transport layer
///
/// @endverbatim
TEST_F(PtpEndpoint_CT, Send_Datagram)
{
    utils::Tuple<typename network::PtpLayer::Header, typename transport::PtpLayer::DataHeader, uint8_t> msg;
    utils::Get<1>(msg).dstPort = transport::MakePort(10) | 1;
    utils::Get<2>(msg)         = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.sendDatagram<uint8_t>(42);
}

/// @addtogroup TS_CT_Protocol_PtpEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send message on session layer.**
///
/// **Test Steps**
///     #. Create message for session layer
///     #. Set dstPort, srcPort, payload and sessionId for message
///     #. Send message on session layer
///     #. Check if message is transmitted correctly on session layer
///
/// **Expected Result:**
///     Message is transmitted correctly on session layer
///
/// @endverbatim
TEST_F(PtpEndpoint_CT, Send_SessionLayer)
{
    Message<uint8_t, 2, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.template getHeader<1>().dstPort = transport::MakePort(10);
    msg.template getHeader<1>().srcPort = transport::MakePort(20);
    msg.header().sessionId              = 10;
    msg.payload()                       = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, static_cast<size_t>(protocol::LayerType::kSession)>(42);
}

/// @addtogroup TS_CT_Protocol_PtpEndpoint_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send message on app layer.**
///
/// **Test Steps**
///     #. Create message for app layer
///     #. Set dstPort, srcPort, payload and sessionId for message
///     #. Send message on app layer
///     #. Check if message is transmitted correctly on app layer
///
/// **Expected Result:**
///     Message is transmitted correctly on app layer
///
/// @endverbatim
TEST_F(PtpEndpoint_CT, Send_AppLayer)
{
    Message<uint8_t,
            static_cast<size_t>(protocol::LayerType::kApp),
            network::PtpLayer,
            transport::PtpLayer,
            UserPtpLayer,
            DefaultLayer>
        msg;
    msg.template getHeader<1>().dstPort   = transport::MakePort(10);
    msg.template getHeader<1>().srcPort   = transport::MakePort(20);
    msg.template getHeader<2>().sessionId = 10;
    msg.payload()                         = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, static_cast<size_t>(protocol::LayerType::kApp)>(42);
}
