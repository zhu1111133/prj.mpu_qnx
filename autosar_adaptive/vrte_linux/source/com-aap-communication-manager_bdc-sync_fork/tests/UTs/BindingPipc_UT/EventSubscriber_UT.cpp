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

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/EventSubscriber.hpp"
#undef protected
#undef private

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
///     :id: TS_UT_EventSubscriber
///     :status: accepted
///     :tests: SWS_CM_00141, SWS_CM_00706, SWS_CM_00711, SWS_CM_EXT_00301
///
///         **Test Design**
///
///            Unit tests for EventSubscriber.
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
        ON_CALL(testSubscriber.subscriber_, getMailboxMaxSize).WillByDefault(Return(16));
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

    /** @brief context configs. */
    config::ipc::DeploymentContext contextIpc{"testServiceIPC", 2, 0x2};
    com::config::ipc::Event eventCfg{"event1", 1, false, 1024};
    SubscriberType testSubscriber{contextIpc, eventCfg};
    SampleType receiveBuffer[1];
};

/** @test Call init and deinit. */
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
/// **Test Case: Check that GetSubscriptionState works as expected**
///
/// **Test Steps:**
///
///   1. Check that PIPC's subscription states are translated to ARA's subscription states.
///
///   **Expected Result:**
///   The return type of PIPC's subscription state is translated correctly.
///
/// @ID{[SWS_CM_EXT_00301]}
/// @endverbatim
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
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if its requested to store more samples than possible**
///
/// **Test Steps:**
///
///   1. Call Subscribe with a higher value than possible.
///
///   **Expected Result:**
///   The Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @ID{[SWS_CM_00141]}
/// @endverbatim
TEST_F(EventSubscriber_UT, Subscribe_Fail_BigMaxSampleCount)
{
    auto subscribe = testSubscriber.Subscribe(20);

    ASSERT_TRUE(!subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
    EXPECT_EQ(testSubscriber.maxSampleCount_, 0);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns error if there are multiple subscribes with different values**
///
/// **Test Steps:**
///
///   1. Call Subscribe two times with different values.
///
///   **Expected Result:**
///   The second Subscribe call returns ComErrc::kMaxSampleCountNotRealizable.
///
/// @ID{[SWS_CM_00141]}
/// @endverbatim
TEST_F(EventSubscriber_UT, Subscribe_Fail_AlreadySubscribedWithDifferentValue)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
    EXPECT_EQ(testSubscriber.maxSampleCount_, 10);

    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kSubscribed));

    subscribe = testSubscriber.Subscribe(8);
    ASSERT_TRUE(!subscribe.HasValue());
    ASSERT_EQ(subscribe.Error(), ComErrc::kMaxSampleCountNotRealizable);
    EXPECT_EQ(testSubscriber.maxSampleCount_, 10);
}

/**
 * @test Check the Ok scenario of Subscribe.
 *
 */

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the Ok scenario of Subscribe.**
///
/// **Test Steps:**
///
///   1. Call Subscribe with a realizable value.
///
///   **Expected Result:**
///   The Subscribe call does not return an error.
///
/// @ID{[SWS_CM_00141]}
/// @endverbatim
TEST_F(EventSubscriber_UT, Subscribe_OK)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
    EXPECT_EQ(testSubscriber.maxSampleCount_, 10);
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Subscribe returns Ok in case of multiple calls with the same value.**
///
/// **Test Steps:**
///
///   1. Call Subscribe twice with the same, realizable value.
///
///   **Expected Result:**
///   Both Subscribe calls do not return an error.
///
/// @ID{[SWS_CM_00141]}
/// @endverbatim
TEST_F(EventSubscriber_UT, Subscribe_OK_AlreadySubscribedWithSameValue)
{
    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kNotSubscribed));
    EXPECT_CALL(testSubscriber.subscriber_, subscribe).Times(1);

    auto subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
    EXPECT_EQ(testSubscriber.maxSampleCount_, 10);

    EXPECT_CALL(testSubscriber.subscriber_, getSubscriptionState).WillOnce(Return(SubscriberPublicState::kSubscribed));

    subscribe = testSubscriber.Subscribe(10);
    ASSERT_TRUE(subscribe.HasValue());
    EXPECT_EQ(testSubscriber.maxSampleCount_, 10);
}

/**
 * @test Check Unsubscribe.
 *
 */
TEST_F(EventSubscriber_UT, Unsubscribe)
{
    EXPECT_CALL(testSubscriber.subscriber_, unsubscribe).Times(1);
    testSubscriber.Unsubscribe();
}

/**
 * @test Check that SetSubscriptionStateChangeHandler returns error.
 *
 */
TEST_F(EventSubscriber_UT, SetSubscriptionStateChangeHandler_Fail)
{
    auto handlerSet = testSubscriber.SetSubscriptionStateChangeHandler(nullptr);
    ASSERT_TRUE(!handlerSet.HasValue());
    ASSERT_EQ(handlerSet.Error(), ComErrc::kServiceNotAvailable);
}

/**
 * @test UnsetSubscriptionStateChangeHandler.
 *
 */
TEST_F(EventSubscriber_UT, UnsetSubscriptionStateChangeHandler)
{
    // Nothing to check
    testSubscriber.UnsetSubscriptionStateChangeHandler();
}

/**
 * @test Check SetReceiveHandler.
 *
 */
TEST_F(EventSubscriber_UT, SetReceiveHandler)
{
    auto eventHandler = []() {};

    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    auto handlerSet = testSubscriber.SetReceiveHandler(eventHandler);
    ASSERT_TRUE(handlerSet.HasValue());
}

/**
 * @test Check UnsetReceiveHandler.
 *
 */
TEST_F(EventSubscriber_UT, UnsetReceiveHandler)
{
    EXPECT_CALL(testSubscriber.dispatcher_, stop).Times(1);
    auto handlerUnset = testSubscriber.UnsetReceiveHandler();
    ASSERT_TRUE(handlerUnset.HasValue());
}

/**
 * @test Check GetE2EStateMachineState.
 *
 */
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
/// **Test Steps:**
///
///   1. Check the initial free sample count.
///
///   **Expected Result:**
///   The initial free sample count is equal to 10.
///
///   2. Check the free sample count after receiving two samples.
///
///   **Expected Result:**
///   The free sample count is equal to 8.
///
///   3. Check the free sample count after the received samples are destroyed.
///
///   **Expected Result:**
///   The free sample count is equal to 10.
///
/// @endverbatim
/// @ID{[SWS_CM_00706]}
TEST_F(EventSubscriber_UT, GetFreeSampleCount)
{
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillRepeatedly([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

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

/**
 * @test Check the ok scenario of GetSample.
 *
 */
TEST_F(EventSubscriber_UT, GetSample_OK)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

    auto sampleResult = testSubscriber.GetSample(true);
    ASSERT_TRUE(sampleResult.HasValue());
}

/**
 * @test Check that GetSample returns error in case there is nothing to receive.
 *
 */
TEST_F(EventSubscriber_UT, GetSample_Fail_NoMoreSamples)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_)).WillOnce(Return(false));

    auto sampleResult = testSubscriber.GetSample(true);
    ASSERT_FALSE(sampleResult.HasValue());
    ASSERT_EQ(sampleResult.Error(), SubscriberType::GetSampleReturnCode::kNoSample);
}

/**
 * @test Check that GetSample returns error in case there are no free samples.
 *
 */
TEST_F(EventSubscriber_UT, GetSample_Fail_TooManySamples)
{
    subscribe(1);
    EXPECT_CALL(testSubscriber.subscriber_, tryReceive(_))
        .WillOnce([&](pipc::loan::LoanedSamplePtr<const SampleType>& loanedPtr) {
            loanedPtr = getReceivePtr();
            return true;
        });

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
/// **Test Steps:**
///
///   1. call invokeReceiveHandlerDispatcher() with an empty mailbox.
///
///   **Expected Result:**
///   The mockedReceiveHandler is not called.
///
///   Note for SWS_CM_00711:
///   invokeReceiveHandlerDispatcher is checking the mailbox size.
///   The mailbox is fetched in GetSample. GetSample is called in GetNewSamples.
///
/// @endverbatim
/// @ID{[SWS_CM_00711]}
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_empty_Mailbox)
{
    MockFunction<void()> mockedReceivHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceivHandler, Call).Times(0);
    // SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    auto handlerSet = testSubscriber.SetReceiveHandler(mockedReceivHandler.AsStdFunction());
    ASSERT_TRUE(handlerSet.HasValue());

    testSubscriber.internalReceiveHandler();
}

/// @addtogroup EventSubscriber_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that ReceiveHandler is called if mailbox is not empty**
///
/// **Test Steps:**
///
///   1. call invokeReceiveHandlerDispatcher() with a message in the mailbox.
///
///   **Expected Result:**
///   The mockedReceiveHandler is called.
///
///   Note for SWS_CM_00711:
///   invokeReceiveHandlerDispatcher is checking the mailbox size.
///   The mailbox is fetched in GetSample. GetSample is called in GetNewSamples.
///
/// @endverbatim
/// @ID{[SWS_CM_00711]}
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_call_receiveHandler)
{
    MockFunction<void()> mockedReceivHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceivHandler, Call).Times(1);
    // SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(1);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    auto handlerSet = testSubscriber.SetReceiveHandler(mockedReceivHandler.AsStdFunction());
    ASSERT_TRUE(handlerSet.HasValue());

    // simulate a received msg (non empty mailbox)
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().try_emplace(), pipc::ReturnCode::kOk);
    testSubscriber.internalReceiveHandler();
}

/**
 * @test Check invokeReceiveHandlerDispatcher() functionality.
 *
 */
TEST_F(EventSubscriber_UT, invokeReceiveHandlerDispatcher_no_registered_receiveHandler)
{
    MockFunction<void()> mockedReceivHandler;
    pipc::pub_sub::LoanSubscriberPtpLayer loanSubscriberPtpLayer{};
    EXPECT_CALL(mockedReceivHandler, Call).Times(0);
    // no SetReceiveHandler() is called
    EXPECT_CALL(testSubscriber.dispatcher_, start).Times(0);
    EXPECT_CALL(testSubscriber.subscriber_, getAppLayer).WillOnce(ReturnRef(loanSubscriberPtpLayer));

    // simulate a received msg (non empty mailbox)
    ASSERT_EQ(loanSubscriberPtpLayer.getMailbox().try_emplace(), pipc::ReturnCode::kOk);
    testSubscriber.internalReceiveHandler();
}
} // namespace testing
} // namespace binding_pipc
} // namespace com
