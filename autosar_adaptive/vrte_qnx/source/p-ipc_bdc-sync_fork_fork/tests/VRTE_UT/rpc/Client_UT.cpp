//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
/// @defgroup Client_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Client_UT
///     :id: TS_UT_Rpc_Client
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///     This test is about checking different methods of the rpc Client class. It tests a series of operations, namely:
///
///     - performing the registration of an user
///     - receiving a reply
///         - normally (the operation succeeds)
///         - if the socket is invalid
///         - if the client not connected
///
///     - sending a request
///         - containing data or not containing any data
///             - normally (operation succeeds)
///             - if the client is not connected
///
///
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc Client class. See extended rationale for more details.
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the rpc Client class are asserted.
///
///     *Extended test techniques rationale*
///
///     - void pipc::rpc::Client<TReply, TRequest>::doRegistration()
///         - equi class testing: applicable. Identified equi classes:
///             - performing registration if the port is valid
///                 - if the underlying registration of the user by the standalone runtime fails, the operation fails
///                 - if the underlying registration of the user by the standalone runtime succeeds, then the operation succeeds
///
///             - performing registration if the port is invalid: the operation fails
///
///           In this UT, only the case when the operation succeeds is being tested.
///         - boundary testing: not applicable. Method does not use any numeric values.
///         - interface testing: not applicable. The method is not checked for its return value.
///
///     - T \&pipc::transport::Datagram<T>::payload()
///         - equi class testing: not applicable. The method just fetches the payload of the current message.
///         - boundary testing: not applicable. Method does not use any numeric values.
///         - interface testing: not applicable. The method is used as an intermediary to serve to the returned object's fields.
///
///     - void pipc::rpc::Client<TReply, TRequest>::ReceiveReply(pipc::rpc::Client<TReply, TRequest> \&obj, pipc::network::mockin::Socket \&socket, pipc::transport::Datagram<pipc::rpc::ReplyMsg<TReply>> \&msg)
///         - equi class testing: applicable. Identified equi classes:
///             - receiving a reply
///                 - normally (operation succeeds)
///                     - restitution fails at the end
///                     - restitution succeeds at the end
///
///                 - if the socket is invalid (operation fails)
///                 - if not connected (operation fails)
///                 - if its payload is empty (operation fails)
///                     - restitution fails at the end
///                     - restitution succeeds at the end
///
///                 - the reply itself is invalid (operation fails)
///
///
///           In this UT, the equi classes that involve no connection, the usage of an invalid socket and the success cases (when receiving happens successfully) are being tested, with the restitution happening successful at the end of the operation.
///         - boundary testing: not applicable. Method does not use any numeric values.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///         - equi class testing: not applicable. The method just fetches the current session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its state field)
///
///     - pipc::rte::UserEndpoint<TAppLayer>::NetworkLayer \&pipc::rte::User<TAppLayer>::getNetworkLayer()
///         - equi class testing: not applicable. the method just fetches the current network layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its init method)
///
///     - pipc::ReturnCode pipc::rpc::Client<TReply, TRequest>::sendRequest(const T \&request, pipc::rpc::RequestId \&requestId)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request
///                 - containing data or not containing any data
///                     - normally (operation succeeds)
///                     - while not connected (error code is returned)
///
///
///
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. It does not involve any numeric values.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///     .. doxygengroup:: Client_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call doRegistration.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Expect that the client has a dispatcher and its dispatcher has a callback.
///     #. Perform the registration for the client.
///
/// **Expected Result**
///     #. Client is successfully registered after correct initialisation.
///
/// @endverbatim
TEST_F(Client_UT, doRegistration)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};

    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillRepeatedly(Return(42));
    EXPECT_CALL(runtime, registerUser);

    client.doRegistration();
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Wrapper for ReceiveReply. Just for coverage.**
///
/// **Test Steps**
///     #. Construct the message. Set its request ID to 42.
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Call ReceiveReply for the client with its socket and the message.
///
/// **Expected Result**
///     #. Reply is received for a correct message and a properly initialised client object.
///
/// @endverbatim
TEST_F(Client_UT, ReceiveReply_OK)
{
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    Client<void, void>::ReceiveReply(client, socket, datagram);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a reply while connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message: set its request ID to 42.
///     #. Call receiveReply for the client with its socket and the message.
///
/// **Expected Result**
///     #. Reply is received for a correct message and a properly initialised client object, having its session layer in valid state.
///
/// @endverbatim
TEST_F(Client_UT, receiveReply_OK)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    EXPECT_CALL(replyReceivedCbk, Call(datagram.payload().data, 42));
    client.receiveReply(socket, datagram);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a reply while connected (but from invalid socket).**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client. Use an invalid socket for the purpose of this test.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message: set its request ID to 42.
///     #. Call receiveReply for the client with its socket and the message.
///
/// **Expected Result**
///     #. Reply is not received for a correct message and a properly initialised client object, having its socket being invalid.
///
/// @endverbatim
TEST_F(Client_UT, receiveReply_InvalidSocket)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    network::Socket invalidSocket;
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    client.receiveReply(invalidSocket, datagram);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Receive a reply while not connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Construct the message: set its request ID to 42.
///     #. Call receiveReply for the client with its socket and the message.
///
/// **Expected Result**
///     #. Reply is not received for a correct message and a properly initialised client, since it is not connected.
///
/// @endverbatim
TEST_F(Client_UT, receiveReply_NotConnected)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    Client<void, void>::ReplyDatagram datagram;
    datagram.payload().requestId = 42;
    client.receiveReply(socket, datagram);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with size_t data while connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message: set its request ID to 42.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is being sent (the method is returning the kOk code) if the message is correct, client and its socket are properly initialised and client is being connected.
///
/// @endverbatim
TEST_F(Client_UT, sendRequest_Size_t_OK)
{
    Client<void, size_t> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    // One message sent for the request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kOk);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with size_t data while not connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is not being sent (the method is returning the kNotConnected code) if the client is not connected.
///
/// @endverbatim
TEST_F(Client_UT, sendRequest_Size_t_NotConnected)
{
    Client<void, size_t> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(42, requestId), ReturnCode::kNotConnected);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with no data while connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is being sent (the method is returning the kOk code) if the message is correct, client and its socket are properly initialised and client is being connected.
///
/// @endverbatim
TEST_F(Client_UT, sendRequest_Void_OK)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    // One message sent for the request
    EXPECT_CALL(socket, trySend_);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kOk);
}

/// @addtogroup Client_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with no data while not connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID, callback and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is not being sent (the method is returning the kNotConnected code) if the client is not connected.
///
/// @endverbatim
TEST_F(Client_UT, sendRequest_Void_NotConnected)
{
    Client<void, void> client{MyProviderId, replyReceivedCbk.asCommand(), runtime};
    client.getNetworkLayer().init(socket);
    RequestId requestId;
    ASSERT_EQ(client.sendRequest(requestId), ReturnCode::kNotConnected);
}

} // namespace rpc_ut
} // namespace test
