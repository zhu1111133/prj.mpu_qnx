//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024  ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientFireAndForget.hpp"
#undef private
#undef protected

// Regular includes
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace protocol;
using namespace rpc;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/// @defgroup ClientFireAndForget_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ClientFireAndForget_UT
///     :id: TS_UT_ClientFireAndForget
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///     This test is about checking different methods of the rpc ClientFireAndForget class. It tests a series of operations, namely:
///
///     - sending a request
///         - containing data or no data
///         - normally (operation succeeds)
///         - while not connected
///
///
///
///     *Test techniques rationale*
///
///     - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the rpc ClientFireAndForget class. See extended rationale for more details.
///     - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: applicable. The returned results of the public methods of the rpc ClientFireAndForget class are asserted.
///
///     *Extended test techniques rationale*
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///         - equi class testing: not applicable. the method just fetches the current session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its state field)
///
///     - pipc::rte::UserEndpoint<TAppLayer>::NetworkLayer \&pipc::rte::User<TAppLayer>::getNetworkLayer()
///         - equi class testing: not applicable. the method just fetches the current network layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, its init method)
///
///     - pipc::ReturnCode pipc::rpc::ClientFireAndForget<TRequest>::sendRequest(const T \&request)
///         - equi class testing: applicable. Identified equi classes:
///             - sending a request
///                 - containing data or no data
///                     - normally (operation succeeds)
///                     - while not connected (error code is raised)
///
///
///
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. It does not involve any numeric values.
///         - interface testing: applicable. The return code of the method is being asserted.
///
///     .. doxygengroup:: ClientFireAndForget_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ClientFireAndForget_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;
};

/// @addtogroup ClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with size_t data while connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Construct the message: set its request ID to 42.
///     #. Send the request.
///
/// **Expected Result**
///     #. Request is being sent (the method is returning the kOk code) if the message is correct, client and its socket are properly initialised and client is being connected.
///
/// @endverbatim
TEST_F(ClientFireAndForget_UT, sendRequest_Size_t_OK)
{
    ClientFireAndForget<size_t> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(client.sendRequest(42), ReturnCode::kOk);
}

/// @addtogroup ClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with size_t data while not connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Construct the message: set its request ID to 42.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is not being sent (the method is returning the kNotConnected code) if the client is not connected.
///
/// @endverbatim
TEST_F(ClientFireAndForget_UT, sendRequest_Size_t_NotConnected)
{
    ClientFireAndForget<size_t> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    EXPECT_CALL(socket, trySend_).Times(0);
    ASSERT_EQ(client.sendRequest(42), ReturnCode::kNotConnected);
}

/// @addtogroup ClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with no data while connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Set the client's session layer's state to valid.
///     #. Send the request.
///
/// **Expected Result**
///     #. Request is being sent (the method is returning the kOk code) if the message is correct, client and its socket are properly initialised and client is being connected.
///
/// @endverbatim
TEST_F(ClientFireAndForget_UT, sendRequest_Void_OK)
{
    ClientFireAndForget<void> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(client.sendRequest(), ReturnCode::kOk);
}

/// @addtogroup ClientFireAndForget_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Send a request with no data while not connected.**
///
/// **Test Steps**
///     #. Initialise the client that is going to be used with its provider ID and runtime.
///     #. Initialise the socket on the network layer of the client.
///     #. Do not mention anything about the session layer's current state. This means that no connection is available.
///     #. Try to send the request.
///
/// **Expected Result**
///     #. Request is not being sent (the method is returning the kNotConnected code) if the client is not connected.
///
/// @endverbatim
TEST_F(ClientFireAndForget_UT, sendRequest_Void_NotConnected)
{
    ClientFireAndForget<void> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    EXPECT_CALL(socket, trySend_).Times(0);
    ASSERT_EQ(client.sendRequest(), ReturnCode::kNotConnected);
}

} // namespace rpc_ut
} // namespace test
