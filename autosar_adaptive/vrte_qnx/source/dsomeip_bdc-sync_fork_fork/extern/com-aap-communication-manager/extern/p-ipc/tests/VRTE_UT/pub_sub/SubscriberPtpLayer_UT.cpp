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
#include "mockins/pipc/protocol/Protocol.hpp"
#include "pipc/ReturnCode.hpp"

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/SubscriberPtpLayer.hpp"
#undef private
#undef protected

// Regular includes
#include "MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace pub_sub;
using namespace ::testing;

namespace test
{
namespace pub_sub_ut
{
// clang-format off
/// @defgroup SubscriberPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SubscriberPtpLayer_UT
///     :id: TS_UT_SubscriberPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_PUB_SUB
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///         Scope of this test is to verify the behavior of the SubscriberPtpLayer class to subscribe and receive data in different states of a subscription.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, different type of values are used/checked, different layers are checked.
///         - **boundary testing** not applicable. No superior nor inferior limits are being tested.
///         - **requirement based testing** is not applicable, no requirements are present here, but they are tested in COM
///         - **interface testing** is applicable, the return value of the public class functions is asserted. See extended rationale.
///
///     *Extended test techniques rationale*  
///
///     - void pipc::pub_sub::SubscriberPtpLayer<>::onNotification(PtpEndpoint<TLayers...>\& endpoint, StateChange change)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kNotSubscribed and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kNotSubscribed and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kNotSubscribed and LayerStateChange set to kValid.
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kSubscriptionPending and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kSubscriptionPending and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kInvalid, public subscription state set to kSubscriptionPending and LayerStateChange set to kValid.
///             - Calling onNotification with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and LayerStateChange set to kValid.
///             - Calling onNotification with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and LayerStateChange set to kValid.
///             - Calling onNotification with internal subscription state set to kNotSubscribed, public subscription state set to kNotSubscribed and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kNotSubscribed, public subscription state set to kNotSubscribed and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kNotSubscribed, public subscription state set to kNotSubscribed and LayerStateChange set to kValid.
///             - Calling onNotification with internal subscription state set to kUnsubscriptionPending, public subscription state set to kNotSubscribed and LayerStateChange set to kInvalid.
///             - Calling onNotification with internal subscription state set to kUnsubscriptionPending, public subscription state set to kNotSubscribed and LayerStateChange set to kIdle.
///             - Calling onNotification with internal subscription state set to kUnsubscriptionPending, public subscription state set to kNotSubscribed and LayerStateChange set to kValid.
///
///          - interface testing: applicable, *onNotification* is a public method of SubscriberPtpLayer class and it is tested.
///
///     - pipc::ReturnCode pipc::pub_sub::SubscriberPtpLayer<>::requestActivation(pipc::protocol::DefaultLayer::PtpEndpoint<TLayers...> \&endpoint)
///         - equivalence classes testing: applicable. Identified equi classes:
///             - Calling requestActivation with internal subscription state set to kSubscribed and public subscription state set to kSubscribed.
///             - Calling requestActivation with internal subscription state set to kSubscriptionPending and public subscription state set to kSubscriptionPending. 
///             - Calling requestActivation with internal subscription state set to kNotSubscribed and public subscription state set to kNotSubscribed. 
///             - Calling requestActivation with internal subscription state set to kUnsubscriptionPending and public subscription state set to kNotSubscribed. 
///             - Calling requestActivation with internal subscription state set to kInvalid and public subscription state set to kNotSubscribed. 
///
///         - interface testing: applicable, *requestActivation* is a public method of SubscriberPtpLayer class and it is tested.
///
///     - pipc::ReturnCode pipc::pub_sub::SubscriberPtpLayer<>::requestDeactivation(pipc::protocol::DefaultLayer::PtpEndpoint<TLayers...> \&endpoint)
///         - equivalence classes testing:  applicable. Identified equi classes:
///             - Calling requestDeactivation with internal subscription state set to kSubscribed and public subscription state set to kSubscribed.
///             - Calling requestDeactivation with internal subscription state set to kSubscriptionPending and public subscription state set to kSubscriptionPending. 
///             - Calling requestDeactivation with internal subscription state set to kNotSubscribed and public subscription state set to kNotSubscribed. 
///             - Calling requestDeactivation with internal subscription state set to kUnsubscriptionPending and public subscription state set to kNotSubscribed. 
///             - Calling requestDeactivation with internal subscription state set to kInvalid and public subscription state set to kSubscriptionPending. 
///
///         - interface testing: applicable, *requestDeactivation* is a public method of SubscriberPtpLayer class and it is tested.
///
///     - pipc::ReturnCode pipc::pub_sub::SubscriberPtpLayer<...>::receive(pipc::protocol::DefaultLayer::PtpEndpoint<...> \&, pipc::protocol::DefaultLayer::Message<...> \&pdu)
///         - equivalence classes testing:  applicable. Identified equi classes:
///             - Calling receive with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and PublisherMsgs set to kSubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and PublisherMsgs set to kUnsubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kSubscribed, public subscription state set to kSubscribed and PublisherMsgs set to kUnsubscriptionNotification. 
///             - Calling receive with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and PublisherMsgs set to kSubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and PublisherMsgs set to kUnsubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kSubscriptionPending, public subscription state set to kSubscriptionPending and PublisherMsgs set to kUnsubscriptionNotification. 
///             - Calling receive with internal subscription state set to kNotSubscribed, public subscription state set to kNotSubscribed and PublisherMsgs set to kSubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kNotSubscribed, public subscription state set to kNotSubscribed and PublisherMsgs set to kUnsubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kUnsubscriptionPending, public subscription state set to kNotSubscribed and PublisherMsgs set to kSubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kUnsubscriptionPending, public subscription state set to kNotSubscribed and PublisherMsgs set to kUnsubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kInvalid, public subscription state set to kSubscriptionPending and PublisherMsgs set to kSubscriptionAcknowledge. 
///             - Calling receive with internal subscription state set to kInvalid, public subscription state set to kSubscriptionPending and PublisherMsgs set to kUnsubscriptionAcknowledge.
///
///         - interface testing: applicable, *receive* is a public method of SubscriberPtpLayer class and its return value is tested.
///
///     .. doxygengroup:: SubscriberPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class SubscriberPtpLayer_UT : public ::testing::Test
{
public:
    SubscriberPtpLayer_UT()
    {
    }

    /** @brief A mocked subscriptionStateChangeHandler. */
    MockFunction<void(SubscriberPublicState)> subscriptionStateChangeHandler;

    /** @brief A mocked eventReceiveHandler. */
    MockFunction<void()> eventReceiveHandler;

    /**
     * @brief Unit under test.
     *
     * @remark
     * Defined locally in this test, as it makes more sense for easier debugging.
     */
    // pub_sub::SubscriberPtpLayer testLayer;
};

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test initial state of the layer.**
///
/// **Test Steps**
///     #. Initialize the layer.
///     #. Check that SubscriberInternalState is kInvalid (cannot subscribe yet).
///     #. Check that SubscriberPublicState is kNotSubscribed (Unsubscribed with publisher's confirmation).
///
/// **Expected Result**
///     #. Expected that after subscriber's layer initialization, the subscriber's internal state is set to kInvalid and the subscriber's public state is set to kNotSubscribed.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, Initialization)
{
    // Initial states shall be invalid and not subscribed
    pub_sub::SubscriberPtpLayer<> testLayer;
    testLayer.init();
    ASSERT_EQ(testLayer.getState(), SubscriberInternalState::kInvalid);
    ASSERT_EQ(testLayer.getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test all actions and state transitions within onNotification.**
///
/// **Test Steps**
///     #. Define a test case for onNotification that contains the initial and expected states of subscription.
///     #. List of all cases we want to test.
///     #. We go through all the cases using a for loop.
///     #. Case 0: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kInvalid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 1: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kIdle.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 2: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kValid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kNotSubscribed.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 3: 
///         #. Set The initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kInvalid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 4: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kIdle.
///         #. Expect call for subscription request.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 5: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kValid.
///         #. Expect call for connection request.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kSubscriptionPending.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 6: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial public subscription state to kSubscribed.
///         #. Set the event from the connection layer to kInvalid.
///         #. Expect call for subscriptionStateChangeHandler callback.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 7: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial public subscription state to kSubscribed.
///         #. Set the event from the connection layer to kIdle.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kSubscribed.
///         #. Check that the public subscription state is set to kSubscribed.
///     #. Case 8: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial public subscription state to kSubscribed.
///         #. Set the event from the connection layer to kValid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kSubscribed.
///         #. Check that the public subscription state is set to kSubscribed.
///     #. Case 9: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kInvalid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 10: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kIdle.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kSubscriptionPending.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 11: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial public subscription state to kSubscriptionPending.
///         #. Set the event from the connection layer to kValid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kSubscriptionPending.
///         #. Check that the public subscription state is set to kSubscriptionPending.
///     #. Case 12: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kInvalid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 13: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kIdle.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kNotSubscribed.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 14: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kValid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kNotSubscribed.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 15: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kInvalid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kInvalid.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 16: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kIdle.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kUnsubscriptionPending.
///         #. Check that the public subscription state is set to kNotSubscribed.
///     #. Case 17: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial public subscription state to kNotSubscribed.
///         #. Set the event from the connection layer to kValid.
///         #. Trigger the onNotification event.
///         #. Check that the internal subscription state is set to kUnsubscriptionPending.
///         #. Check that the public subscription state is set to kNotSubscribed.
///
/// **Expected Result**
///     #. The behavior of the requestActivation function is expected to work correctly in each test case.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, onNotification)
{
    using S0 = SubscriberInternalState;
    using S1 = SubscriberPublicState;
    using E  = LayerStateChange;

    /** @brief Definition of a test case for onNotification. */
    struct OnNotificationTestCase
    {
        /** @brief The initial internal subscription state. */
        SubscriberInternalState stateIn;
        /** @brief The initial public subscription state. */
        SubscriberPublicState subscriptionStateIn;
        /** @brief The event from the connection layer. */
        LayerStateChange event;
        /** @brief The expected internal subscription state. */
        SubscriberInternalState stateOut;
        /** @brief The expected public subscription state. */
        SubscriberPublicState subscriptionStateOut;
    };

    // List of all cases we want to test
    // Invalid events are listed and tested, in this case the expected outputs are equal to the initial states
    // HINT: Make sure to test only valid initial states, a state like {S0::kInvalid, S1::kSubscribed} does not exist!
    OnNotificationTestCase testCases[] = {
        // No. 0
        {S0::kInvalid, S1::kNotSubscribed, E::kInvalid, S0::kInvalid, S1::kNotSubscribed},
        // No. 1
        {S0::kInvalid, S1::kNotSubscribed, E::kIdle, S0::kInvalid, S1::kNotSubscribed},
        // No. 2
        {S0::kInvalid, S1::kNotSubscribed, E::kValid, S0::kNotSubscribed, S1::kNotSubscribed},

        // No. 3
        {S0::kInvalid, S1::kSubscriptionPending, E::kInvalid, S0::kInvalid, S1::kSubscriptionPending},
        // No. 4
        {S0::kInvalid, S1::kSubscriptionPending, E::kIdle, S0::kInvalid, S1::kSubscriptionPending},
        // No. 5
        {S0::kInvalid, S1::kSubscriptionPending, E::kValid, S0::kSubscriptionPending, S1::kSubscriptionPending},

        // No. 6
        {S0::kSubscribed, S1::kSubscribed, E::kInvalid, S0::kInvalid, S1::kSubscriptionPending},
        // No. 7
        {S0::kSubscribed, S1::kSubscribed, E::kIdle, S0::kSubscribed, S1::kSubscribed},
        // No. 8
        {S0::kSubscribed, S1::kSubscribed, E::kValid, S0::kSubscribed, S1::kSubscribed},

        // No. 9
        {S0::kSubscriptionPending, S1::kSubscriptionPending, E::kInvalid, S0::kInvalid, S1::kSubscriptionPending},
        // No. 10
        {S0::kSubscriptionPending,
         S1::kSubscriptionPending,
         E::kIdle,
         S0::kSubscriptionPending,
         S1::kSubscriptionPending},
        // No. 11
        {S0::kSubscriptionPending,
         S1::kSubscriptionPending,
         E::kValid,
         S0::kSubscriptionPending,
         S1::kSubscriptionPending},

        // No. 12
        {S0::kNotSubscribed, S1::kNotSubscribed, E::kInvalid, S0::kInvalid, S1::kNotSubscribed},
        // No. 13
        {S0::kNotSubscribed, S1::kNotSubscribed, E::kIdle, S0::kNotSubscribed, S1::kNotSubscribed},
        // No. 14
        {S0::kNotSubscribed, S1::kNotSubscribed, E::kValid, S0::kNotSubscribed, S1::kNotSubscribed},

        // HINT:
        // {S0::kNotSubscribed, S1::kSubscriptionPending, ...} does not exist, it's a temporary state
        // within testCase no. 5

        // No. 15
        {S0::kUnsubscriptionPending, S1::kNotSubscribed, E::kInvalid, S0::kInvalid, S1::kNotSubscribed},
        // No. 16
        {S0::kUnsubscriptionPending, S1::kNotSubscribed, E::kIdle, S0::kUnsubscriptionPending, S1::kNotSubscribed},
        // No. 17
        {S0::kUnsubscriptionPending, S1::kNotSubscribed, E::kValid, S0::kUnsubscriptionPending, S1::kNotSubscribed},
    };

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        PIPC_LOG_DEBUG() << "TestCase no. " << i;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
        pub_sub::SubscriberPtpLayer<> testLayer;
        MockFunctionWrapper<void(SubscriberPublicState)> subscriptionStateChangeHandler;
        testLayer.registerSubscriptionStateChangeCbk(subscriptionStateChangeHandler.asCommand());

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Set up any EXPECT_CALLs to other mocks due to the testCase
        switch (testCase.event)
        {
        case E::kIdle:
        {
            // Desired subscription leads to connection request
            if ((testCase.stateIn == S0::kInvalid) && (testCase.subscriptionStateIn == S1::kSubscriptionPending))
            {
                EXPECT_CALL(endpoint.layer, requestActivation_);
            }
            break;
        }
        case E::kInvalid:
        {
            // Active subscription leads to subscriptionStateChangeHandler callback
            if (testCase.stateIn == S0::kSubscribed)
            {
                EXPECT_CALL(subscriptionStateChangeHandler, Call(SubscriberPublicState::kSubscriptionPending));
            }
            break;
        }
        case E::kValid:
        {
            // Desired subscription leads to subscription request
            if ((testCase.stateIn == S0::kInvalid) && (testCase.subscriptionStateIn == S1::kSubscriptionPending))
            {
                EXPECT_CALL(endpoint, send_);
            }
            break;
        }
        }

        // Trigger the event
        testLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, testCase.event);

        // Assert that the outputs are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Process a disconnect notification.**
///
/// **Test Steps**
///     #. Set the internal subscription state to kSubscribed.
///     #. Set the public subscription state to kSubscribed. 
///     #. Call onNotification with kInvalid on the subscriber.
///
/// **Expected Result**
///     #. Expectation is that the disconnect notification works properly. 
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, onNotification_Disconnect_NoSubscriptionStateChangeHandler)
{
    // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
    pub_sub::SubscriberPtpLayer<> testLayer;

    // Set the initial state
    testLayer.state_             = SubscriberInternalState::kSubscribed;
    testLayer.subscriptionState_ = SubscriberPublicState::kSubscribed;

    testLayer.onNotification<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, LayerStateChange::kInvalid);
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test all actions and state transitions within requestActivation.**
///
/// **Test Steps**
///     #. Definition of a test case for RequestActivation.
///     #. List of all cases we want to test.
///     #. We go through all the cases using a for loop.
///     #. Case 0: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial external subscription state to kSubscribed.
///         #. Trigger the requestActivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscribed.
///         #. Check that the public subscription state is kSubscribed.
///     #. Case 1: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Trigger the requestActivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 2: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Expect that the subscription message is sent.
///         #. Trigger the requestActivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 3: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #.  Set the initial external subscription state to kNotSubscribed.
///         #. Trigger the requestActivation event and assert that the returned code is set to kOk.
///         #. Expect that the subscription message is sent.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 4: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Trigger the requestActivation event and assert that the returned code is set to kGeneralError.
///         #. Expect that the subscription message is sent.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 5: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Trigger the requestActivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kInvalid.
///         #. Check that the public subscription state is kSubscriptionPending.
///
/// **Expected Result**
///     #.The requestActivation method is expected to work correctly in each of the sub cases above.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, requestActivation)
{
    using S0 = SubscriberInternalState;
    using S1 = SubscriberPublicState;
    using R  = ReturnCode;

    /** @brief Definition of a test case for RequestActivation. */
    struct RequestActivationTestCase
    {
        /** @brief The initial internal subscription state. */
        SubscriberInternalState stateIn;
        /** @brief The initial external subscription state. */
        SubscriberPublicState subscriptionStateIn;
        /** @brief The expected internal subscription state. */
        SubscriberInternalState stateOut;
        /** @brief The expected external subscription state. */
        SubscriberPublicState subscriptionStateOut;
        /** @brief Flag whether we expect a subscription message to be sent. */
        bool expectMsg;
        /** @brief The expected return code. */
        ReturnCode returnCode;
    };

    // List of all cases we want to test
    // HINT: We only need subscriptionStateIn to initialize it with a valid value,
    // it is an invariant regarding overall state input
    RequestActivationTestCase testCases[]
        = {// No. 0
           {S0::kSubscribed, S1::kSubscribed, S0::kSubscribed, S1::kSubscribed, false, R::kOk},
           // No. 1
           {S0::kSubscriptionPending,
            S1::kSubscriptionPending,
            S0::kSubscriptionPending,
            S1::kSubscriptionPending,
            false,
            R::kOk},
           // No. 2
           {S0::kNotSubscribed, S1::kNotSubscribed, S0::kSubscriptionPending, S1::kSubscriptionPending, true, R::kOk},
           // No. 3
           {S0::kUnsubscriptionPending,
            S1::kNotSubscribed,
            S0::kSubscriptionPending,
            S1::kSubscriptionPending,
            true,
            R::kOk},
           // No. 4
           {S0::kUnsubscriptionPending,
            S1::kNotSubscribed,
            S0::kSubscriptionPending,
            S1::kSubscriptionPending,
            true,
            R::kGeneralError},
           // No. 5
           {S0::kInvalid, S1::kNotSubscribed, S0::kInvalid, S1::kSubscriptionPending, false, R::kOk}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        // PIPC_LOG_DEBUG() << "TestCase no. " << i ;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
        pub_sub::SubscriberPtpLayer<> testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Set up any EXPECT_CALLs to other mocks due to the testCase
        if (testCase.expectMsg)
        {
            EXPECT_CALL(endpoint, send_(_)).WillOnce(Return(testCase.returnCode));
        }
        // Special case when being invalid: Request the session layer for activation
        if (testCase.stateIn == S0::kInvalid)
        {
            EXPECT_CALL(endpoint.layer, requestActivation_());
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint),
                  testCase.returnCode);

        // Assert that the output states are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to requestActivation when in a default state.**
///
/// **Test Steps**
///     #. Set the internal subscriber state to its default state.
///     #. Call requestActivation.
///
/// **Expected Result**
///     #. RequestActivation is expected to be callable in the default state.
///
/// @endverbatim
TEST_F(SubscriberPtpLayer_UT, requestActivation_DefaultState)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
    pub_sub::SubscriberPtpLayer<> testLayer;
    testLayer.state_ = static_cast<SubscriberInternalState>(42);

    EXPECT_CALL(endpoint.layer, requestActivation_());
    testLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint);
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test all actions and state transitions within requestDeactivation.**
///
/// **Test Steps**
///     #. Definition of a test case for RequestDeactivation that contains a flag whether we expect a subscription message to be sent, the expected return code, the initial and expected states of subscription.
///     #. List of all cases we want to test.
///     #. We go through all the cases using a for loop.
///     #. Case 0: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial external subscription state to kSubscribed.
///         #. Expect that the subscription message is sent.
///         #. Trigger the requestDeactivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kUnsubscriptionPending.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 1: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Expect that the subscription message is sent.
///         #. Trigger the requestDeactivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kUnsubscriptionPending.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 2: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Trigger the requestDeactivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kNotSubscribed.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 3:
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Trigger the requestDeactivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kUnsubscriptionPending.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 4: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Trigger the requestDeactivation event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kInvalid.
///         #. Check that the public subscription state is kNotSubscribed.
///
/// **Expected Result**
///     #. The behavior of the requestDeactivation function is expected to work correctly in each test case.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, requestDeactivation)
{
    using S0 = SubscriberInternalState;
    using S1 = SubscriberPublicState;
    using R  = ReturnCode;

    /** @brief Definition of a test case for RequestDeactivation. */
    struct RequestDeactivationTestCase
    {
        /** @brief The initial internal subscription state. */
        SubscriberInternalState stateIn;
        /** @brief The initial external subscription state. */
        SubscriberPublicState subscriptionStateIn;
        /** @brief The expected internal subscription state. */
        SubscriberInternalState stateOut;
        /** @brief The expected external subscription state. */
        SubscriberPublicState subscriptionStateOut;
        /** @brief Flag whether we expect a subscription message to be sent. */
        bool expectMsg;
        /** @brief The expected return code. */
        ReturnCode returnCode;
    };

    // List of all cases we want to test
    // HINT: We only need subscriptionStateIn to initialize it with a valid value,
    // it is an invariant regarding overall state input
    RequestDeactivationTestCase testCases[] = {
        // No. 0
        {S0::kSubscribed, S1::kSubscribed, S0::kUnsubscriptionPending, S1::kNotSubscribed, true, R::kOk},
        // No. 1
        {S0::kSubscriptionPending, S1::kSubscriptionPending, S0::kUnsubscriptionPending, S1::kNotSubscribed, true, R::kOk},
        // No. 2
        {S0::kNotSubscribed, S1::kNotSubscribed, S0::kNotSubscribed, S1::kNotSubscribed, false, R::kOk},
        // No. 3
        {S0::kUnsubscriptionPending, S1::kNotSubscribed, S0::kUnsubscriptionPending, S1::kNotSubscribed, false, R::kOk},
        // No. 4
        {S0::kInvalid, S1::kSubscriptionPending, S0::kInvalid, S1::kNotSubscribed, false, R::kOk}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        // PIPC_LOG_DEBUG() << "TestCase no. " << i ;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
        pub_sub::SubscriberPtpLayer<> testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Set up any EXPECT_CALLs to other mocks due to the testCase
        if (testCase.expectMsg)
        {
            EXPECT_CALL(endpoint, send_);
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint),
                  testCase.returnCode);

        // Assert that the output states are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to requestDeactivation when in a default state.**
///
/// **Test Steps**
///     #. Set the internal subscriber state to default state.
///     #. Call requestDeactivation.
///
/// **Expected Result**
///     #. requestDeactivation is expected to work properly in the default state.
///
/// @endverbatim
TEST_F(SubscriberPtpLayer_UT, requestDeactivation_DefaultState)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
    pub_sub::SubscriberPtpLayer<> testLayer;
    testLayer.state_ = static_cast<SubscriberInternalState>(42);

    testLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint);
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to requestDeactivation when in a default state.**
///
/// **Test Steps**
///     #. Set the internal subscription state to kSubscribed.
///     #. Set the public subscription state to kNotSubscribed.
///     #. Trigger the requestDeactivation event and assert the return code with kGeneralError.
///     #. Check that the send event is triggered and has a return code equal to kGeneralError.
///     #. Check that the subscriber's internal subscription state is kUnsubscriptionPending.
///     #. Check that the public subscription state is kNotSubscribed.
///
///
/// **Expected Result**
///     #. If the client has internal subscription state equal to kSubscribed and public subscription state equal to kNotSubscribed and we call the requestDeactivation method, the internal subscription state state becomes kUnsubscriptionPending and the public subscription state  becomes kNotSubscribed.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, requestDeactivation_ErrorEndpointSend)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
    pub_sub::SubscriberPtpLayer<> testLayer;

    // Set the initial state
    testLayer.state_             = SubscriberInternalState::kSubscribed;
    testLayer.subscriptionState_ = SubscriberPublicState::kNotSubscribed;

    EXPECT_CALL(endpoint, send_(_)).WillOnce(Return(ReturnCode::kGeneralError));

    // Trigger the event and assert the return code
    ASSERT_EQ(testLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint),
              ReturnCode::kGeneralError);

    // Assert that the output states are as expected
    auto stateOut = testLayer.state_;
    ASSERT_EQ(stateOut, SubscriberInternalState::kUnsubscriptionPending);
    auto subscriptionStateOut = testLayer.subscriptionState_;
    ASSERT_EQ(subscriptionStateOut, SubscriberPublicState::kNotSubscribed);
}

// clang-format off
/// @addtogroup SubscriberPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test all code paths of the receive function.**
///
/// **Test Steps**
///     #. Definition of a test case for receive function.
///     #. List of all cases we want to test.
///     #. We go through all the cases using a for loop.
///     #. Case 0: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial external subscription state to kSubscribed.
///         #. Create the received message with payload containing the acknowledge of the subscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kSubscribed.
///         #. Check that the public subscription state is kSubscribed.
///     #. Case 1: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial external subscription state to kSubscribed.
///         #. Create the received message with payload containing the acknowledge of the unsubscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kSubscribed.
///         #. Check that the public subscription state is kSubscribed.
///     #. Case 2: 
///         #. Set the initial internal subscription state to kSubscribed.
///         #. Set the initial external subscription state to kSubscribed.
///         #. Create the received message with payload containing kUnsubscriptionNotification.
///         #. Trigger the receive of the event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 3: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Create the received message with payload containing the acknowledge of the subscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscribed.
///         #. Check that the public subscription state is kSubscribed.
///     #. Case 4: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Create the received message with payload containing the acknowledge of the unsubscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 5: 
///         #. Set the initial internal subscription state to kSubscriptionPending.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Create the received message with payload containing kUnsubscriptionNotification.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kSubscriptionPending.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 6: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Create the received message with payload containing the acknowledge of the subscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kNotSubscribed.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 7: 
///         #. Set the initial internal subscription state to kNotSubscribed.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Create the received message with payload containing the acknowledge of the unsubscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kNotSubscribed.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 8: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Create the received message with payload containing the acknowledge of the subscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kUnsubscriptionPending.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 9: 
///         #. Set the initial internal subscription state to kUnsubscriptionPending.
///         #. Set the initial external subscription state to kNotSubscribed.
///         #. Create the received message with payload containing the acknowledge of the unsubscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kOk.
///         #. Check that the internal subscription state is kUnsubscriptionPending.
///         #. Check that the public subscription state is kNotSubscribed.
///     #. Case 10: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Create the received message with payload containing the acknowledge of the subscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kInvalid.
///         #. Check that the public subscription state is kSubscriptionPending.
///     #. Case 11: 
///         #. Set the initial internal subscription state to kInvalid.
///         #. Set the initial external subscription state to kSubscriptionPending.
///         #. Create the received message with payload containing the acknowledge of the unsubscription.
///         #. Trigger the receive of the event and assert that the returned code is set to kAppError.
///         #. Check that the internal subscription state is kInvalid.
///         #. Check that the public subscription state is kSubscriptionPending.
///
/// **Expected Result**
///     #. The receive method is expected to work correctly in each of the sub cases above.
///
/// @endverbatim
// clang-format on
TEST_F(SubscriberPtpLayer_UT, receive)
{
    using S0 = SubscriberInternalState;
    using S1 = SubscriberPublicState;
    using R  = ReturnCode;

    /** @brief Definition of a test case for receive. */
    struct ReceiveTestCase
    {
        /** @brief The initial internal subscription state. */
        SubscriberInternalState stateIn;
        /** @brief The initial external subscription state. */
        SubscriberPublicState subscriptionStateIn;
        /** @brief The received message. */
        PublisherMsgs::Type msg;
        /** @brief The expected internal subscription state. */
        SubscriberInternalState stateOut;
        /** @brief The expected external subscription state. */
        SubscriberPublicState subscriptionStateOut;
        /** @brief The expected return code. */
        ReturnCode returnCode;
    };

    // List of all cases we want to test
    // HINT: We only need subscriptionStateIn to initialize it with a valid value,
    // it is an invariant regarding overall state input
    ReceiveTestCase testCases[] = {// No. 0
                                   {S0::kSubscribed,
                                    S1::kSubscribed,
                                    PublisherMsgs::Type::kSubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kAppError},
                                   // No. 1
                                   {S0::kSubscribed,
                                    S1::kSubscribed,
                                    PublisherMsgs::Type::kUnsubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kAppError},
                                   // No. 2
                                   {S0::kSubscribed,
                                    S1::kSubscribed,
                                    PublisherMsgs::Type::kUnsubscriptionNotification,
                                    S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    R::kOk},
                                   // No. 3
                                   {S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::Type::kSubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kOk},
                                   // No. 4
                                   {S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::Type::kUnsubscriptionAcknowledge,
                                    S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    R::kOk},
                                   // No. 5
                                   {S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::Type::kUnsubscriptionNotification,
                                    S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    R::kAppError},
                                   // No. 6
                                   {S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::Type::kSubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 7
                                   {S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::Type::kUnsubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 8
                                   {S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::Type::kSubscriptionAcknowledge,
                                    S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 9
                                   {S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::Type::kUnsubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kOk},
                                   // No. 10
                                   {S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::Type::kSubscriptionAcknowledge,
                                    S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    R::kAppError},
                                   // No. 11
                                   {S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::Type::kUnsubscriptionAcknowledge,
                                    S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    R::kAppError}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        // PIPC_LOG_DEBUG() << "TestCase no. " << i ;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer<>> endpoint;
        pub_sub::SubscriberPtpLayer<> testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Assemble the test message
        protocol::Message<PublisherMsg,
                          static_cast<size_t>(protocol::LayerType::kApp),
                          Mock_DefaultLayer,
                          Mock_DefaultLayer,
                          Mock_DefaultLayer,
                          pub_sub::SubscriberPtpLayer<>>
            msg;
        switch (testCase.msg)
        {
        case PublisherMsgs::Type::kSubscriptionAcknowledge:
            msg.payload().emplace<PublisherMsgs::SubscriptionAcknowledge>();
            break;
        case PublisherMsgs::Type::kUnsubscriptionAcknowledge:
            msg.payload().emplace<PublisherMsgs::UnsubscriptionAcknowledge>();
            break;
        case PublisherMsgs::Type::kUnsubscriptionNotification:
            msg.payload().emplace<PublisherMsgs::UnsubscriptionNotification>();
            break;
        default:
            ASSERT_TRUE(false) << "Missing assignment in test's switch case statement.";
            break;
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.receive<static_cast<size_t>(protocol::LayerType::kApp)>(endpoint, msg), testCase.returnCode);

        // Assert that the output states are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

} // namespace pub_sub_ut
} // namespace test
