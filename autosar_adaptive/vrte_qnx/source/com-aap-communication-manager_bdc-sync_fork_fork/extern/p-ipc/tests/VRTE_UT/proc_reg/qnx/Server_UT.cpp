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

// Mockins
#include "mockins/pipc/qnx/Channel.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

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
using namespace utils;

namespace test
{
namespace proc_reg_ut
{
/// @defgroup QNX_Server_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: QNX_Server_UT
///     :id: TS_UT_QNX_Server
///     :status: accepted
///     :tests: SC_PIPC_PROC_REG
///     :tags: test_interface, test_equi_class
///
///     *Extended test techniques rationale*
///
///         void pipc::proc_reg::Server::run()
///
///             - equi class testing: applicable. Identified equi classes:
///
///                 - Call run() method for valid connect request.
///                 - Call run() method for invalid connect request.
///
///             - interface testing: applicable, *run* is a private method of the class Server and it is tested here.
///
///         void pipc::proc_reg::Server::start()
///
///             - equi class testing: not applicable, we test start function only when it succeeds.
///             - interface testing: applicable, *start* is a public method of the class Server and it is tested here.
///
///         void pipc::proc_reg::Server::stop()
///
///             - equi class testing: not applicable, we test stop function only when it succeeds.
///             - interface testing: applicable, *stop* is a public method of the class Server and it is tested here.
///
///         bool pipc::proc_reg::Server::tryReceiveMessage()
///
///             - equi class testing: applicable. Identified equi classes:
///
///                 - Call tryReceiveMessage when it fails, tryReceiveMessage returns false.
///                 - Call tryReceiveMessage when server receives disconnected pulse from an unknown process,
///                   tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when server receives disconnected pulse from a known process,
///                   tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when server receives an unknown message, tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when the connection is successful, tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when the connection fails, tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when the connection exists, tryReceiveMessage returns true.
///                 - Call tryReceiveMessage when connection list is full, tryReceiveMessage returns true.
///
///            - interface testing: applicable, *tryReceiveMessage* is a private method of the class Server and it is
///              tested here.
///
///     .. doxygengroup:: QNX_Server_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

class QNX_Server_UT : public ::testing::Test
{
public:
    /** @brief Constructor. */
    QNX_Server_UT()
    {
        utils::mock::ErrorHandler            = &errorHandler;
        utils::mock::CallExitInCriticalError = false;
        server.registerConnectionRequestCmd(
            Server::ConnectionRequestCmd::create<decltype(&OnConnectionRequest), &OnConnectionRequest>(*this));
        server.registerDisconnectNotificationCmd(
            Server::DisconnectNotificationCmd::create<decltype(&OnDisconnectNotification), &OnDisconnectNotification>(
                *this));

        server.scoidMappings_.add(1, 1);
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnConnectionRequest(QNX_Server_UT& obj, ClientInfo clientInfo, ServerMsg& reply)
    {
        obj.onConnectionRequest.Call(clientInfo, reply);
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnDisconnectNotification(QNX_Server_UT& obj, int handle)
    {
        obj.onDisconnectNotification.Call(handle);
    }

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
    /** @brief Mocked function for receiving connection requests. */
    MockFunction<void(ClientInfo, ServerMsg&)> onConnectionRequest;
    /** @brief Mocked function for receiving disconnect notifications. */
    MockFunction<void(int)> onDisconnectNotification;
    ServerMsg serverMsg;
    /** @brief Unit under test. */
    Server server;
};

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call start and stop functions and check if successfully starts and stops.**
///
/// **Test Steps**
///
///  #. Call start function when it succeeds.
///  #. Call stop function when it succeeds.
///
/// **Expected Result**
///
///  #. No error happens on start and stop functions call.
///
/// @endverbatim
TEST_F(QNX_Server_UT, start)
{
    EXPECT_CALL(server.channel_, create);
    // Leave tryReceiveMessage immediately
    EXPECT_CALL(server.channel_, receive).WillOnce(Return(false));

    server.start();

    EXPECT_CALL(server.channel_, close);
    server.stop();
}

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveMessage and check if it fails.**
///
/// **Test Steps**
///
///  #. Call tryReceiveMessage when it fails.
///
/// **Expected Result**
///
///  #. tryReceiveMessage returns false.
///
/// @endverbatim
TEST_F(QNX_Server_UT, tryReceiveMessage_Err_receive)
{
    EXPECT_CALL(server.channel_, receive).WillOnce(Return(false));

    EXPECT_FALSE(server.tryReceiveMessage());
}

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///
///     Call tryReceiveMessage twice, when server receives disconnected pulse from an unknown process and from a known
///     process, in both cases tryReceiveMessage returns true.
///
/// **Test Steps**
///
///  #. Call tryReceiveMessage when server receives disconnected pulse from an unknown process.
///  #. Check tryReceiveMessage return true.
///  #. Call tryReceiveMessage when server receives disconnected pulse from a known process.
///  #. Check tryReceiveMessage return true.
///
/// **Expected Result**
///
///  #. tryReceiveMessage call return true for a disconnected pulse from an unknown process and a know process.
///
/// @endverbatim
TEST_F(QNX_Server_UT, tryReceiveMessage_Ok_DisconnectPulse)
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

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**
///     Call tryReceiveMessage for an unknown message and check that the server will ignore the message and return true
///     for the call.
///
/// **Test Steps**
///
///  #. Call tryReceiveMessage when server receives an unknown message.
///  #. Check tryReceiveMessage return true.
///
/// **Expected Result**
///
///  #. tryReceiveMessage call return true for a an unknown message.
///
/// @endverbatim
TEST_F(QNX_Server_UT, tryReceiveMessage_Err_UnknownMessage)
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

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test tryReceiveMessage function in case of connection request received.**
///
/// **Test Steps**
///
///  #. Call tryReceiveMessage function to receive connection request.
///
/// **Expected Result**
///
///  #. A new connection is added if the connection is successful.
///  #. No new connection is added if a connection fails.
///  #. Error kExists occurs if the connection exists.
///  #. Error kOutOfMemory occurs if the connection list is full.
///
/// @endverbatim
TEST_F(QNX_Server_UT, tryReceiveMessage_ConnectionRequest)
{
    // The connection is successful.
    EXPECT_EQ(server.scoidMappings_.find(2), nullptr);
    EXPECT_CALL(server.channel_, receive)
        .WillOnce([](qnx::Message<void>& msg, auto, qnx::MsgInfo& info, ReplyToken& replyToken) {
            auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
            qnxClientMsg.payload.id = ClientMsg::Id::kRegisterReq;
            info.scoid              = 2;
            info.pid                = 2;
            replyToken              = 1;
            return true;
        });
    EXPECT_CALL(onConnectionRequest, Call).WillOnce([](ClientInfo, ServerMsg& msg) {
        msg.id = ServerMsg::Id::kRegisterAck;
    });
    EXPECT_CALL(server.channel_, reply);
    EXPECT_TRUE(server.tryReceiveMessage());
    auto mapping = server.scoidMappings_.find(2);
    ASSERT_NE(mapping, nullptr);
    EXPECT_EQ(mapping->pid, 2);

    // A connection fails.
    EXPECT_CALL(server.channel_, receive)
        .WillOnce([](qnx::Message<void>& msg, auto, qnx::MsgInfo& info, ReplyToken& replyToken) {
            auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
            qnxClientMsg.payload.id = ClientMsg::Id::kRegisterReq;
            info.scoid              = 3;
            info.pid                = 3;
            replyToken              = 1;
            return true;
        });
    EXPECT_CALL(onConnectionRequest, Call).Times(1);
    EXPECT_CALL(server.channel_, reply);

    EXPECT_TRUE(server.tryReceiveMessage());
    EXPECT_EQ(server.scoidMappings_.find(3), nullptr);

    // The connection exists.
    EXPECT_CALL(server.channel_, receive)
        .WillOnce([](qnx::Message<void>& msg, auto, qnx::MsgInfo& info, ReplyToken& replyToken) {
            auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
            qnxClientMsg.payload.id = ClientMsg::Id::kRegisterReq;
            info.scoid              = 2;
            info.pid                = 2;
            replyToken              = 1;
            return true;
        });
    EXPECT_CALL(server.channel_, reply);
    EXPECT_CALL(onConnectionRequest, Call).WillOnce([](ClientInfo, ServerMsg& msg) {
        msg.id = ServerMsg::Id::kRegisterAck;
    });
    EXPECT_CALL(errorHandler, CriticalError(utils::ErrorType::kGeneral, "Internal error.", ReturnCode::kExists));

    EXPECT_TRUE(server.tryReceiveMessage());

    // The connection list is full.
    for (size_t i = 0; i < PIPC_MAX_DAEMON_NODES; i++)
    {
        server.scoidMappings_.add(static_cast<int32_t>(i), static_cast<pid_t>(i));
    }

    EXPECT_CALL(server.channel_, receive).WillOnce([](qnx::Message<void>& msg, auto, auto, ReplyToken& replyToken) {
        auto& qnxClientMsg      = *reinterpret_cast<qnx::Message<ClientMsg>*>(&msg);
        qnxClientMsg.payload.id = ClientMsg::Id::kRegisterReq;
        replyToken              = 1;
        return true;
    });
    EXPECT_CALL(server.channel_, reply);
    EXPECT_CALL(onConnectionRequest, Call).WillOnce([](ClientInfo, ServerMsg& msg) {
        msg.id = ServerMsg::Id::kRegisterAck;
    });
    EXPECT_CALL(errorHandler, CriticalError(utils::ErrorType::kGeneral, "Internal error.", ReturnCode::kOutOfMemory));

    EXPECT_TRUE(server.tryReceiveMessage());
}

/// @addtogroup QNX_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test run() method for valid and invalid connect request.**
///
/// **Test Steps**
///
///     #. Call run() and the server will start polling for messages.
///     #. Receive request for connect with return code true.
///     #. Server will continue to poll messages.
///     #. Receive second request for connect with return code false.
///     #. Server will stop polling for messages.
///
/// **Expected Result**
///
///     #. Call run() and the server will start polling for messages. Expect exactly two requests for connect.
///     #. First call for connect will have the return code true and the server will continue polling for messages.
///     #. The second call for connect will have the return code false and the server will stop polling for messages.
///
/// @endverbatim
TEST_F(QNX_Server_UT, run)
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
