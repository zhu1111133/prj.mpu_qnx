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
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/User.hpp"
#undef private
#undef protected

// Regular includes
#include "pipc/ReturnCode.hpp"
#include "pipc/protocol/Layer.hpp"
#include "pipc/session/SessionId.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte;
using namespace rte::mock;
using namespace transport::mock;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rte_ut
{
/// @defgroup User_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: User_UT
///     :id: TS_UT_User
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking the public methods of the User class, namely:
///
///         - the registration - unregistration mechanism
///         - the receive and ReceiveData mechanisms
///         - the getter methods, that are
///             - getPort
///             - getProviderId
///             - isProvider
///             - isConnected
///             - getMutex
///             - the getter for the current status of the grant denial
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different equi classes identified for different methods. See extended rationale.
///         - **boundary testing**: applicable. Inferior limits are reached and tested, see extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The fields of the object after its initialisation are being asserted.
///
///
///     *Extended test techniques rationale*
///
///     - void pipc::rte::User<...>::doRegistration(TCallback callback)
///         - equi class testing: applicable. Identified equi classes:
///             - perform registration if
///                 - the dispatcher's port is not valid
///                 - the dispatcher's port is valid
///                 - the operation succeeds
///                 - the operation fails due to internal error that occurs
///
///             - perform registration with
///                 - default callback
///                 - custom callback
///
///         In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. The method involves just the use of a callback.
///         - interface testing: applicable. The behaviour of the method is checked under different test cases.
///
///     -  void pipc::rte::User<...>::doUnregistration()
///         - equi class testing: applicable. Identified equi classes:
///             - perform unregistration if
///                 - the dispatcher's port is not valid
///                 - the dispatcher's port is valid
///                 - the operation succeeds
///                 - the operation fails due to internal error that occurs
///
///         In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. The method involves just the use of a callback.
///         - interface testing: applicable. The behaviour of the method is checked under different test cases.
///
///
///     -  void pipc::rte::User<...>::Receive(pipc::rte::Provider<...> \&obj, pipc::network::mockin::Socket \&socket, pipc::protocol::Placeholder \&msg)
///         - equi class testing: applicable. Identified equi classes:
///             - receiving if
///                 - parameters are correct
///                 - internal error occurs (for example, an error on the endpoint)
///
///         In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. No specific values are used. 
///         - interface testing: applicable. The behaviour of the method is checked under different test cases.
///
///     - pipc::transport::Port pipc::rte::User<...>::getPort()
///         - equi class testing: applicable. Identified equi classes:
///              - method returns the actual port value (if it's a valid port)
///              - method returns the invalid error code for the port (if the port is invalid)
///
///         In this UT, only the second equi class is being tested.
///         - boundary testing: applicable. When using an invalid port, like in the second equi class, it exceeds the value range of the ports that are considered to be valid. 
///         - interface testing: applicable. The return code of the method is being asserted.
///
///     - pipc::rte::IApp::ProviderId \&pipc::rte::User<...>::getProviderId()
///         - equi class testing: not applicable. No separate cases defined in the current test.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The value returned by the method is being asserted.
///
///     - bool pipc::rte::User<...>::isProvider()
///         - equi class testing: applicable. Identified equi classes:
///             - if it's a provider
///             - if it's not a provider
///
///         In this UT, only the second equi class is being tested.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The value returned by the method is being asserted.
///
///     - void pipc::rte::User<...>::doRegistration(TCallbacks ...callbacks)
///         - equi class testing: applicable. Identified equi classes:
///             - perform registration with default callback
///             - perform registration with custom callback
///                 - with one or more callback(s)
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - void pipc::rte::User<...>::onProviderOffline()
///         - equi class testing: not applicable. the user is informing the app that the provider became offline.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - void pipc::rte::User<...>::onSocketOffline(pipc::rte::IApp::Socket \&socket)
///         - equi class testing: applicable. identified equi classes:
///             - socket is online
///             - socket is already offline
///
///         Both equi classes are tested in this UT.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///         - equi class testing: not applicable. the method just fetches the current session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, the getState() method)
///
///     - pipc::protocol::DefaultLayer::State pipc::session::UserPtpLayer::getState()
///         - equi class testing: not applicable. the method just retrieves the current state of the session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     - pipc::utils::Mutex \&pipc::rte::User<...>::getMutex()
///         - equi class testing: not applicable. the method is returning the current mutex of the object.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The reference to the object's current mutex is being asserted.
///
///     - bool pipc::rte::User<...>::isGrantDenied()
///         - equi class testing: applicable. Identified equi classes:
///             - isGrantDenied(){true} if the object is grant denied
///             - isGrantDenied(){false} otherwise
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     - bool pipc::rte::User<TAppLayer>::isConnected()
///         - equi class testing: applicable. Identified equi classes:
///             - isConnected(){true} if the socket is connected
///             - isConnected(){false} otherwise
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     .. doxygengroup:: User_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class User_UT : public ::testing::Test
{
public:
    using User = rte::User<protocol::mock::Mock_DefaultLayer>;

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The mocked(-in) socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    User user{MyProviderId, runtime};
};

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Perform registration and then unregistration of the current user for the current app under different cases.**
///
/// **Test Steps**
///     #. Perform the following operations in the first case (when the port is invalid, thus ending with error)
///         #. State for the following case that the dispatcher's port is invalid.
///         #. State that the user is not registered until now.
///         #. Perform the registration of the user to the app.
///         #. State that the user is not unregistered at this step.
///         #. Unregister the user.
///
///     #. Perform the following operations in the second case (when the port is invalid but using the custom callback)
///         #. Repeat the first 2 steps from the case above.
///         #. Perform the registration of the user to the app under the custom callback.
///         #. Repeat the last 2 steps from the case above.
///
///     #. Perform the following operations in the third case (when the port is valid but the registration itself fails)
///         #. State for the following case that the dispatcher's port is set to 42 (valid).
///         #. State that the user is not registered at the moment but also that its registration will fail.
///         #. Perform the registration of the user to the app. Expect that the unregistration is done correctly (with the selected port).
///         #. State that the user is not unregistered at this step.
///         #. Unregister the user.
///
///     #. Perform the following operations int the last case (\"success\" case)
///         #. State for the following case that the dispatcher's port is set to 42 (valid).
///         #. Perform the registration of the user to the app. Expect that the unregistration is done correctly (with the selected port).
///         #. Check that the selected port is set accordingly.
///         #. State that the user is not unregistered at this step.
///         #. Unregister the user.
///
/// **Expected Result**
///     #. Expectation is that in the first 3 presented cases, the registration will fail. In the last case, the registration will succeed as well as the unregistration. 
///
/// @endverbatim
TEST_F(User_UT, doRegistration_doUnregistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));

    // Error: Invalid port
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerUser).Times(0);
        user.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterUser).Times(0);
        user.doUnregistration();
    }

    // Error: Invalid port (using a "custom" callback)
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerUser).Times(0);
        user.doRegistration(User::ReceiveData);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterUser).Times(0);
        user.doUnregistration();
    }

    // Error: valid port but fail to register user
    {
        const transport::Port port{42};

        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(port));
        EXPECT_CALL(runtime, registerUser).WillOnce(Return(ReturnCode::kGeneralError));
        EXPECT_CALL(dispatcher, unregisterCbk(port)).Times(1);
        user.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterUser).Times(0);
        user.doUnregistration();
    }

    // No errors
    {
        const transport::Port port{42};

        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(port));
        EXPECT_CALL(runtime, registerUser);
        user.doRegistration();
        EXPECT_EQ(user.getPort(), port);

        EXPECT_CALL(dispatcher, unregisterCbk(port)).Times(1);
        EXPECT_CALL(runtime, unregisterUser).Times(1);
        user.doUnregistration();
        EXPECT_EQ(user.getPort(), transport::INVALID_PORT);
    }
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Perform unregistration of the user while connected.**
///
/// **Test Steps**
///     #. Expect that the current dispatcher is valid.
///     #. Expect that the registration works accordingly in this case.
///     #. Perform the registration for the user.
///     #. Initialise the endpoint for the user with its socket and its port (set to 43).
///     #. Manually set the connected state (the layer's state to kValid).
///     #. Perform unregistration for the user.
///
/// **Expected Result**
///     #. Expectation is that the unregistration works accordingly while connected.
///
/// @endverbatim
TEST_F(User_UT, doUnregistration_WhileConnected)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
    EXPECT_CALL(runtime, registerUser);
    user.doRegistration();
    user.endpoint_.init(socket, 43);

    // Set to connected state manually
    user.getSessionLayer().state_ = protocol::LayerState::kValid;

    EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
    EXPECT_CALL(runtime, unregisterUser).Times(1);
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to receive (successfully).**
///
/// **Test Steps**
///     #. State that the current port is set to 42 and the current session ID to 1.
///     #. Initialise the endpoint of the current user on its desired socket and the port above.
///     #. Set the session ID on the session layer of the user.
///     #. Create a message for the provider at the session layer:
///         #. Set its port accordingly (to the value above)
///         #. Set its session ID accordingly (to the value above)
///
///     #. Expect that receiving a message is happening successfully.
///     #. Receive the message.
///
/// **Expected Result**
///     #. Expectation is that receiving a message is happening successfully in the cases above.
///
/// @endverbatim
TEST_F(User_UT, Receive)
{
    const transport::Port port{42};
    const session::SessionId sessionId{1L};

    user.endpoint_.init(socket, port);
    user.getSessionLayer().sessionId_ = sessionId;

    User::Endpoint::Message<session::ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(port);
    pdu.header().sessionId                                                        = sessionId;

    EXPECT_CALL(user.getAppLayer(), receive_).WillOnce(Return(ReturnCode::kOk));
    User::Receive(user, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Receive (error in receive method).**
///
/// **Test Steps**
///     #. State that the current port is set to 42 and the current session ID to 1.
///     #. Initialise the endpoint of the current user on its desired socket and the port above.
///     #. Set the session ID on the session layer of the user.
///     #. Create a message for the provider at the session layer:
///         #. Set its port accordingly (to the value above)
///         #. Set its session ID accordingly (to the value above)
///
///     #. Expect that receiving a message is ending in an error.
///     #. Receive the message. This will fail because the scenario of an error was induced.
///
/// **Expected Result**
///     #. Expectation is that receiving a message is ending with an error in the cases above.
///
/// @endverbatim
TEST_F(User_UT, Receive_ErrorEndpointReceive)
{
    const transport::Port port{42};
    const session::SessionId sessionId{1L};

    user.endpoint_.init(socket, port);
    user.getSessionLayer().sessionId_ = sessionId;

    User::Endpoint::Message<session::ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;
    pdu.getHeader<static_cast<size_t>(protocol::LayerType::kTransport)>().srcPort = transport::MakePort(port);
    pdu.header().sessionId                                                        = sessionId;

    EXPECT_CALL(user.getAppLayer(), receive_).WillOnce(Return(ReturnCode::kGeneralError));
    // EXPECT_CALL to PIPC_LOG_WARN
    User::Receive(user, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to ReceiveData.**
///
/// **Test Steps**
///     #. Call the ReceiveData method for the current user, socket and endpoint message.
///
/// **Expected Result**
///     #. Expectation is that receiving a message is works fine in the case above.
///
/// @endverbatim
TEST_F(User_UT, ReceiveData)
{
    User::Endpoint::Message<session::ProviderMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;

    User::ReceiveData(user, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the port of the user.**
///
/// **Test Steps**
///     #. Get the current port of the user.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the port of the user is invalid.
///
/// @endverbatim
TEST_F(User_UT, getPort)
{
    ASSERT_EQ(user.getPort(), transport::INVALID_PORT);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the provider ID of the user.**
///
/// **Test Steps**
///     #. Get the current provider ID of the user.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the provider ID of the current user is set to *MyProviderId*.
///
/// @endverbatim
TEST_F(User_UT, getProviderId)
{
    ASSERT_EQ(user.getProviderId(), MyProviderId);
}

/** @test Call to getSegmentSize. */
/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the segment size of the user.**
///
/// **Test Steps**
///     #. Get the current segment size of the user.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the segment size of the current user is set to 0.
///
/// @endverbatim
TEST_F(User_UT, getSegmentSize)
{
    ASSERT_EQ(user.getSegmentSize(), 0);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check if the user is provider.**
///
/// **Test Steps**
///     #. Call the isProvider method.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the user is not provider.
///
/// @endverbatim
TEST_F(User_UT, isProvider)
{
    ASSERT_FALSE(user.isProvider());
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to onProviderOnline and onProviderOffline.**
///
/// **Test Steps**
///     #. Inform the user that the provider has become online.
///     #. Inform the user that the provider has become offline.
///     #. Provider becomes offline again.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the user is notified whether the provider is offline or online.
///
/// @endverbatim
TEST_F(User_UT, onProviderOnline_onProviderOffline)
{
    // Provider becomes online
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOnline(socket, static_cast<transport::Port>(10));

    // Provider becomes offline
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOffline();

    // Provider becomes offline again
    user.onProviderOffline();
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to onProviderOnline and onSocketOffline.**
///
/// **Test Steps**
///     #. Inform the user that the provider has become online.
///     #. Inform the user that the socket has become offline (unusable).
///     #. Socket becomes offline again.
///
/// **Expected Result**
///     #. Expectation is that for the current case, the user is notified whether the provider is online or the socket went offline.
///
/// @endverbatim
TEST_F(User_UT, onSocketOffline)
{
    // Provider becomes online
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOnline(socket, static_cast<transport::Port>(10));

    // Socket becomes offline
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onSocketOffline(socket);

    // Socket becomes offline again
    user.onSocketOffline(socket);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init.**
///
/// **Test Steps**
///     #. Initialise the user.
///
/// **Expected Result**
///     #. Expectation is that user is initialised.
///
/// @endverbatim
TEST_F(User_UT, init)
{
    user.init(false);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the connection status of the user.**
///
/// **Test Steps**
///     #. Call isConnected.
///
/// **Expected Result**
///     #. Expectation is that if the user's session layer is in valid state, then the connection is active.  
///
/// @endverbatim
TEST_F(User_UT, isConnected)
{
    ASSERT_EQ(user.isConnected(), user.getSessionLayer().getState() == protocol::LayerState::kValid);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check acquisition of mutex address**
///
/// **Test Steps**
///     #. Call getMutex function.
///
/// **Expected Result**
///     #. The acquisition result will be the same as the mutex address from which it was acquired.
///
/// @endverbatim
TEST_F(User_UT, getMutex)
{
    EXPECT_EQ(&user.getMutex(), &user.mutex_);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that isGrantDenied returns the value of grantDenied_**
///
/// **Test Steps**
///     #. Call isGrantDenied function.
///
/// **Expected Result**
///     #. The result will be the same as ``grantDenied_``.
///
/// @endverbatim
TEST_F(User_UT, isGrantDenied)
{
    EXPECT_EQ(user.isGrantDenied(), user.grantDenied_);
}

/// @addtogroup User_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that setGrantDenied set grantDenied\_ true**
///
/// **Test Steps**
///     #. Call setGrantDenied function.
///
/// **Expected Result**
///     #. grantDenied\_ will be set to true.
///
/// @endverbatim
TEST_F(User_UT, setGrantDenied)
{
    user.setGrantDenied();
    EXPECT_TRUE(user.grantDenied_);
}

} // namespace rte_ut
} // namespace test
