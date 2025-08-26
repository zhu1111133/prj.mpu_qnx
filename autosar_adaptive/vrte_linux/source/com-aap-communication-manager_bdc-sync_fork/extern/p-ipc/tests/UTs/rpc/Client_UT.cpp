/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/Client.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace protocol;
using namespace rpc;
using namespace transport::mock;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Basic function test.
 */
class Client_UT : public ::testing::Test
{
public:
    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;

    /** @brief Mocked reply received callback. */
    MockFunctionWrapper<void(const utils::Optional<void>&, RequestId)> replyReceivedCbk;
};

/** @test Call doRegistration. */
TEST_F(Client_UT, doRegistration)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};

    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);

    client.doRegistration();
}

/**
 * @test Wrapper for ReceiveReply.
 *
 * @remark
 * No real test, just calling the function.
 */
TEST_F(Client_UT, ReceiveReply_OK)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    Client<void, void>::ReceiveReply(client, socket, nullptr);
}

/** @test Receive a reply while connected. */
TEST_F(Client_UT, receiveReply_OK)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    EXPECT_CALL(replyReceivedCbk, Call(datagram.payload().data, 42));
    client.receiveReply(socket, datagram);
}

/** @test Receive a reply while connected, but from an invalid socket. */
TEST_F(Client_UT, receiveReply_InvalidSocket)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    network::Socket invalidSocket;
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    client.receiveReply(invalidSocket, datagram);
}

/** @test Receive a reply while not connected. */
TEST_F(Client_UT, receiveReply_NotConnected)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    client.receiveReply(socket, datagram);
}

/** @test Send a request with size_t data while connected. */
TEST_F(Client_UT, sendRequest_Size_t_OK)
{
    Client<void, size_t> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    // One message sent for the request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);
}

/** @test Send a request with size_t data while not connected. */
TEST_F(Client_UT, sendRequest_Size_t_NotConnected)
{
    Client<void, size_t> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kNotConnected);
}

/** @test Send a request with no data while connected. */
TEST_F(Client_UT, sendRequest_Void_OK)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    // One message sent for the request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);
}

/** @test Send a request with no data while not connected. */
TEST_F(Client_UT, sendRequest_Void_NotConnected)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.AsStdFunction(), runtime};
    client.getNetworkLayer().init(socket);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kNotConnected);
}

} // namespace rpc_ut
} // namespace test
