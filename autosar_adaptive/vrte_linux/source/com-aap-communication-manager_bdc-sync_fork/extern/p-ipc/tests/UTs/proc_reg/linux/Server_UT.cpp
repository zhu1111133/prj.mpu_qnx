/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/linux/NetlinkSocket.hpp"
#include "mockins/pipc/linux/UdsConnection.hpp"
#include "mockins/pipc/linux/UdsListener.hpp"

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
using namespace lnx::mock;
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
    }

    ~Server_UT()
    {
        Mock_UdsConnection::CtorHook = nullptr;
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
    EXPECT_CALL(server.clientListener_, createSocket);
    EXPECT_CALL(server.netlinkSocket_, connect);
    EXPECT_CALL(server.netlinkSocket_, subscribeToEvents);
    // Leave tryReceiveConnectionRequest immediately
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));
    // Leave tryReceiveProcEvent immediately
    EXPECT_CALL(server.netlinkSocket_, recv).WillOnce(Return(false));

    server.start();

    EXPECT_CALL(server.clientListener_, close);
    EXPECT_CALL(server.netlinkSocket_, close);
    server.stop();
}

/** @test Call tryReceiveConnectionRequest, acceptClient returns -1 (= socket closed). */
TEST_F(Server_UT, tryReceiveConnectionRequest_Ok_ListenerClosed)
{
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));

    EXPECT_FALSE(server.tryReceiveConnectionRequest());
}

/** @test Call tryReceiveConnectionRequest, recv fails. */
TEST_F(Server_UT, tryReceiveConnectionRequest_Err_recv)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    Mock_UdsConnection::CtorHook = [](Mock_UdsConnection& udsConnection) {
        EXPECT_CALL(udsConnection, connect(An<int>()));
        EXPECT_CALL(udsConnection, recv).WillOnce(Return(false));
    };

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/** @test Call tryReceiveConnectionRequest, received an unknown message. */
TEST_F(Server_UT, tryReceiveConnectionRequest_Err_UnknownMessage)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    Mock_UdsConnection::CtorHook = [](Mock_UdsConnection& udsConnection) {
        EXPECT_CALL(udsConnection, connect(An<int>()));
        EXPECT_CALL(udsConnection, recv).WillOnce([](void* tmp, auto...) {
            auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
            clientMsg->id  = static_cast<ClientMsg::Id>(42);
            return true;
        });
    };
    EXPECT_CALL(onConnectionRequest, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/** @test Call tryReceiveConnectionRequest, couldn't get peer credentials. */
TEST_F(Server_UT, tryReceiveConnectionRequest_Err_getPeerCredentials)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    Mock_UdsConnection::CtorHook = [](Mock_UdsConnection& udsConnection) {
        EXPECT_CALL(udsConnection, connect(An<int>()));
        EXPECT_CALL(udsConnection, recv).WillOnce([](void* tmp, auto...) {
            auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
            clientMsg->id  = ClientMsg::Id::kRegisterReq;
            return true;
        });
        EXPECT_CALL(udsConnection, getPeerCredentials).WillOnce(Return(ReturnCode::kGeneralError));
        EXPECT_CALL(udsConnection, send);
    };
    EXPECT_CALL(onConnectionRequest, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/** @test Call tryReceiveConnectionRequest, success. */
TEST_F(Server_UT, tryReceiveConnectionRequest_Ok)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    Mock_UdsConnection::CtorHook = [](Mock_UdsConnection& udsConnection) {
        EXPECT_CALL(udsConnection, connect(An<int>()));
        EXPECT_CALL(udsConnection, recv).WillOnce([](void* tmp, auto...) {
            auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
            clientMsg->id  = ClientMsg::Id::kRegisterReq;
            return true;
        });
        EXPECT_CALL(udsConnection, getPeerCredentials).WillOnce(Return(ReturnCode::kOk));
        EXPECT_CALL(udsConnection, send);
    };
    EXPECT_CALL(onConnectionRequest, Call).Times(1);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/** @test Call tryReceiveProcEvent, recv fails. */
TEST_F(Server_UT, tryReceiveProcEvent_Err_recv)
{
    EXPECT_CALL(server.netlinkSocket_, recv).WillOnce(Return(false));

    EXPECT_FALSE(server.tryReceiveProcEvent());
}

/** @test Call tryReceiveProcEvent, success but not a proc exit. */
TEST_F(Server_UT, tryReceiveProcEvent_Ok_NoProcExit)
{
    EXPECT_CALL(server.netlinkSocket_, recv).WillOnce([](void* tmp, auto...) {
        auto& msg        = *reinterpret_cast<lnx::NetlinkSocket::NetlinkRecvMsg*>(tmp);
        msg.proc_ev.what = proc_event::PROC_EVENT_FORK;
        return true;
    });
    EXPECT_CALL(onDisconnectNotification, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveProcEvent());
}

/** @test Call tryReceiveProcEvent, success. */
TEST_F(Server_UT, tryReceiveProcEvent_Ok)
{
    EXPECT_CALL(server.netlinkSocket_, recv).WillOnce([](void* tmp, auto...) {
        auto& msg        = *reinterpret_cast<lnx::NetlinkSocket::NetlinkRecvMsg*>(tmp);
        msg.proc_ev.what = proc_event::PROC_EVENT_EXIT;
        return true;
    });
    EXPECT_CALL(onDisconnectNotification, Call).Times(1);

    EXPECT_TRUE(server.tryReceiveProcEvent());
}

/** @test Calls to runUdsListener. */
TEST_F(Server_UT, runUdsListener)
{
    // First call shall return true, second false
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(0)).WillOnce(Return(-1));
    Mock_UdsConnection::CtorHook = [](Mock_UdsConnection& udsConnection) {
        EXPECT_CALL(udsConnection, connect(An<int>()));
        EXPECT_CALL(udsConnection, recv).WillOnce(Return(false));
    };
    EXPECT_CALL(onConnectionRequest, Call).Times(0);

    server.runUdsListener();
}

/** @test Calls to runProcEventListener. */
TEST_F(Server_UT, runProcEventListener)
{
    // First call shall return true, second false
    EXPECT_CALL(server.netlinkSocket_, recv)
        .WillOnce([](void* tmp, auto...) {
            auto& msg        = *reinterpret_cast<lnx::NetlinkSocket::NetlinkRecvMsg*>(tmp);
            msg.proc_ev.what = proc_event::PROC_EVENT_EXIT;
            return true;
        })
        .WillOnce(Return(false));
    EXPECT_CALL(onDisconnectNotification, Call).Times(1);

    server.runProcEventListener();
}

} // namespace proc_reg_ut
} // namespace test
