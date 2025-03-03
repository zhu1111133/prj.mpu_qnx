#include "pipc/protocol/DefaultLayer.hpp"
#include "pipc/protocol/PtpEndpoint.hpp"

#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace protocol;

class MyNetworkLayer;
class MyTransportLayer;

using Socket = uint32_t;
class MyNetworkLayer : public protocol::DefaultLayer
{
public:
    /** @brief Equal operator. */
    inline bool operator==(const MyNetworkLayer& other) const
    {
        return (socket_ == other.socket_);
    }

    template<size_t NLayer, typename TMsg, typename... TArgs>
    constexpr ReturnCode receive(PtpEndpoint<TArgs...>& endpoint,
                                 TMsg& msg,
                                 Socket& socket)
    {
        EXPECT_EQ(socket, 12);
        return protocol::Forward<NLayer>(endpoint, msg);
    }

    template<typename T>
    constexpr ReturnCode send(const T&)
    {
        // We send a transport layer message in this test, check for it.
        EXPECT_TRUE((
            std::is_same<T, Message<uint16_t, kTransport, MyNetworkLayer, MyTransportLayer, DefaultLayer, DefaultLayer>>::
                value));
        return ReturnCode::kOk;
    }

    Socket socket_;
};

class MyTransportLayer : public protocol::DefaultLayer
{
public:
    struct Header
    {
        uint16_t a;
        uint16_t b;
    };

    constexpr void prepare(Header&)
    {
    }

    /** @brief Equal operator. */
    inline bool operator==(const MyTransportLayer&) const
    {
        return (true);
    }

    template<size_t NLayer, typename TMsg, typename... TArgs>
    constexpr ReturnCode receive(PtpEndpoint<TArgs...>& endpoint,
                                 TMsg& msg)
    {
        // std::cout << "In MyTransportLayer..." << std::endl;
        EXPECT_EQ(msg.header().a, 42);
        // Now send something back
        auto reply = protocol::CreateMessage<uint16_t, NLayer>(endpoint);
        //auto reply = endpoint.template createMessage<uint16_t, NLayer>();
        // Size would be 6 without rounding up..
        EXPECT_EQ(sizeof(reply), 8);

        reply.header().a = 43;
        endpoint.send(reply);

        // For completeness also forward the message and an arbitrary argument
        return protocol::Forward<NLayer>(endpoint, msg, 32);
    }
};

/** @todo We need to be independent from the other layers for this test. */
class PtpEndpoint_UT : public testing::Test
{
public:
    using Endpoint = PtpEndpoint<MyNetworkLayer, MyTransportLayer, protocol::DefaultLayer, protocol::DefaultLayer>;

    /** @brief Unit under test. */
    Endpoint endpoint;
};

/**
 * @test Some Basic test for message reception.
 *
 * Goal:
 * - The network layer shall consume the socket and check its contents
 * - The transport layer shall check the message contents
 */
TEST_F(PtpEndpoint_UT, Send_Receive)
{
    Endpoint::Message<uint32_t> msg;
    msg.getHeader<kTransport>().a = 42;
    msg.getHeader<kTransport>().b = 43;
    Socket socket                 = 12;
    endpoint.receive(msg, socket);
}
