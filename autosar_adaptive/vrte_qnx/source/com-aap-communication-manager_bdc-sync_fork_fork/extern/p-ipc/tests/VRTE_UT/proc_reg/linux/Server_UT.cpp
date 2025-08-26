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
#include "mockins/pipc/linux/Epoll.hpp"
#include "mockins/pipc/linux/UdsConnection.hpp"
#include "mockins/pipc/linux/UdsListener.hpp"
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
using namespace lnx::mock;
using namespace proc_reg;

namespace test
{
namespace proc_reg_ut
{
// clang-format off
/// @defgroup Linux_Server_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Linux_Server_UT
///     :id: TS_UT_Linux_Server
///     :status: accepted
///     :tests: SC_PIPC_PROC_REG
///     :tags: test_interface, test_equi_class
///
///     *Extended test techniques rationale*
///
///         void pipc::proc_reg::Server::start()
///             - equi class testing: applicable. Identified equi classes:
///                 - Call start function when it succeeds.
///                 - Call start function when it fails on socket creation, CriticalError with kGeneral is called. 
///             
///             - interface testing: applicable, *start* is a public method of the class Server and it is tested here.
///
///         void pipc::proc_reg::Server::stop()
///             - equi class testing: applicable. Identified equi classes:
///                 - Call stop function when it succeeds.
///                 - Call stop function when it fails on socket creation.
///             
///             - interface testing: applicable, *stop* is a public method of the class Server and it is tested here.
///
///         bool pipc::proc_reg::Server::tryReceiveConnectionRequest()
///             - equi class testing: applicable. Identified equi classes:
///                 - Call tryReceiveConnectionRequest when it fails on socket close, tryReceiveConnectionRequest returns false.
///                 - Call tryReceiveConnectionRequest when it has connection list full,  tryReceiveConnectionRequest returns true.
///                 - Call tryReceiveConnectionRequest when it fails on recv, tryReceiveConnectionRequest returns true.
///                 - Call tryReceiveConnectionRequest when it fails with recv unknown message, tryReceiveConnectionRequest returns true.
///                 - Call tryReceiveConnectionRequest when it fails with get peer credentials, tryReceiveConnectionRequest returns true.
///                 - Call tryReceiveConnectionRequest when it succeeds, tryReceiveConnectionRequest returns true.
///             
///             - interface testing: applicable, *tryReceiveConnectionRequest* is a private method of the class Server and it is tested here.
///
///         void pipc::proc_reg::Server::run()
///             - equi class testing: applicable. Identified equi classes:
///                 - Call run function when it gets new connection, new connection is added on connection request.
///                 - Call run function when it closes connections, only closed connections returned by epoll_wait is actually closed.
///
///             - interface testing: applicable, *run* is a private method of the class Server and it is tested here.
///
///         void Server::closeConnection(int fd)
///             - equi class testing: applicable. Identified equi classes:
///                 - Call closeConnection to close a specific connection if several valid connections are stored, only the specified connection is closed.
///                 - Call closeConnection to close non-existing connection, no connection is closed.
///
///             - interface testing: applicable, *closeConnection* is a private method of the class Server and it is tested here.
///
///         lnx::UdsConnection* Server::getConnection()
///             - equi class testing: applicable. Identified equi classes:
///                 - Call getConnection when it has an empty slot, a valid connection element is returned.
///                 - Call getConnection when it has a full list of connections, nullptr is returned.
///
///             - interface testing: applicable, *getConnection* is a private method of the class Server and it is tested here.
///        
///
///     .. doxygengroup:: Linux_Server_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class Linux_Server_UT : public ::testing::Test
{
public:
    /** @brief Constructor. */
    Linux_Server_UT()
    {
        server.registerConnectionRequestCmd(
            Server::ConnectionRequestCmd::create<decltype(&OnConnectionRequest), &OnConnectionRequest>(*this));
        server.registerDisconnectNotificationCmd(
            Server::DisconnectNotificationCmd::create<decltype(&OnDisconnectNotification), &OnDisconnectNotification>(
                *this));

        // Redirect the mocks for static functions
        utils::mock::ErrorHandler = &errorHandler;
        Mock::AllowLeak(&errorHandler);
        utils::mock::CallExitInCriticalError = false;
    }

    ~Linux_Server_UT()
    {
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnConnectionRequest(Linux_Server_UT& obj, ClientInfo clientInfo, ServerMsg& reply)
    {
        obj.onConnectionRequest.Call(clientInfo, reply);
    }

    /** @brief Static function wrapper for calling onConnectionRequest. */
    static void OnDisconnectNotification(Linux_Server_UT& obj, int handle)
    {
        obj.onDisconnectNotification.Call(handle);
    }

    /** @brief Mocked function for receiving connection requests. */
    MockFunction<void(ClientInfo, ServerMsg&)> onConnectionRequest;
    /** @brief Mocked function for receiving disconnect notifications. */
    MockFunction<void(int)> onDisconnectNotification;
    ServerMsg serverMsg;
    /** @brief Unit under test. */
    Server server;
    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call start and stop functions and check if successfully starts and stops.**
///
/// **Test Steps**
///  #. Call start function when it succeeds.
///  #. Call stop function when it succeeds.
///
/// **Expected Result**
///  #. No error happens on start function call.
///
/// @endverbatim
TEST_F(Linux_Server_UT, start)
{
    EXPECT_CALL(server.clientListener_, createSocket).WillOnce(Return(true));
    // Leave tryReceiveConnectionRequest immediately
    EXPECT_CALL(server.clientListener_, getFileDescriptor).WillRepeatedly(Return(9));
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));
    EXPECT_CALL(server.epoll_, addFd).Times(1);
    EXPECT_CALL(server.epoll_, waitForEvents).WillOnce([](auto events, auto) {
        events[0].data.fd = 9;
        return 1;
    });

    server.start();

    EXPECT_CALL(server.clientListener_, shutdown);
    server.stop();
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call start and stop functions and check if CriticalError occurs on failure of socket creation.**
///
/// **Test Steps**
///  #. Call start function when it fails on socket creation.
///  #. Call stop function when it fails on socket creation.
///
/// **Expected Result**
///  #. CriticalError with kGeneral is called.
///
/// @endverbatim
TEST_F(Linux_Server_UT, failToCreateSocket)
{
    EXPECT_CALL(server.clientListener_, createSocket).WillOnce(Return(false));
    EXPECT_CALL(errorHandler, CriticalError(utils::ErrorType::kGeneral, _, _));

    // Leave tryReceiveConnectionRequest immediately
    EXPECT_CALL(server.clientListener_, getFileDescriptor).WillRepeatedly(Return(9));
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));
    EXPECT_CALL(server.epoll_, addFd).Times(1);
    EXPECT_CALL(server.epoll_, waitForEvents).WillOnce([](auto events, auto) {
        events[0].data.fd = 9;
        return 1;
    });

    server.start();

    EXPECT_CALL(server.clientListener_, shutdown);
    server.stop();
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it fails on socket closed.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it fails on socket close.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns false.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Ok_ListenerClosed)
{
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));

    EXPECT_FALSE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it returns true on connection list full.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it has connection list full.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns true.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Err_list_full)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    for (auto& connection : server.clientConnections_)
    {
        EXPECT_CALL(connection, getFileDescriptor()).WillOnce(Return(1));
    }
    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it returns true on recv fails.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it fails on recv.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns true.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Err_recv)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor()).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], connect(An<int>()));
    EXPECT_CALL(server.clientConnections_[0], recv).WillOnce(Return(false));
    EXPECT_CALL(server.clientConnections_[0], close);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it returns true on recv unknown message.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it fails with recv unknown message.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns true.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Err_UnknownMessage)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor()).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], connect(An<int>()));
    EXPECT_CALL(server.clientConnections_[0], recv).WillOnce([](void* tmp, auto...) {
        auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
        clientMsg->id  = static_cast<ClientMsg::Id>(42);
        return true;
    });
    EXPECT_CALL(server.clientConnections_[0], close);
    EXPECT_CALL(onConnectionRequest, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it returns true on fail to get peer credentials.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it fails with get peer credentials.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns true.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Err_getPeerCredentials)
{
    EXPECT_CALL(server.clientListener_, acceptClient);
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor()).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], connect(An<int>()));
    EXPECT_CALL(server.clientConnections_[0], recv).WillOnce([](void* tmp, auto...) {
        auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
        clientMsg->id  = ClientMsg::Id::kRegisterReq;
        return true;
    });
    EXPECT_CALL(server.clientConnections_[0], getPeerCredentials).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_CALL(server.clientConnections_[0], send);
    EXPECT_CALL(server.clientConnections_[0], close);
    EXPECT_CALL(onConnectionRequest, Call).Times(0);

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call tryReceiveConnectionRequest and check if it success.**
///
/// **Test Steps**
///  #. Call tryReceiveConnectionRequest when it succeeds.
///
/// **Expected Result**
///  #. tryReceiveConnectionRequest returns true.
///
/// @endverbatim
TEST_F(Linux_Server_UT, tryReceiveConnectionRequest_Ok)
{
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(7));
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor()).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], connect(7));
    EXPECT_CALL(server.clientConnections_[0], recv).WillOnce([](void* tmp, auto...) {
        auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
        clientMsg->id  = ClientMsg::Id::kRegisterReq;
        return true;
    });
    EXPECT_CALL(server.clientConnections_[0], getPeerCredentials).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(onConnectionRequest, Call).Times(1);
    EXPECT_CALL(server.clientConnections_[0], send);
    EXPECT_CALL(server.epoll_, addFd(7, (EPOLLRDHUP | EPOLLPRI)));

    EXPECT_TRUE(server.tryReceiveConnectionRequest());
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test run function in case of new connection received.**
///
/// **Test Steps**
///  #. Call run function when it gets new connection.
///
/// **Expected Result**
///  #. New connection is added on connection request.
///
/// @endverbatim
TEST_F(Linux_Server_UT, run_NewConnection)
{
    EXPECT_CALL(server.clientListener_, getFileDescriptor).WillRepeatedly(Return(9));
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(7)).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor()).WillOnce(Return(-1));
    EXPECT_CALL(server.clientConnections_[0], connect(7));
    EXPECT_CALL(server.clientConnections_[0], recv).WillOnce([](void* tmp, auto...) {
        auto clientMsg = reinterpret_cast<ClientMsg*>(tmp);
        clientMsg->id  = ClientMsg::Id::kRegisterReq;
        return true;
    });
    EXPECT_CALL(server.clientConnections_[0], getPeerCredentials).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(onConnectionRequest, Call).Times(1);
    EXPECT_CALL(server.clientConnections_[0], send);
    EXPECT_CALL(server.epoll_, addFd).Times(2);
    EXPECT_CALL(server.epoll_, waitForEvents).WillRepeatedly([](auto events, auto) {
        events[0].data.fd = 9;
        return 1;
    });

    server.run();
}
/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test run function in case of epoll_wait returns closed connections.**
///
/// **Test Steps**
///  #. Call run function when it closes connections.
///
/// **Expected Result**
///  #. Only closed connections returned by epoll_wait is actually closed.
///
/// @endverbatim
TEST_F(Linux_Server_UT, run_connectionClose)
{
    EXPECT_CALL(server.epoll_, addFd).Times(1);
    EXPECT_CALL(server.clientListener_, getFileDescriptor).WillRepeatedly(Return(9));
    EXPECT_CALL(server.clientListener_, acceptClient).WillOnce(Return(-1));
    EXPECT_CALL(server.epoll_, waitForEvents(_, _))
        .WillOnce([&](auto events, auto) {
            events[0].data.fd = 99;
            events[1].data.fd = 101;
            events[2].data.fd = 102;
            events[3].data.fd = 105;
            return 4;
        })
        .WillOnce([](auto events, auto) {
            events[0].data.fd = 9;
            return 1;
        });

    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor).WillRepeatedly(Return(99));
    EXPECT_CALL(server.clientConnections_[1], getFileDescriptor).WillRepeatedly(Return(101));
    EXPECT_CALL(server.clientConnections_[2], getFileDescriptor).WillRepeatedly(Return(102));
    EXPECT_CALL(server.clientConnections_[3], getFileDescriptor).WillRepeatedly(Return(105));
    EXPECT_CALL(server.clientConnections_[4], getFileDescriptor).WillRepeatedly(Return(110));
    EXPECT_CALL(server.clientConnections_[5], getFileDescriptor).WillRepeatedly(Return(115));
    for (size_t i = 6; i < server.clientConnections_.size(); i++)
    {
        EXPECT_CALL(server.clientConnections_[i], getFileDescriptor).WillRepeatedly(Return(-1));
    }

    // Only the first 4 connections will be closed
    EXPECT_CALL(server.clientConnections_[0], getPid).WillRepeatedly(Return(1001));
    EXPECT_CALL(server.clientConnections_[1], getPid).WillRepeatedly(Return(1002));
    EXPECT_CALL(server.clientConnections_[2], getPid).WillRepeatedly(Return(1003));
    EXPECT_CALL(server.clientConnections_[3], getPid).WillRepeatedly(Return(1004));
    EXPECT_CALL(server.clientConnections_[4], getPid).Times(0);
    EXPECT_CALL(server.clientConnections_[5], getPid).Times(0);

    EXPECT_CALL(server.clientConnections_[0], close);
    EXPECT_CALL(server.clientConnections_[1], close);
    EXPECT_CALL(server.clientConnections_[2], close);
    EXPECT_CALL(server.clientConnections_[3], close);
    EXPECT_CALL(server.clientConnections_[4], close).Times(0);
    EXPECT_CALL(server.clientConnections_[5], close).Times(0);

    EXPECT_CALL(onDisconnectNotification, Call(1001));
    EXPECT_CALL(onDisconnectNotification, Call(1002));
    EXPECT_CALL(onDisconnectNotification, Call(1003));
    EXPECT_CALL(onDisconnectNotification, Call(1004));

    server.run();
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call closeConnection and check if only closes second connection.**
///
/// **Test Steps**
///  #. Call closeConnection to close second connection.
///
/// **Expected Result**
///  #. Only second connection is closed.
///
/// @endverbatim
TEST_F(Linux_Server_UT, closeConnection_Ok)
{
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor).WillRepeatedly(Return(8));
    EXPECT_CALL(server.clientConnections_[1], getFileDescriptor).WillRepeatedly(Return(9));

    EXPECT_CALL(server.clientConnections_[0], getPid).WillRepeatedly(Return(1001));
    EXPECT_CALL(server.clientConnections_[1], getPid).WillRepeatedly(Return(1002));

    EXPECT_CALL(server.clientConnections_[0], close).Times(0);
    EXPECT_CALL(server.clientConnections_[1], close);

    server.closeConnection(9);
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call closeConnection and none is closed.**
///
/// **Test Steps**
///  #. Call closeConnection to close non-existing connection.
///
/// **Expected Result**
///  #. No close is called for connections.
///
/// @endverbatim
TEST_F(Linux_Server_UT, closeConnection_None)
{
    for (size_t i = 0; i < PIPC_MAX_DAEMON_NODES; i++)
    {
        EXPECT_CALL(server.clientConnections_[i], getFileDescriptor).WillRepeatedly(Return(8 + i));
        EXPECT_CALL(server.clientConnections_[i], getPid).Times(0);
        EXPECT_CALL(server.clientConnections_[i], close).Times(0);
    }

    server.closeConnection(1);
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test getConnection if it can find empty slot.**
///
/// **Test Steps**
///  #. Call getConnection when it has empty slot.
///
/// **Expected Result**
///  #. Empty slot at 6th entry is returned.
///
/// @endverbatim
TEST_F(Linux_Server_UT, getConnection_Ok)
{
    EXPECT_CALL(server.clientConnections_[0], getFileDescriptor).WillRepeatedly(Return(8));
    EXPECT_CALL(server.clientConnections_[1], getFileDescriptor).WillRepeatedly(Return(9));
    EXPECT_CALL(server.clientConnections_[2], getFileDescriptor).WillRepeatedly(Return(10));
    EXPECT_CALL(server.clientConnections_[3], getFileDescriptor).WillRepeatedly(Return(11));
    EXPECT_CALL(server.clientConnections_[4], getFileDescriptor).WillRepeatedly(Return(12));
    EXPECT_CALL(server.clientConnections_[5], getFileDescriptor).WillRepeatedly(Return(-1));

    ASSERT_EQ(server.getConnection(), &server.clientConnections_[5]);
}

/// @addtogroup Linux_Server_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test getConnection if it cannot find empty slot on full connection list.**
///
/// **Test Steps**
///  #. Call getConnection when it has full connection list.
///
/// **Expected Result**
///  #. No valid entry is returned.
///
/// @endverbatim
TEST_F(Linux_Server_UT, getConnection_None)
{
    for (size_t i = 0; i < PIPC_MAX_DAEMON_NODES; i++)
    {
        EXPECT_CALL(server.clientConnections_[i], getFileDescriptor).WillRepeatedly(Return(8 + i));
    }

    ASSERT_EQ(server.getConnection(), nullptr);
}

} // namespace proc_reg_ut
} // namespace test
