//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//============================================================================

// PIPC Mockins
#include "mockins/com/utils/CallbackDispatcher.hpp"
#include "mockins/pipc/pub_sub/LoanSubscriber.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Common config
#include "Configs.hpp"
#include "pipc/utils/Command.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/EventSubscriber.hpp"
#undef protected
#undef private

#include "pipc/utils/Optional.hpp"
#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace binding_pipc
{
namespace testing
{
/// @defgroup EventSubscriber_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: EventSubscriber_UT
///     :id: TS_EventSubscriber_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_00141_1, SWS_CM_EXT_00706_1, SWS_CM_EXT_00711_1, SWS_CM_EXT_00301, SWS_CM_EXT_90003
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This unit test case is to verify the functionalities of EventSubscriber.
///
///     **Test Design**
///
///         Check the various member functions of EventSubscriber.
///
///         .. doxygengroup:: EventSubscriber_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class EventSubscriber_UT : public ::testing::Test
{
public:
    using ComErrc               = ara::com::ComErrc;
    using E2ESMState            = ara::com::e2e::SMState;
    using SampleType            = uint32_t;
    using SubscriberPublicState = pipc::pub_sub::SubscriberPublicState;
    using SubscriptionState     = ara::com::SubscriptionState;
    using SubscriberType        = EventSubscriber<SampleType>;

    EventSubscriber_UT()
    {
        commonExpects();
        testSubscriberOptional.emplace(contextIpc, eventCfgIpc);
    }

    void subscribe(size_t maxSampleCount)
    {
        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kNotSubscribed));
        EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

        testSubscriber.Subscribe(maxSampleCount);
    }

    pipc::loan::LoanedSamplePtr<const SampleType> getReceivePtr()
    {
        pipc::loan::LoanedSamplePtr<const SampleType>::deleter_type deleter{&EventSubscriber_UT::ResetLoanedObject,
                                                                            this,
                                                                            0};
        return pipc::loan::LoanedSamplePtr<const SampleType>{receiveBuffer, deleter};
    }

    static void ResetLoanedObject(EventSubscriber_UT*, pipc::loan::LoanId)
    {
    }

    pipc::utils::Optional<SubscriberType> testSubscriberOptional;
    SubscriberType& testSubscriber = *testSubscriberOptional;
    SampleType receiveBuffer[1];
};

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Constructor with different deployment**
///
/// **Test Steps**
///
///  1. Create an EventSubscriber with an IPC event.
///  2. Create an EventSubscriber with an IMPLICIT event.
///
/// **Expected Result**
///
///  Constructor calls succeed.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, Constructor)
{
    // IPC checked during UT creation

    testSubscriberOptional.emplace(contextImplicit, eventCfgImplicit);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check init() and deinit() of subscriber**
///
/// **Test Steps**
///  1. Call init().
///  2. Call deinit().
///
/// **Expected Result**
///  1. doRegistration() is called.
///  2. doUnregistration() and stop() is called.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, init_deinit)
{
    EXPECT_CALL(testSubscriber.subscriber_, doRegistration);
    testSubscriber.init();

    EXPECT_CALL(testSubscriber.subscriber_, doUnregistration);
    EXPECT_CALL(testSubscriber.dispatcher_, stop);
    testSubscriber.deinit();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check deinit() when IAM grant was denied**
///
/// **Test Steps**
///  1. Call deinit() when IAM grant was denied.
///
/// **Expected Result**
///  1. doUnregistration() and stop() are not called.
///
TEST_F(EventSubscriber_UT, deinit_IAMGrantDenied)
{
    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(testSubscriber.subscriber_, doUnregistration).Times(0);
    EXPECT_CALL(testSubscriber.dispatcher_, stop).Times(0);
    testSubscriber.deinit();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSubscriptionState works as expected**
///
/// **Test Steps**
///  1. Check that PIPC's subscription states are translated to ARA's subscription states.
///
/// **Expected Result**
///  The return type of PIPC's subscription state is translated correctly.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00301]}
TEST_F(EventSubscriber_UT, GetSubscriptionState)
{
    {
        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kNotSubscribed));

        EXPECT_EQ(testSubscriber.GetSubscriptionState(), SubscriptionState::kNotSubscribed);
    }

    {
        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kSubscribed));

        EXPECT_EQ(testSubscriber.GetSubscriptionState(), SubscriptionState::kSubscribed);
    }

    {
        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState)
            .WillOnce(Return(SubscriberPublicState::kSubscriptionPending));

        EXPECT_EQ(testSubscriber.GetSubscriptionState(), SubscriptionState::kSubscriptionPending);
    }

    {
        auto invalidState = static_cast<SubscriberPublicState>(
            std::numeric_limits<std::underlying_type<SubscriberPublicState>::type>::max());

        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(invalidState));

        EXPECT_EQ(testSubscriber.GetSubscriptionState(), SubscriptionState::kSubscriptionPending);
    }

    // IAM grant denied
    {
        EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));
        EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).Times(0);

        EXPECT_EQ(testSubscriber.GetSubscriptionState(), SubscriptionState::kNotSubscribed);
    }
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if its requested to store more samples than possible**
///
/// **Test Steps**
///  1. Call Subscribe with a higher value than possible.
///
/// **Expected Result**
///  The Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
TEST_F(EventSubscriber_UT, Subscribe_Fail_BigMaxSampleCount)
{
    auto subscribe = testSubscriber.Subscribe(20);

    ASSERT_TRUE(!subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
    EXPECT_EQ(testSubscriber.subscriber_.getSubscriptionMaxSampleCount(), 0);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if there are multiple subscribes with different values**
///
/// **Test Steps**
///  1. Call Subscribe two times with different values.
///
/// **Expected Result**
///  The second Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
TEST_F(EventSubscriber_UT, Subscribe_Fail_AlreadySubscribedWithDifferentValue)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());

    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kSubscribed));

    subscribe = testSubscriber.Subscribe(8);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of Subscribe**
///
/// **Test Steps**
///  1. Call Subscribe with a realizable value.
///
/// **Expected Result**
///  The Subscribe call does not return an error.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
TEST_F(EventSubscriber_UT, Subscribe_OK)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of Subscribe**
///
/// **Test Steps**
///  1. Call Subscribe with a realizable value but the acknowledged value is different.
///
/// **Expected Result**
///  The Subscribe call does not return an error.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, Subscribe_differentAcknowledgedSampleCount_OK)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(9));

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the IAM grant denied scenario of Subscribe**
///
/// **Test Steps**
///  1. Call Subscribe for a subscriber who doesn't have IAM grant to register.
///
/// **Expected Result**
///  The Subscribe call returns ComErrc::kGrantEnforcementError.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_90003]}
TEST_F(EventSubscriber_UT, Subscribe_Fail_IAMGrantDenied)
{
    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_FALSE(subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kGrantEnforcementError);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns Ok in case of multiple calls with the same value**
///
/// **Test Steps**
///  1. Call Subscribe twice with the same, realizable value.
///
/// **Expected Result**
///  Both Subscribe calls do not return an error.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00141_1]}
TEST_F(EventSubscriber_UT, Subscribe_OK_AlreadySubscribedWithSameValue)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());

    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kSubscribed));

    subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Unsubscribe**
///
/// **Test Steps**
///  1. Call Unsubscribe on intern Subscriber.
///
/// **Expected Result**
///  Unsubscribe was called.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, Unsubscribe)
{
    EXPECT_CALL(testSubscriber.subscriber_, unsubscribe).Times(1);
    testSubscriber.Unsubscribe();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check Unsubscribe in case IAM grant was denied**
///
/// **Test Steps**
///  1. Call Unsubscribe when IAM grant was denied.
///
/// **Expected Result**
///  Unsubscribe is not called on the intern Subscriber.
///
TEST_F(EventSubscriber_UT, Unsubscribe_IAMGrantDenied)
{
    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(testSubscriber.subscriber_, unsubscribe).Times(0);
    testSubscriber.Unsubscribe();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check SetSubscriptionStateChangeHandler with nullptr**
///
/// **Test Steps**
///  1. Call SetSubscriptionStateChangeHandler.
///
/// **Expected Result**
///  The SetSubscriptionStateChangeHandler call does return an error.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, SetSubscriptionStateChangeHandler_Fail)
{
    auto handlerSet = testSubscriber.SetSubscriptionStateChangeHandler(nullptr);
    ASSERT_TRUE(!handlerSet.HasValue());
    ASSERT_EQ(handlerSet.Error(), ComErrc::kServiceNotAvailable);
}

// TODO: what are we testing here?
/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check UnsetSubscriptionStateChangeHandler**
///
/// **Test Steps**
///  1. Call UnsetSubscriptionStateChangeHandler.
///
/// **Expected Result**
///  No result expected.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, UnsetSubscriptionStateChangeHandler)
{
    // Nothing to check
    testSubscriber.UnsetSubscriptionStateChangeHandler();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check SetReceiveHandler**
///
/// **Test Steps**
///  1. Call SetReceiveHandler.
///
/// **Expected Result**
///  The received handler has a value.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, SetReceiveHandler)
{
    auto eventHandler = []() {};

    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    auto handlerSet = testSubscriber.SetReceiveHandler(eventHandler);
    ASSERT_TRUE(handlerSet.HasValue());
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check SetReceiveHandler in case IAM grant was denied**
///
/// **Test Steps**
///  1. Call SetReceiveHandler when IAM grant was denied.
///
/// **Expected Result**
///  The received result contains the error ComErrc::kGrantEnforcementError.
///
TEST_F(EventSubscriber_UT, SetReceiveHandler_Fail_IAMGrantDenied)
{
    auto eventHandler = []() {};

    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(0);
    auto handlerSet = testSubscriber.SetReceiveHandler(eventHandler);
    ASSERT_FALSE(handlerSet.HasValue());
    ASSERT_EQ(handlerSet.Error(), ComErrc::kGrantEnforcementError);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check UnsetReceiveHandler**
///
/// **Test Steps**
///  1. Call UnsetReceiveHandler.
///
/// **Expected Result**
///  The received handler has a value.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, UnsetReceiveHandler)
{
    EXPECT_CALL(testSubscriber.dispatcher_, stop).Times(1);
    auto handlerUnset = testSubscriber.UnsetReceiveHandler();
    ASSERT_TRUE(handlerUnset.HasValue());
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check UnsetReceiveHandler in case IAM grant was denied**
///
/// **Test Steps**
///  1. Call UnsetReceiveHandler when IAM grant was denied.
///
/// **Expected Result**
///  The received result contains the error ComErrc::kGrantEnforcementError.
///
TEST_F(EventSubscriber_UT, UnsetReceiveHandler_Fail_IAMGrantDenied)
{
    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));
    EXPECT_CALL(testSubscriber.dispatcher_, stop).Times(0);
    auto handlerUnset = testSubscriber.UnsetReceiveHandler();
    ASSERT_FALSE(handlerUnset.HasValue());
    ASSERT_EQ(handlerUnset.Error(), ComErrc::kGrantEnforcementError);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check GetE2EStateMachineState**
///
/// **Test Steps**
///  1. Call GetE2EStateMachineState.
///
/// **Expected Result**
///  The GetE2EStateMachineState of the testSubsriber is E2ESMState::kStateMDisabled.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, GetE2EStateMachineState)
{
    EXPECT_EQ(testSubscriber.GetE2EStateMachineState(), E2ESMState::kStateMDisabled);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetFreeSampleCount works as expected**
///
/// This test case uses a subscribed unit under test with maxSampleCount = 10.
///
/// **Test Steps**
///  1. Check the initial free sample count.
///  2. Check the free sample count after receiving two samples.
///  3. Check the free sample count after the received samples are destroyed.
///
/// **Expected Result**
///  1. The initial free sample count is equal to 10.
///  2. The free sample count is equal to 8.
///  3. The free sample count is equal to 10.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00706_1]}
TEST_F(EventSubscriber_UT, GetFreeSampleCount)
{
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillRepeatedly([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(10));

    subscribe(10);

    EXPECT_EQ(testSubscriber.GetFreeSampleCount(), 10);

    {
        // Get two samples
        auto sample1 = testSubscriber.GetSample(true);
        auto sample2 = testSubscriber.GetSample(true);

        (void)sample1;
        (void)sample2;

        EXPECT_EQ(testSubscriber.GetFreeSampleCount(), 8);
    }

    // Samples are destroyed
    EXPECT_EQ(testSubscriber.GetFreeSampleCount(), 10);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of GetSample**
///
/// **Test Steps**
///  1. Call GetSample.
///
/// **Expected Result**
///  The GetSample call returns a value.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, GetSample_OK)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillOnce(Return(1));

    auto sampleResult = testSubscriber.GetSample(true);
    ASSERT_TRUE(sampleResult.HasValue());
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check GetSample in case there is nothing to receive**
///
/// **Test Steps**
///  1. Call GetSample.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kNoSample.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, GetSample_Fail_NoMoreSamples)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_)).WillOnce(Return(false));
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    auto sampleResult = testSubscriber.GetSample(true);
    ASSERT_FALSE(sampleResult.HasValue());
    ASSERT_EQ(sampleResult.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check GetSample in case there are no free samples**
///
/// **Test Steps**
///  1. Call GetSample.
///
/// **Expected Result**
///  The GetSample call returns the error SubscriberType::GetSampleReturnCode::kMaxSamplesReached.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, GetSample_Fail_TooManySamples)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionMaxSampleCount).WillRepeatedly(Return(1));

    auto sample1 = testSubscriber.GetSample(true);
    ASSERT_TRUE(sample1.HasValue());

    auto sample2 = testSubscriber.GetSample(true);
    ASSERT_FALSE(sample2.HasValue());
    ASSERT_EQ(sample2.Error(), SubscriberType::GetSampleReturnCode::kMaxSamplesReached);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that ReceiveHandler is not called if mailbox is empty**
///
/// **Test Steps**
///  1. Call invokeReceiveHandlerDispatcher() with an empty mailbox.
///
/// **Expected Result**
///  The mockedReceiveHandler is not called.
///
/// **Note for SWS_CM_EXT_00711_1**
///  invokeReceiveHandlerDispatcher is checking the mailbox size.
///  The mailbox is fetched in GetSample. GetSample is called in GetNewSamples.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00711_1]}
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_empty_Mailbox)
{
    MockFunctionWrapper<void()> mockedReceiveHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceiveHandler, Call).Times(0);
    // SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    auto handlerSet = testSubscriber.SetReceiveHandler(mockedReceiveHandler.asCommand());
    ASSERT_TRUE(handlerSet.HasValue());

    testSubscriber.dispatcher_.registeredCallback();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that ReceiveHandler is called if mailbox is not empty**
///
/// **Test Steps**
///  1. call invokeReceiveHandlerDispatcher() with a message in the mailbox.
///
/// **Expected Result**
///  The mockedReceiveHandler is called.
///
/// **Note for SWS_CM_EXT_00711_1**
///  invokeReceiveHandlerDispatcher is checking the mailbox size.
///  The mailbox is fetched in GetSample. GetSample is called in GetNewSamples.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00711_1]}
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_call_receiveHandler)
{
    MockFunctionWrapper<void()> mockedReceiveHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceiveHandler, Call).Times(1);
    // SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    auto handlerSet = testSubscriber.SetReceiveHandler(mockedReceiveHandler.asCommand());
    ASSERT_TRUE(handlerSet.HasValue());

    // simulate a received msg (non empty mailbox)
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().try_emplace(), pipc::ReturnCode::kOk);
    testSubscriber.dispatcher_.registeredCallback();
}

/**
 * @test Check invokeReceiveHandlerDispatcher() functionality.
 *
 */
// TODO: In the previous test, we say that if we call receiveHandler, then mockedReceivedHandler will be called.
// And in this test, we say that if we don't call receiveHandler, then mockedReceivedHandler won't be called either.
// Shouldn't that be self-evident somewhere?
/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that ReceiveHandler is not called if mailbox is not empty**
///
/// **Test Steps**
///  1. call invokeReceiveHandlerDispatcher() with a message in the mailbox.
///
/// **Expected Result**
///  The mockedReceiveHandler is not called.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_no_registered_receiveHandler)
{
    MockFunction<void()> mockedReceiveHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceiveHandler, Call).Times(0);
    // no SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(0);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    // simulate a received msg (non empty mailbox)
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().try_emplace(), pipc::ReturnCode::kOk);
    testSubscriber.dispatcher_.registeredCallback();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that isGrantDenied call is redirected to the intern subscriber**
///
/// **Test Steps**
///  1. Call isGrantDenied.
///
/// **Expected Result**
///  The isGrantDenied function from the intern subscriber is called.
///
/// @endverbatim
TEST_F(EventSubscriber_UT, isGrantDenied)
{
    EXPECT_CALL(testSubscriber.subscriber_, isGrantDenied).WillOnce(Return(true));

    EXPECT_TRUE(testSubscriber.isGrantDenied());
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
