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
    constexpr ReturnCode receive(PtpEndpoint<TArgs...>& endpoint, TMsg& msg, Socket& socket)
    {
        EXPECT_EQ(socket, 12);
        return protocol::Forward<NLayer>(endpoint, msg);
    }

    template<typename T>
    constexpr ReturnCode send(const T&)
    {
        // We send a transport layer message in this test, check for it.
        EXPECT_TRUE((std::is_same<T,
                                  Message<uint16_t,
                                          static_cast<size_t>(LayerType::kTransport),
                                          MyNetworkLayer,
                                          MyTransportLayer,
                                          DefaultLayer,
                                          DefaultLayer>>::value));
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
    constexpr ReturnCode receive(PtpEndpoint<TArgs...>& endpoint, TMsg& msg)
    {
        // PIPC_LOG_DEBUG() << "In MyTransportLayer..." ;
        EXPECT_EQ(msg.header().a, 42);
        // Now send something back
        auto reply = protocol::CreateMessage<uint16_t, NLayer>(endpoint);
        // auto reply = endpoint.template createMessage<uint16_t, NLayer>();
        // Size would be 6 without rounding up..
        EXPECT_EQ(sizeof(reply), 8);

        reply.header().a = 43;
        endpoint.send(reply);

        // For completeness also forward the message and an arbitrary argument
        return protocol::Forward<NLayer>(endpoint, msg, 32);
    }
};

// clang-format off
/// @defgroup PtpEndpoint_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PtpEndpoint_UT
///     :id: TS_UT_PtpEndpoint
///     :status: accepted
///     :tests: SC_PIPC_PROTOCOL
///     :tags: test_interface
///
///     - inline ReturnCode pipc::protocol::PtpEndpoint::receive(TMsg& msg, TArgs&&... args)
///         - equivalence classes testing: not applicable, function is used to receive a message and forward it to the next layer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *receive* is a public function of the PtpEndpoint class and it is tested
///
///     - inline ReturnCode pipc::protocol::PtpEndpoint::receive(TMsg&& msg, TArgs&&... args)
///         - equivalence classes testing: not applicable, function is used to receive a message using std::move() and forward it to the next layer
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, requirements are not present, but they are tested in COM
///         - interface testing: applicable, *receive* is a public function of the PtpEndpoint class and it is tested
///
///     .. doxygengroup:: PtpEndpoint_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class PtpEndpoint_UT : public testing::Test
{
public:
    using Endpoint = PtpEndpoint<MyNetworkLayer, MyTransportLayer, protocol::DefaultLayer, protocol::DefaultLayer>;

    /** @brief Unit under test. */
    Endpoint endpoint;
};

/// @addtogroup PtpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send and receive without move**
///
/// **Test Steps**
///     #. Declare and initialise Endpoint::Message *msg*, setting header *a* value to 42 and *b* value to 43
///     #. Declare and initialise Socket *socket* with socket fd set to 12
///     #. Call receive() which tests that the socket fd is 12 and forwards the message to the next layer
///
/// **Expected Result**
///     #. The network layer consume the socket and checks its contests
///     #. The transport layer checks the message contents
///
/// @endverbatim
TEST_F(PtpEndpoint_UT, Send_Receive)
{
    Endpoint::Message<uint32_t> msg;
    msg.getHeader<static_cast<size_t>(LayerType::kTransport)>().a = 42;
    msg.getHeader<static_cast<size_t>(LayerType::kTransport)>().b = 43;
    Socket socket                                                 = 12;
    endpoint.receive(msg, socket);
}

// clang-format off
/// @addtogroup PtpEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Send and receive with move**
///
/// **Test Steps**
///     #. Declare and initialise Endpoint::Message *msg*, setting header *a* value to 42 and *b* value to 43
///     #. Declare and initialise Socket *socket* with socket fd set to 12
///     #. Call receive() with std::move() on the *msg* which tests that the socket fd is 12 and forwards the message to the next layer
///
/// **Expected Result**
///     #. The network layer consume the socket and checks its contests
///     #. The transport layer checks the message contents
///
/// @endverbatim
// clang-format on
TEST_F(PtpEndpoint_UT, Receive_Move)
{
    Endpoint::Message<uint32_t> msg;
    msg.getHeader<static_cast<size_t>(LayerType::kTransport)>().a = 42;
    msg.getHeader<static_cast<size_t>(LayerType::kTransport)>().b = 43;
    Socket socket                                                 = 12;
    endpoint.receive(std::move(msg), socket);
}
