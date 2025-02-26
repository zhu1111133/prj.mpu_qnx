//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/com_error_domain.h"
#include "ara/runtime.h"
#include "com/testing/bt/api/iapp3notification_proxy.h"
#include "com/testing/bt/api/setgethandlertest_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>

#define APP_NAME "/app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::api::proxy;

std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

namespace tests
{
namespace binarytests
{
namespace bt_events
{
/// @brief Binary tests for COM Events.
/// @page BT_Events
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Events
///     :id: TS_BT_Events
///     :status: accepted
///     :tests: SWS_CM_EXT_00141_1, SWS_CM_EXT_00182_1, SWS_CM_EXT_00316, SWS_CM_EXT_00703_1, SWS_CM_EXT_00704_1,
///             SWS_CM_EXT_00706_1, SWS_CM_EXT_10291_1, SWS_CM_EXT_10293_1, SWS_CM_EXT_10295_1, SWS_CM_EXT_10296_1,
///             SWS_CM_EXT_10600, SWS_CM_EXT_90437_2, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based, test_interface
///
///         **Test Scope**
///             Testing that the COM Events APIs are working properly.
///
///         **Test Design**
///             Send different number of events at one time, then call GetNewSamples to
///             check the behavior at the Proxy side, when the number of samples exceeds the
///             limit, at termination condition, and at normal operating conditions.
///             In addition it uses different @size annotations as event configuration to check that samples are
///             allocated without errors or exceptions.
///
///             FMEA_REF: 5_Failures_Mitigation
///                   Function 6: Subscribe to Events.
///                   Failure: User Error
///                   Description: - User exceeds subscription limit.
///                                - Request for sample caching higher then supported.
///
///         .. doxygenpage:: BT_Events_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Events : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        INFO_PRINTF("SetUpTestSuite");
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerProxy == nullptr)
        {
            std::cout << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    void SetUp()
    {
        INFO_PRINTF("IApp3NotificationProxy - GetProxy - Instance 17");
        app3NotificationProxy = GetProxy<IApp3NotificationProxy>(IApp3NotificationInstance);
        ASSERT_TRUE(app3NotificationProxy != nullptr);
    }

    void TearDown()
    {
        samples.clear();
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
    }

    template<typename Event>
    void SetReceiveHandlerForEvent(Event& event)
    {
        event.SetReceiveHandler([&]() {
            receivedEvents++;
            if (receivedEvents >= nrOfExpectedEvents)
            {
                sem_.post();
                receivedEvents = 0;
            }
        });
    }

    // Helper method for requesting events from other app and checking if send passed.
    void requestEvents(size_t numOfEvents)
    {
        auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::SendDataApp3Event{numOfEvents});
        EXPECT_EQ(result.index(), TestControllerMsgs::kOk);
    }

    pipc::utils::Semaphore sem_{0, false};
    size_t nrOfExpectedEvents = 0u;
    size_t receivedEvents     = 0u;
    std::unique_ptr<IApp3NotificationProxy> app3NotificationProxy;
    ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;
};
} // namespace fixture

using fixture::BT_Events;

namespace comErrC
{
/// @page  BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples API test for return kMaxSamplesReached**
///
/// **Test Steps**
///     #. App1 calls Subscribe(size_t) with maxSampleCount=2
///     #. App3 sends Event 2 times
///     #. App1 waits to receive all events and get them
///     #. App1 calls GetNewSamples again
///     #. App1 verifies GetNewSamples returns with kMaxSamplesExceeded error
///     #. App3 sends Event 1 times
///     #. App1 calls GetNewSamples again
///     #. App1 verifies GetNewSamples returns with kMaxSamplesExceeded error
///
///     Note: It relates to the FMEA function 6: Subscribe to Events
///
/// **Expected Result:**
///     #. GetNewSamples returns error 'kMaxSamplesReached' with no free SampleSlots
///     #. GetNewSamples returns error 'kMaxSamplesReached' with no free SampleSlots regardless of the message sent
/// @endverbatim
/// @ID{[SWS_CM_EXT_00316, SWS_CM_EXT_00704_1, SWS_CM_EXT_10296_1]}
/// @}
TEST_F(BT_Events, GetNewSamplesErrorKMaxSamplesExceeded)
{
    nrOfExpectedEvents = 2u;

    // Set the reception handler.
    SetReceiveHandlerForEvent(app3NotificationProxy->DataApp3);

    app3NotificationProxy->DataApp3.Subscribe(nrOfExpectedEvents);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    // Send as many events as previously subscribed for
    requestEvents(nrOfExpectedEvents);

    // Wait for reception of all events and get them
    {
        EXPECT_TRUE(sem_.waitFor(5s));
        auto result = app3NotificationProxy->DataApp3.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });
    }

    // Check error of GetNewSamples() with no free SampleSlots
    INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() with no free SampleSlots");
    {
        auto result = app3NotificationProxy->DataApp3.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });

        EXPECT_FALSE(result.HasValue());
        EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kMaxSamplesExceeded));
    }

    // Send another event
    nrOfExpectedEvents = 1;
    requestEvents(nrOfExpectedEvents);
    EXPECT_TRUE(sem_.waitFor(5s));

    // Check error of GetNewSamples() with no free SampleSlots independent of received event
    INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() with no free SampleSlots after event was sent");
    {
        auto result = app3NotificationProxy->DataApp3.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });

        EXPECT_FALSE(result.HasValue());
        EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kMaxSamplesExceeded));
    }
    app3NotificationProxy->DataApp3.Unsubscribe();
}

/// @page  BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe(size_t) API test for return values on repeated Subscribe(size_t) calls**
///
/// **Test Steps**
///     #. App1 calls Subscribe(size_t) two times for the same event with the same sample count
///     #. App1 calls Subscribe(size_t) once again for the same event with different sample count
///
/// **Expected Result:**
///     #. The first and the second Subscribe(size_t) call returns without errors if the event is already subscribed
///     #. The third Subscribe(size_t) call returns with error 'kMaxSampleCountNotRealizable' if the event is already
///        subscribed with a different sample count
/// @endverbatim
/// @ID{[SWS_CM_EXT_00141_1]}
/// @}
TEST_F(BT_Events, ReturnOnRepeatedSubscriptionCalls)
{
    auto subResult = app3NotificationProxy->DataApp3.Subscribe(5);
    EXPECT_TRUE(subResult.HasValue());
    WaitForEventSubscription(app3NotificationProxy->DataApp3);
    subResult = app3NotificationProxy->DataApp3.Subscribe(5);
    EXPECT_TRUE(subResult.HasValue());
    WaitForEventSubscription(app3NotificationProxy->DataApp3);
    subResult = app3NotificationProxy->DataApp3.Subscribe(1);
    EXPECT_FALSE(subResult.HasValue());
    EXPECT_EQ(subResult.Error(), ara::com::ComErrc::kMaxSampleCountNotRealizable);
}

/// @page  BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe(size_t) API test for return kMaxSampleCountNotRealizable**
///
/// **Test Steps**
///     #. App1 calls Subscribe(size_t) with a sampleCount which is too big
///
/// **Expected Result:**
///     #. Subscribe returns error 'kMaxSampleCountNotRealizable' because the requested sample count of the
///        Subscribe(size_t) call is too big
/// @endverbatim
/// @}
TEST_F(BT_Events, SubscribeWithMaxSampleCountTooBig)
{
    std::unique_ptr<SetGetHandlerTestProxy> setGetHandlerTestProxy = GetProxy<SetGetHandlerTestProxy>(
        SetGetHandlerTestInstance);
    auto res = setGetHandlerTestProxy->FieldSetGet.Subscribe(256);
    EXPECT_FALSE(res.HasValue());
    EXPECT_EQ(res.Error(), ara::com::ComErrc::kMaxSampleCountNotRealizable);
}

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe with maxSampleCount higher than maxslotspersubscriber**
///
/// **Test Steps**
///     #. App1 calls Subscribe with maxSampleCount higher than maxslotspersubscriber
///
/// **Expected Result:**
///     #. Subscribe returns error 'kMaxSampleCountNotRealizable' because maxSampleCount
///        is higher than maxslotspersubscriber
/// @endverbatim
/// @}
TEST_F(BT_Events, SubscribeWithMaxSampleCountHigherThanMaxslotspersubscriber)
{
    size_t maxSampleCount{10U};
    SetReceiveHandlerForEvent(app3NotificationProxy->EventWithMaxSlotsPerSubscriber7);
    auto result = app3NotificationProxy->EventWithMaxSlotsPerSubscriber7.Subscribe(maxSampleCount);
    EXPECT_FALSE(result.HasValue());
    EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kMaxSampleCountNotRealizable));
}

} // namespace comErrC

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples API test about termination condition**
///
///     SWS_CM_EXT_10291_1: This is tested implicitly, as subscription to the specific Event means
///                   the entries mentioned in the requirement, match the entries from the publisher
///     SWS_CM_EXT_10293_1: This is tested implicitly, as subscription to the specific Event is
///                   successful, and the Event's data received matches the published data
///
/// **Test Steps**
///     #. App1 calls Subscribe(maxSampleCount=3)
///     #. App1 calls GetNewSamples
///     #. App1 verifies that GetNewSamples returned without new data
///     #. App3 sends Event 4 times
///     #. App1 calls GetNewSamples
///     #. App1 verifies that GetNewSamples returned when the number of used sample slots reached maxSampleCount
///     #. App1 clears "samples"
///     #. App3 sends Event 3 times
///     #. App1 calls GetNewSamples(maxNumberOfSamples=2)
///     #. App1 verifies that GetNewSamples returned with maxNumberOfSamples events
///     #. App1 clears "samples"
///
/// **Expected Result:**
///     #. GetNewSamples returns without new data samples when no new data samples are available
///     #. GetNewSamples returns when number of used sample slots equals maxSampleCount
///     #. GetNewSamples returns when number of data fetched from receive buffers equals maxNumberOfSamples
/// @endverbatim
/// @ID{[SWS_CM_EXT_00316, SWS_CM_EXT_00703_1, SWS_CM_EXT_10291_1, SWS_CM_EXT_10293_1, SWS_CM_EXT_10295_1]}
/// @}
namespace terminationCondition
{
TEST_F(BT_Events, GetNewSamplesTerminationCondition)
{
    uint8_t maxSampleCount     = 3u;
    uint8_t maxNumberOfSamples = 2u;

    // Set the reception handler.
    SetReceiveHandlerForEvent(app3NotificationProxy->DataApp3);

    // Subscribe and wait for successful subscription
    app3NotificationProxy->DataApp3.Subscribe(maxSampleCount);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    // GetNewSamples returns without new data samples
    {
        INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() without new data samples");
        auto result = app3NotificationProxy->DataApp3.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });
        EXPECT_TRUE(result.HasValue());
        EXPECT_EQ(result.Value(), 0);
    }

    // GetNewSamples returns when number of used sample slots equals maxSampleCount
    {
        // Ask App3 to send data by event (maxSampleCount+1) times and wait for receiving just those events which fit
        // into the queue (maxSampleCount)
        nrOfExpectedEvents = maxSampleCount;
        requestEvents(nrOfExpectedEvents + 1U);
        EXPECT_TRUE(sem_.waitFor(5s));

        // Calls GetNewSamples
        INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() after more events received than subscribed for");
        {
            auto result = app3NotificationProxy->DataApp3.GetNewSamples(
                [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });
            EXPECT_TRUE(result.HasValue());
            EXPECT_EQ(result.Value(), maxSampleCount);
        }

        // Check payload
        for (auto& l_sample : samples)
        {
            EXPECT_TRUE(CheckPayload(l_sample->Data));
        }

        // Clear "samples"
        samples.clear();
    }

    // GetNewSamples returns when number of data fetched from receive buffers equals maxNumberOfSamples
    {
        // Ask App3 to send data by event maxSampleCount times and wait for receiving all events
        nrOfExpectedEvents = maxSampleCount;
        requestEvents(maxSampleCount);
        EXPECT_TRUE(sem_.waitFor(5s));

        // Calls GetNewSamples
        INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() with maxNumberOfSamples set");
        {
            auto result = app3NotificationProxy->DataApp3.GetNewSamples(
                [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); },
                maxNumberOfSamples);
            EXPECT_TRUE(result.HasValue());
            EXPECT_EQ(result.Value(), maxNumberOfSamples);
        }
    }
}
} // namespace terminationCondition

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetFreeSampleCount API test in case the number of used sample slots is less than maxSampleCount**
///
/// **Test Steps**
///     #. App1 calls Subscribe(maxSampleCount=5)
///     #. App1 calls GetFreeSampleCount and expects maxSampleCount as return
///     #. App3 sends Event (usedSampleSlot=3) times
///     #. App1 waits to receive all events
///     #. App1 calls GetNewSamples
///     #. App1 calls GetFreeSampleCount and expects (maxSampleCount - usedSampleSlot)
///     #. App1 clears "samples"
///     #. App1 calls GetFreeSampleCount and expects maxSampleCount as return
///
/// **Expected Result:**
///     #. The return value of GetFreeSampleCount is 5 before using sample slots
///     #. The return value of GetFreeSampleCount is 2 after receiving 3 events
///     #. The return value of GetFreeSampleCount is 5 after releasing sample slots
/// @endverbatim
/// @ID{[SWS_CM_EXT_00316, SWS_CM_EXT_00706_1]}
/// @}

namespace freesamplecount
{
TEST_F(BT_Events, GetFreeSampleCountUsedSampleLTMaxSamples)
{
    uint8_t maxSampleCount = 5;
    uint8_t usedSampleSlot = 3;

    // Set the reception handler.
    SetReceiveHandlerForEvent(app3NotificationProxy->DataApp3);

    // Subscribe and wait for successful subscription
    app3NotificationProxy->DataApp3.Subscribe(maxSampleCount);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    INFO_PRINTF("GetFreeSampleCount - expect return maxSampleCount");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), maxSampleCount);

    // Ask App3 to send event usedSampleSlot times and wait for receiving events
    nrOfExpectedEvents = usedSampleSlot;
    requestEvents(usedSampleSlot);
    EXPECT_TRUE(sem_.waitFor(5s));

    // There are only usedSampleSlot samples in result because App3 sent only usedSampleSlot events
    auto result = app3NotificationProxy->DataApp3.GetNewSamples(
        [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value(), usedSampleSlot);

    // Check payload
    for (auto& l_sample : samples)
    {
        EXPECT_TRUE(CheckPayload(l_sample->Data));
    }

    INFO_PRINTF("GetFreeSampleCount - expect return with (maxSampleCount - usedSampleSlot)");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), maxSampleCount - usedSampleSlot);

    samples.clear();
    INFO_PRINTF("'samples' clear --> GetFreeSampleCount - expect return with maxSampleCount");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), maxSampleCount);
}

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetFreeSampleCount API test in case the number of used sample slots is equal to maxSampleCount**
///
/// **Test Steps**
///     #. App1 calls Subscribe(maxSampleCount=4)
///     #. App1 calls GetFreeSampleCount and expects maxSampleCount as return
///     #. App3 sends Event (usedSampleSlot=4) times
///     #. App1 calls GetNewSamples
///     #. App1 calls GetFreeSampleCount and expects 0 as return
///     #. App1 clears "samples"
///     #. App1 calls GetFreeSampleCount and expects maxSampleCount as return
///
/// **Expected Result:**
///     #. The return value of GetFreeSampleCount is 4 before using sample slots
///     #. The return value of GetFreeSampleCount is 0 after all sample slots are occupied
///     #. The return value of GetFreeSampleCount is 4 after releasing sample slots
/// @endverbatim
/// @ID{[SWS_CM_EXT_00316, SWS_CM_EXT_00706_1]}
/// @}

TEST_F(BT_Events, GetFreeSampleCountUsedSamplesEQMaxSamples)
{
    uint8_t maxSampleCount = 4u;
    uint8_t usedSampleSlot = 4u;

    // Set the reception handler.
    SetReceiveHandlerForEvent(app3NotificationProxy->DataApp3);

    // Subscribe and wait for successful subscription
    app3NotificationProxy->DataApp3.Subscribe(maxSampleCount);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    INFO_PRINTF("GetFreeSampleCount - expect return with maxSampleCount");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), maxSampleCount);

    // Ask App3 to send event usedSampleSlot times and wait for reception
    nrOfExpectedEvents = maxSampleCount;
    requestEvents(maxSampleCount);
    EXPECT_TRUE(sem_.waitFor(5s));

    auto result = app3NotificationProxy->DataApp3.GetNewSamples(
        [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value(), usedSampleSlot);

    // Check payload
    for (auto& l_sample : samples)
    {
        EXPECT_TRUE(CheckPayload(l_sample->Data));
    }

    INFO_PRINTF("GetFreeSampleCount - expect return with 0");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), 0);

    samples.clear();
    INFO_PRINTF("'samples' clear --> GetFreeSampleCount - expect return with maxSampleCount");
    EXPECT_EQ(app3NotificationProxy->DataApp3.GetFreeSampleCount(), maxSampleCount);
}
} // namespace freesamplecount

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialization of invocations to the user's ReceiveHandler**
///
/// **Test Steps**
///     #. App1 sets up a proxy with an event receive handler, which increments a nesting depth counter, sleeps for
///        100ms and then decrements the counter
///     #. App3 sends Event 10 times
///
/// **Expected Result:**
///     #. The receive handler's nesting counter does not exceed 1
///     #. The overall test duration is at least 10 * 100ms = 1 second
/// @endverbatim
/// @ID{[SWS_CM_EXT_00182_1, SWS_CM_EXT_00316]}
/// @}
TEST_F(BT_Events, ReceiveHandler_InvokeSerialized)
{
    size_t maxSampleCount = 10U;
    nrOfExpectedEvents    = maxSampleCount;
    size_t nestingDepth   = 0U;

    auto receiveHandler = [this, &nestingDepth]() {
        nestingDepth += 1U;
        receivedEvents += 1U;
        EXPECT_EQ(nestingDepth, 1U);
        std::this_thread::sleep_for(100ms);
        nestingDepth--;
        if (receivedEvents == nrOfExpectedEvents)
        {
            sem_.post();
        }
    };
    app3NotificationProxy->DataApp3.SetReceiveHandler(receiveHandler);

    app3NotificationProxy->DataApp3.Subscribe(maxSampleCount);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    auto start = std::chrono::steady_clock::now();
    requestEvents(maxSampleCount);
    EXPECT_TRUE(sem_.waitFor(5s));
    auto end = std::chrono::steady_clock::now();

    auto diff = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
    EXPECT_GE(diff, 1);
}

/// @page BT_Events_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Multiple allocations of event before send**
///
/// **Test Steps**
///     #. App1 sets up a proxy with an event receive handler
///     #. App3 allocates the event 3 times and sends it
///     #. App1 verifies the received event
///
/// **Expected Result:**
///     #. 1 event is successfully received with data containing the last allocated
/// @endverbatim
/// @}
TEST_F(BT_Events, MultipleAllocates)
{
    size_t numOfAllocates = 3U;
    size_t maxSampleCount = 1U;
    nrOfExpectedEvents    = maxSampleCount;

    std::vector<ara::com::SamplePtr<DataMessage>> samples;
    app3NotificationProxy->DataApp3.SetReceiveHandler([&]() {
        app3NotificationProxy->DataApp3.GetNewSamples([&](ara::com::SamplePtr<DataMessage const> sample) {
            samples.push_back(std::move(sample));
            if (samples.size() == nrOfExpectedEvents)
            {
                sem_.post();
            }
        });
    });

    app3NotificationProxy->DataApp3.Subscribe(maxSampleCount);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::SendDataApp3MultipleAllocates{numOfAllocates});
    EXPECT_EQ(result.index(), TestControllerMsgs::kOk);
    EXPECT_TRUE(sem_.waitFor(5s));

    size_t offset = numOfAllocates - 1;
    for (auto& sample : samples)
    {
        for (size_t i = 0; i < sample->Data.size(); i++)
        {
            EXPECT_EQ(sample->Data[i], (i + offset) % 255);
        }
    }
}

} // namespace bt_events
} // namespace binarytests
} // namespace tests
