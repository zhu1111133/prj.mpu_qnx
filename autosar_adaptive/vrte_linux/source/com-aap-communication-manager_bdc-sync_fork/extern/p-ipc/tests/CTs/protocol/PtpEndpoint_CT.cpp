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

/**
 * @test Various methods of a PtpEndpoint with some of the PTP layers used in PIPC.
 */
class PtpEndpoint_CT : public testing::Test
{
public:
    using UserEndpoint = PtpEndpoint<network::PtpLayer, transport::PtpLayer, UserPtpLayer, DefaultLayer>;

    PtpEndpoint_CT()
    {
        endpoint.getLayer<protocol::kSession>().sessionId_ = 10;
    }

    network::Socket socket;
    UserEndpoint endpoint{ProviderId{1, 3, 37}, socket, 10, 20};
};

/**
 * @test Send function on all layers.
 */
TEST_F(PtpEndpoint_CT, Send_NetworkLayer)
{
    Message<uint8_t, 0, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.payload() = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, protocol::kNetwork>(42);
}

/**
 * @test Send function on transport layer.
 */
TEST_F(PtpEndpoint_CT, Send_TransportLayer)
{
    Message<uint8_t, 1, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.template getHeader<protocol::kTransport>().dstPort = transport::MakePort(10);
    msg.template getHeader<protocol::kTransport>().srcPort = transport::MakePort(20);
    msg.payload()                                          = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, protocol::kTransport>(42);
}

/**
 * @test Send a datagram on the transport layer.
 */
TEST_F(PtpEndpoint_CT, Send_Datagram)
{
    utils::Tuple<typename network::PtpLayer::Header, typename transport::PtpLayer::DataHeader, uint8_t> msg;
    utils::Get<1>(msg).dstPort = transport::MakePort(10) | 1;
    utils::Get<2>(msg)         = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.sendDatagram<uint8_t>(42);
}

/**
 * @test Send function on transport layer.
 */
TEST_F(PtpEndpoint_CT, Send_SessionLayer)
{
    Message<uint8_t, 2, network::PtpLayer, transport::PtpLayer, UserPtpLayer> msg;
    msg.template getHeader<1>().dstPort = transport::MakePort(10);
    msg.template getHeader<1>().srcPort = transport::MakePort(20);
    msg.header().sessionId              = 10;
    msg.payload()                       = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, protocol::kSession>(42);
}

/**
 * @test Send function on app layer.
 */
TEST_F(PtpEndpoint_CT, Send_AppLayer)
{
    Message<uint8_t, protocol::kApp, network::PtpLayer, transport::PtpLayer, UserPtpLayer, DefaultLayer> msg;
    msg.template getHeader<1>().dstPort   = transport::MakePort(10);
    msg.template getHeader<1>().srcPort   = transport::MakePort(20);
    msg.template getHeader<2>().sessionId = 10;
    msg.payload()                         = 42;
    EXPECT_CALL(socket, trySend_(Contains(msg)));
    endpoint.send<uint8_t, protocol::kApp>(42);
}
