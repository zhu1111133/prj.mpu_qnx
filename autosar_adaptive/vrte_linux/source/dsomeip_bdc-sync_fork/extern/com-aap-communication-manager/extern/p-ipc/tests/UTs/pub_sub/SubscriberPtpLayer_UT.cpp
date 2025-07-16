/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/protocol/Protocol.hpp"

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
/**
 * @brief Basic function tests for SubscriberPtpLayer.
 */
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

/**
 * @test Initial state of the layer.
 */
TEST_F(SubscriberPtpLayer_UT, Initialization)
{
    // Initial states shall be invalid & not subscribed
    pub_sub::SubscriberPtpLayer testLayer;
    testLayer.init();
    ASSERT_EQ(testLayer.getState(), SubscriberInternalState::kInvalid);
    ASSERT_EQ(testLayer.getSubscriptionState(), SubscriberPublicState::kNotSubscribed);
}

/**
 * @test All actions & state transitions within onNotification.
 */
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
        PIPC_LOG_DEBUG() << "TestCase no. " << i << std::endl;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
        pub_sub::SubscriberPtpLayer testLayer;
        MockFunctionWrapper<void(SubscriberPublicState)> subscriptionStateChangeHandler;
        testLayer.registerSubscriptionStateChangeCbk(subscriptionStateChangeHandler.AsStdFunction());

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
        testLayer.onNotification<protocol::kApp>(endpoint, testCase.event);

        // Assert that the outputs are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

/**
 * @test Process a disconnect notification with a registered subscriptionStateChangeHandler.
 */
TEST_F(SubscriberPtpLayer_UT, onNotification_Disconnect_NoSubscriptionStateChangeHandler)
{
    // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
    pub_sub::SubscriberPtpLayer testLayer;

    // Set the initial state
    testLayer.state_             = SubscriberInternalState::kSubscribed;
    testLayer.subscriptionState_ = SubscriberPublicState::kSubscribed;

    testLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kInvalid);
}

/**
 * @test All actions & state transitions within requestActivation.
 */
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
           {S0::kInvalid, S1::kNotSubscribed, S0::kInvalid, S1::kSubscriptionPending, false, R::kOk}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        // std::cout << "TestCase no. " << i << std::endl;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
        pub_sub::SubscriberPtpLayer testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Set up any EXPECT_CALLs to other mocks due to the testCase
        if (testCase.expectMsg)
        {
            EXPECT_CALL(endpoint, send_);
        }
        // Special case when being invalid: Request the session layer for activation
        if (testCase.stateIn == S0::kInvalid)
        {
            EXPECT_CALL(endpoint.layer, requestActivation_());
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.requestActivation<protocol::kApp>(endpoint), testCase.returnCode);

        // Assert that the output states are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

/**
 * @test Call to requestActivation when in a default state.
 */
TEST_F(SubscriberPtpLayer_UT, requestActivation_DefaultState)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
    pub_sub::SubscriberPtpLayer testLayer;
    testLayer.state_ = static_cast<SubscriberInternalState>(42);

    EXPECT_CALL(endpoint.layer, requestActivation_());
    testLayer.requestActivation<protocol::kApp>(endpoint);
}

/**
 * @test All actions & state transitions within requestDeactivation.
 */
TEST_F(SubscriberPtpLayer_UT, requestDeactivation)
{
    using S0 = SubscriberInternalState;
    using S1 = SubscriberPublicState;
    using R  = ReturnCode;

    /** @brief Definition of a test case for RequestActivation. */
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
        // std::cout << "TestCase no. " << i << std::endl;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
        pub_sub::SubscriberPtpLayer testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Set up any EXPECT_CALLs to other mocks due to the testCase
        if (testCase.expectMsg)
        {
            EXPECT_CALL(endpoint, send_);
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.requestDeactivation<protocol::kApp>(endpoint), testCase.returnCode);

        // Assert that the output states are as expected
        auto stateOut = testLayer.state_;
        ASSERT_EQ(stateOut, testCase.stateOut);
        auto subscriptionStateOut = testLayer.subscriptionState_;
        ASSERT_EQ(subscriptionStateOut, testCase.subscriptionStateOut);

        i++;
    }
}

/**
 * @test Call to requestDeactivation when in a default state.
 */
TEST_F(SubscriberPtpLayer_UT, requestDeactivation_DefaultState)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
    pub_sub::SubscriberPtpLayer testLayer;
    testLayer.state_ = static_cast<SubscriberInternalState>(42);

    testLayer.requestDeactivation<protocol::kApp>(endpoint);
}

/**
 * @test All code paths of the receive function.
 */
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
                                    PublisherMsgs::kSubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kAppError},
                                   // No. 1
                                   {S0::kSubscribed,
                                    S1::kSubscribed,
                                    PublisherMsgs::kUnsubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kAppError},
                                   // No. 2
                                   {S0::kSubscribed,
                                    S1::kSubscribed,
                                    PublisherMsgs::kUnsubscriptionNotification,
                                    S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    R::kOk},
                                   // No. 3
                                   {S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::kSubscriptionAcknowledge,
                                    S0::kSubscribed,
                                    S1::kSubscribed,
                                    R::kOk},
                                   // No. 4
                                   {S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::kUnsubscriptionAcknowledge,
                                    S0::kSubscriptionPending,
                                    S1::kSubscriptionPending,
                                    R::kOk},
                                   // No. 5
                                   {S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::kSubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 6
                                   {S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::kUnsubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 7
                                   {S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::kSubscriptionAcknowledge,
                                    S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    R::kAppError},
                                   // No. 8
                                   {S0::kUnsubscriptionPending,
                                    S1::kNotSubscribed,
                                    PublisherMsgs::kUnsubscriptionAcknowledge,
                                    S0::kNotSubscribed,
                                    S1::kNotSubscribed,
                                    R::kOk},
                                   // No. 9
                                   {S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::kSubscriptionAcknowledge,
                                    S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    R::kAppError},
                                   // No. 10
                                   {S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    PublisherMsgs::kUnsubscriptionAcknowledge,
                                    S0::kInvalid,
                                    S1::kSubscriptionPending,
                                    R::kAppError}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        // std::cout << "TestCase no. " << i << std::endl;

        // We need local mock objects to get early feedback for unmatched EXPECT_CALLs.
        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, pub_sub::SubscriberPtpLayer> endpoint;
        pub_sub::SubscriberPtpLayer testLayer;

        // Set the initial state
        testLayer.state_             = testCase.stateIn;
        testLayer.subscriptionState_ = testCase.subscriptionStateIn;

        // Assemble the test message
        protocol::Message<PublisherMsg,
                          protocol::kApp,
                          Mock_DefaultLayer,
                          Mock_DefaultLayer,
                          Mock_DefaultLayer,
                          pub_sub::SubscriberPtpLayer>
            msg;
        switch (testCase.msg)
        {
        case PublisherMsgs::kSubscriptionAcknowledge:
            msg.payload().emplace<PublisherMsgs::SubscriptionAcknowledge>();
            break;
        case PublisherMsgs::kUnsubscriptionAcknowledge:
            msg.payload().emplace<PublisherMsgs::UnsubscriptionAcknowledge>();
            break;
        case PublisherMsgs::kUnsubscriptionNotification:
            msg.payload().emplace<PublisherMsgs::UnsubscriptionNotification>();
            break;
        default:
            ASSERT_TRUE(false) << "Missing assignment in test's switch case statement.";
            break;
        }

        // Trigger the event and assert the return code
        ASSERT_EQ(testLayer.receive<protocol::kApp>(endpoint, msg), testCase.returnCode);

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
