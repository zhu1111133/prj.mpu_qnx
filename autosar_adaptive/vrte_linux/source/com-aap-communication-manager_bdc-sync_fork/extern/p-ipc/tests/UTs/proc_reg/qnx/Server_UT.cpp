/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/qnx/Channel.hpp"

// Unit under Test
#define private public
#define protected public
#include "Server.cpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace proc_reg;

namespace test
{
namespace proc_reg_ut
{
/**
 * @brief Basic function test.
 */
class Server_UT : public ::testing::Test
{
public:
    /** @brief Constructor. */
    Server_UT()
    {
        server.registerConnectionRequestCmd(Server::ConnectionRequestCmd{&OnConnectionRequest, this});
        server.registerDisconnectNotificationCmd(Server::DisconnectNotificationCmd{&OnDisconnectNotification, this});

        server.scoidMappings_.add(1, 1);
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnConnectionRequest(Server_UT* obj, const ClientInfo& clientInfo, ServerMsg& reply)
    {
        obj->onConnectionRequest.Call(clientInfo, reply);
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnDisconnectNotification(Server_UT* obj, int handle)
    {
        obj->onDisconnectNotification.Call(handle);
    }

    /** @brief Mocked function for receiving connection requests. */
    MockFunction<void(const ClientInfo&, ServerMsg&)> onConnectionRequest;
    /** @brief Mocked function for receiving disconnect notifications. */
    MockFunction<void(int)> onDisconnectNotification;
    ServerMsg serverMsg;
    /** @brief Unit under test. */
    Server server;
};

/** @test Calls to start & stop. */
TEST_F(Server_UT, start)
{
    EXPECT_CALL(server.channel_, create);
    // Leave tryReceiveMessage immediately
    EXPECT_CALL(server.channel_, receive).WillOnce(Return(false));

    server.start();

    EXPECT_CALL(server.channel_, close);
    server.stop();
}

/** @test Call tryReceiveMessage, receive fails. */
TEST_F(Server_UT, tryReceiveMessage_Err_receive)
{
    EXPECT_CALL(server.channel_, receive).WillOnce(Return(false));

    EXPECT_FALSE(server.tryReceiveMessage());
}

/** @test Call tryReceiveMessage, received disconnect pulse. */
TEST_F(Server_UT, tryReceiveMessage_Ok_DisconnectPulse)
{
    // Disconnect pulse from unknown process
    EXPECT_CALL(server.channel_, receive).WillOnce([](qnx::Message<void>& msg, auto, auto, ReplyToken& replyToken) {
        msg.pulse.scoid = 0;
        replyToken      = 0;
        return true;
    });
    EXPECT_CALL(onDisconnectNotification, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveMessage());

    // Disconnect pulse from known process
    EXPECT_CALL(server.channel_, receive).WillOnce([](qnx::Message<void>& msg, auto, auto, ReplyToken& replyToken) {
        msg.pulse.scoid = 1;
        replyToken      = 0;
        return true;
    });
    EXPECT_CALL(onDisconnectNotification, Call).Times(1);

    EXPECT_TRUE(server.tryReceiveMessage());
}

/** @test Call tryReceiveMessage, received unknown message. */
TEST_F(Server_UT, tryReceiveMessage_Err_UnknownMessage)
{
    EXPECT_CALL(server.channel_, receive).WillOnce([](qnx::Message<void>& msg, auto, auto, ReplyToken& replyToken) {
        auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
        qnxClientMsg.payload.id = static_cast<ClientMsg::Id>(42);
        replyToken              = 1;
        return true;
    });
    EXPECT_CALL(onConnectionRequest, Call).Times(0);
    EXPECT_CALL(server.channel_, reply);

    EXPECT_TRUE(server.tryReceiveMessage());
}

/** @test Call tryReceiveMessage, received connection request. */
TEST_F(Server_UT, tryReceiveMessage_Ok_ConnectionRequest)
{
    EXPECT_CALL(server.channel_, receive).WillOnce([](qnx::Message<void>& msg, auto, auto, ReplyToken& replyToken) {
        auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
        qnxClientMsg.payload.id = ClientMsg::Id::kRegisterReq;
        replyToken              = 1;
        return true;
    });
    EXPECT_CALL(onConnectionRequest, Call).Times(1);
    EXPECT_CALL(server.channel_, reply);

    EXPECT_TRUE(server.tryReceiveMessage());
}

/** @test Calls to run. */
TEST_F(Server_UT, run)
{
    // First call shall return true, second false
    EXPECT_CALL(server.channel_, receive)
        .WillOnce([](auto, auto, auto, ReplyToken& replyToken) {
            replyToken = 1;
            return true;
        })
        .WillOnce(Return(false));
    EXPECT_CALL(onConnectionRequest, Call).Times(1);
    EXPECT_CALL(server.channel_, reply);

    server.run();
}

} // namespace proc_reg_ut
} // namespace test
