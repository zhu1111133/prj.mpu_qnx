//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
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
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/ReturnCode.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/Provider.hpp"
#undef private
#undef protected

// Regular includes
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
/// @defgroup Provider_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Provider_UT
///     :id: TS_UT_Provider
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_interface
///
///     **Test Design**
///
///         In this UT, various public methods of the rte Provider class are being tested, namely:
///
///         - the registration \- unregistration of a provider mechanism (under different cases)
///         - the receive mechanism (under different cases)
///         - different getters for
///             - segment size
///             - port                   
///             - mutex
///             - grant denial status
///
///         - the onProviderOnline and onProviderOffline methods, as well as the onSocketOffline method
///         - the offering mechanism (under different cases)
/// 
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different equi classes for different methods are identified and tested, see extended rationale.
///         - **boundary testing**: not applicable. No superior nor inferior limit values are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The public methods are checked as well as their return values, for some of them.
///
///     *Extended test techniques rationale*
///
///     - void pipc::rte::Provider<...>::doRegistration(TCallback callback)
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
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     -  void pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::doUnregistration()
///         - equi class testing: applicable. Identified equi classes:
///             - perform unregistration if
///                 - the dispatcher's port is not valid
///                 - the dispatcher's port is valid
///                 - the operation succeeds
///                 - the operation fails due to internal error that occurs
///
///         In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. The method involves just the use of a callback.
///         - interface testing: not applicable. The method hasn't a return value.
///
///     -  void pipc::rte::Provider<...>::Receive(pipc::rte::Provider<...> \&obj, pipc::network::mockin::Socket \&socket, pipc::protocol::Placeholder \&msg)
///         - equi class testing: applicable. Identified equi classes:
///             - receiving if
///                 - session ID is valid
///                 - session ID is invalid
///
///             - internal error occurs (for example, an error related to the endpoint)
///
///         In this UT, all the equi classes above are being tested.
///         - boundary testing: applicable. When using a session ID that is invalid, the range for the correct values is exceeded. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - pipc::transport::Port pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::getPort()
///         - equi class testing: applicable. Identified equi classes:
///              - method returns the actual port value (if it's a valid port)
///              - method returns the invalid error code for the port (if the port is invalid)
///
///         In this UT, only the second equi class is being tested.
///         - boundary testing: applicable. When using an invalid port, like in the second equi class, it exceeds the value range of the ports that are considered to be valid. 
///         - interface testing: applicable. The return code of the method is being asserted.
///
///     - pipc::rte::IApp::ProviderId \&pipc::rte::Provider<...>::getProviderId()
///         - equi class testing: applicable. Identified equi classes:
///              - getting the provider ID if
///                 - offering
///                 - not offering
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The value returned by the method is being asserted.
///
///     - bool pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::isProvider()
///         - equi class testing: applicable. Identified equi classes:
///             - if it's a provider
///             - if it's not a provider
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The value returned by the method is being asserted.
///
///     - void pipc::rte::Provider<...>::doRegistration(TCallbacks ...callbacks)
///         - equi class testing: applicable. Identified equi classes:
///             - perform registration with default callback
///             - perform registration with custom callback(s)
///                 - with one or more callback(s)
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - void pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::onProviderOffline()
///         - equi class testing: not applicable. the provider is informing the app that it became offline.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - void pipc::rte::Provider<...>::onSocketOffline(pipc::rte::IApp::Socket \&socket)
///         - equi class testing: applicable. identified equi classes:
///             - socket is online
///             - socket is already offline
///
///         Both equi classes are tested in this UT.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - void pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::init(bool)
///         - equi class testing: applicable. Identified equi classes:
///             - initialise in valid state (flag set to true)
///             - initialise in invalid state (flag set to false)
///
///         In this UT, both equi classes are being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: not applicable. Method has no return code nor return value.
///
///     - pipc::ReturnCode pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::startOffer()
///         - equi class testing: applicable. Identified equi classes:
///             - successfully start offering
///             - failing to start offering, due to internal error
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: not applicable. Although the method has a return code, it's not asserted in this UT.
///
///     - void pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::stopOffer()
///         - equi class testing: applicable. Identified equi classes:
///             - successfully stop offering
///             - failing to stop offering, due to internal error
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - bool pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::isOffering()
///         - equi class testing: applicable. Identified equi classes:
///             - provider is offering
///             - provider is not offering
///
///         In this UT, the both classes are being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     - void pipc::rte::Provider<...>::onProviderOnline(pipc::rte::IApp::Socket &, pipc::rte::IApp::Port)
///         - equi class testing: applicable. Identified equi classes:
///             - provider is already online
///             - provider is offline, becomes online and notifies the app about its current state
///
///         In this UT, only the first equi class is being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: not applicable. The method does not have return codes or values.
///
///     - pipc::utils::Mutex \&pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::getMutex()
///         - equi class testing: not applicable. the method is returning the current mutex of the object.
///         - boundary testing: not applicable. No specific limit values are used. 
///         - interface testing: applicable. The reference to the object's current mutex is being asserted.
///
///     - TTransportLayer \&pipc::protocol::EndpointBase<...>::getSessionLayer()
///         - equi class testing: not applicable. the method just fetches the current session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: not applicable. The method gives access to some specific methods and fields (for example, for this test, the getState() method)
///
///     - pipc::protocol::DefaultLayer::State pipc::session::ProviderPtmpLayer::getState()
///         - equi class testing: not applicable. the method just retrieves the current state of the session layer.
///         - boundary testing: not applicable. It is a getter method.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     - bool pipc::rte::Provider<NUsers, TAppLayer, TAppPtmpLayer>::isGrantDenied()
///         - equi class testing: applicable. Identified equi classes:
///             - isGrantDenied(){true} if the object is IAM grant denied
///             - isGrantDenied(){false} otherwise
///
///         In this UT, both  equi classes are being tested.
///         - boundary testing: not applicable. No numeric values involved.
///         - interface testing: applicable. The result returned by the method is being asserted.
///
///     .. doxygengroup:: Provider_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Provider_UT : public ::testing::Test
{
public:
    using Provider = rte::Provider<1U>;

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The mocked(-in) socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    Provider provider{MyProviderId, runtime};
};

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to doRegistration and doUnregistration.**
///
/// **Test Steps**
///     #. First case: the port is invalid
///         #. State that the port is invalid.
///         #. Expect that no providers are registered.
///         #. Call doRegistration.
///         #. Expect that no providers are unregistered.
///         #. Call doUnregistration
///
///     #. Second case: the port is invalid (but also a custom callback is used for the registration, being a wrapper for receiving data)
///         #. Repeat the steps above, but doRegistration is called with the custom defined callback.
///
///     #. Third case: runtime registration fails
///         #. Expect that the port is valid (being set to 42)
///         #. Expect that the registration of the provider will fail with kGeneralError code
///         #. Call the doRegistration method.
///         #. Expect that doUnregistration will be called.
///         #. Perform the unregistration.
///
///     #. Last case: no errors (everything works fine)
///         #. Repeat the steps above, except the fact that the registration will work normally in this case.
///         #. Upon unregistration, check that the port of the dispatcher is not valid anymore.
///
/// **Expected Result**
///     #. Expectation is that:
///         #. In the first 3 cases, the registration will fail due to invalid port and the error raised at runtime (third case)
///         #. In the last case, everything works fine, the registration as well as the unregistration of the provider.
///
/// @endverbatim
TEST_F(Provider_UT, doRegistration_doUnregistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));

    // Error: Invalid port
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerProvider).Times(0);
        provider.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterProvider).Times(0);
        provider.doUnregistration();
    }

    // Error: Invalid port (using a "custom" callback)
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerProvider).Times(0);
        provider.doRegistration(Provider::ReceiveData);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterProvider).Times(0);
        provider.doUnregistration();
    }

    // Error: runtime register provider failed
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
        EXPECT_CALL(runtime, registerProvider).WillOnce(Return(ReturnCode::kGeneralError));
        provider.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
        EXPECT_CALL(runtime, unregisterProvider).Times(1);
        provider.doUnregistration();
    }

    // No errors
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
        EXPECT_CALL(runtime, registerProvider);
        provider.doRegistration();
        EXPECT_EQ(provider.getPort(), 42);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
        EXPECT_CALL(runtime, unregisterProvider).Times(1);
        provider.doUnregistration();
        EXPECT_EQ(provider.getPort(), transport::INVALID_PORT);
    }
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Receive, with no errors from endpoint receive**
///
/// **Test Steps**
///     #. Call init function.
///     #. Call startOffer function.
///     #. Set sessionId to NO_SESSION_ID(255U).
///     #. Call receive function.
///
/// **Expected Result**
///     #. Finish without error.
///
/// @endverbatim
TEST_F(Provider_UT, Receive)
{
    Provider::Endpoint::Message<session::UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;

    provider.init(true);

    EXPECT_CALL(runtime, startOffer);
    provider.startOffer();

    pdu.header().sessionId = 255U; // 255=NO_SESSION_ID

    Provider::Receive(provider, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to Receive, with error from endpoint receive**
///
/// **Test Steps**
///     #. Call stopOffer function.
///     #. Call Receive function.
///
/// **Expected Result**
///     #. Finish without error.
///     #. There is no return value, so there is no error determination.
///
/// @endverbatim
TEST_F(Provider_UT, Receive_ErrorEndpointReceive)
{
    Provider::Endpoint::Message<session::UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;

    EXPECT_CALL(runtime, stopOffer);
    provider.stopOffer();

    Provider::Receive(provider, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call to ReceiveData, and make sure it works.**
///
/// **Test Steps**
///     #. Initialise the endpoint at the session layer.
///     #. Call ReceiveData on the designated provider, socket and on the current layer.
///
/// **Expected Result**
///     #. Finish without error.
///     #. There is no return value, so there is no error determination.
///
/// @endverbatim
TEST_F(Provider_UT, ReceiveData)
{
    Provider::Endpoint::Message<session::UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> pdu;

    Provider::ReceiveData(provider, socket, *reinterpret_cast<utils::Placeholder*>(&pdu));
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the port of the current provider.**
///
/// **Test Steps**
///     #. Get the port of the provider.
///
/// **Expected Result**
///     #. For the current provider, the port is invalid, thus transport::INVALID\_PORT will be returned.
///
/// @endverbatim
TEST_F(Provider_UT, getPort)
{
    ASSERT_EQ(provider.getPort(), transport::INVALID_PORT);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the provider ID of the current provider.**
///
/// **Test Steps**
///     #. Get the ID of the provider.
///
/// **Expected Result**
///     #. For the current provider, its ID currently contains:
///         #. as its data: (1, 2)
///         #. as its context (namespace): 3
///
///
/// @endverbatim
TEST_F(Provider_UT, getProviderId)
{
    ASSERT_EQ(provider.getProviderId(), MyProviderId);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the segment size of the current provider.**
///
/// **Test Steps**
///     #. Get the segment size of the provider.
///
/// **Expected Result**
///     #. For the current provider, its segment size is 0.
///
/// @endverbatim
TEST_F(Provider_UT, getSegmentSize)
{
    ASSERT_EQ(provider.getSegmentSize(), 0);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check the current provider is actually a real provider (just for coverage).**
///
/// **Test Steps**
///     #. Call isProvider().
///
/// **Expected Result**
///     #. For the current provider, isProvider() returns true (it is an actual provider).
///
/// @endverbatim
TEST_F(Provider_UT, isProvider)
{
    ASSERT_TRUE(provider.isProvider());
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call onProviderOnline and onProviderOffline.**
///
/// **Test Steps**
///     #. Inform the app that the provider has become available (with the corresponding socket and port)
///     #. Inform the app that the provider is no longer available.
///
/// **Expected Result**
///     #. For the current provider, notifying the app about its current state works accordingly.
///
/// @endverbatim
TEST_F(Provider_UT, onProviderOnline_onProviderOffline)
{
    provider.onProviderOnline(socket, static_cast<transport::Port>(10));
    provider.onProviderOffline();
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call onSocketOffline (for coverage).**
///
/// **Test Steps**
///     #. State that the current socket of the current provider has no name anymore.
///     #. Call onSocketOffline (inform the app that the socket is not active anymore).
///
/// **Expected Result**
///     #. For the current provider, notifying the app about its socket current state works accordingly.
///
/// @endverbatim
TEST_F(Provider_UT, onSocketOffline)
{
    EXPECT_CALL(socket, getName).WillOnce(Return(pipc::utils::StringView{""}));
    provider.onSocketOffline(socket);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call init (for coverage).**
///
/// **Test Steps**
///     #. Call init on the current provider.
///     
/// **Expected Result**
///     #. For the current provider, the initialisation works accordingly.
///
/// @endverbatim
TEST_F(Provider_UT, init)
{
    provider.init(false);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Offer (in different states) and stop offering.**
///
/// **Test Steps**
///     #. Start offering when in invalid state.
///     #. Initialise the provider.
///     #. Start offering when in valid state. Offering should now work at this moment. 
///     #. Stop offering.
///
/// **Expected Result**
///     #. For the current provider, start and stop offering work accordingly. Offering is successful if the state is valid and it fails otherwise.
///
/// @endverbatim
TEST_F(Provider_UT, startOffer_stopOffer)
{
    // Start offering when in invalid state
    provider.startOffer();

    // Start offering when in valid state
    provider.init(true);
    EXPECT_CALL(runtime, startOffer);
    provider.startOffer();

    // Stop offering
    EXPECT_CALL(runtime, stopOffer);
    provider.stopOffer();
}

/** @test Call to isOffering. */
/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check whether the current provider is offering or not.**
///
/// **Test Steps**
///     #. Check if the provider is offering and if it is in valid state.
///
/// **Expected Result**
///     #. For the current provider:
///         #. If it's not in a valid state, provider will not offer.
///         #. If it's in valid state, provider is offering.
///
/// @endverbatim
TEST_F(Provider_UT, isOffering)
{
    ASSERT_EQ(provider.isOffering(), provider.getSessionLayer().getState() == protocol::LayerState::kValid);
}

/// @addtogroup Provider_UT_Test_Cases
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
TEST_F(Provider_UT, getMutex)
{
    EXPECT_EQ(&provider.getMutex(), &provider.mutex_);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that isGrantDenied returns the value of grantDenied\_**
///
/// **Test Steps**
///     #. Call isGrantDenied function.
///
/// **Expected Result**
///     #. The result will be the same as *grantDenied\_*.
///
/// @endverbatim
TEST_F(Provider_UT, isGrantDenied)
{
    EXPECT_EQ(provider.isGrantDenied(), provider.grantDenied_);
}

/// @addtogroup Provider_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that setGrantDenied set grantDenied\_ true**
///
/// **Test Steps**
///     #. Call setGrantDenied method.
///
/// **Expected Result**
///     #. *grantDenied\_* will be set to true.
///
/// @endverbatim
TEST_F(Provider_UT, setGrantDenied)
{
    provider.setGrantDenied();
    EXPECT_TRUE(provider.grantDenied_);
}

} // namespace rte_ut
} // namespace test
