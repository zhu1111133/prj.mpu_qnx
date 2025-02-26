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
#include "ara/runtime.h"
#include "com/testing/bt/api/iapp3notification_proxy.h"
#include "com/testing/bt/api/setgethandlertest_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>

#define APP_NAME "/BT_Events_app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::api::proxy;

std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

///
/// @defgroup BT_Events_tests API tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Events
///     :id: TS_BT_Events
///     :status: accepted
///     :tests: SWS_CM_00182, SWS_CM_00703, SWS_CM_00704, SWS_CM_00706, SWS_CM_10291,
///             SWS_CM_10293, SWS_CM_10295, SWS_CM_10296, SC_COM_ARA_COM, 
///             SC_COM_BINDING_PIPC, SC_COM_PIPC
///
///         **Test Design**
///             Testing that the COM Events are working properly.
///
///         .. doxygengroup:: BT_Events_Test_Cases
///             :project: VRTE
/// @endverbatim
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

    pipc::utils::Semaphore sem_{0, false};
    size_t nrOfExpectedEvents = 0u;
    size_t receivedEvents     = 0u;
    std::unique_ptr<IApp3NotificationProxy> app3NotificationProxy;
    ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;
};

/// @addtogroup BT_Events_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples API test for return kMaxSamplesReached**
///
/// **Test Steps**
///     #. App1 calls Subscribe with maxSampleCount=2
///     #. App3 sends Event 2 times
///     #. App1 waits to receive all events and get them
///     #. App1 calls GetNewSamples again
///     #. App1 verifies GetNewSamples returns with kMaxSamplesExceeded error
///     #. App3 sends Event 1 times
///     #. App1 calls GetNewSamples again
///     #. App1 verifies GetNewSamples returns with kMaxSamplesExceeded error
///
/// **Expected Result:**
///     #. GetNewSamples returns error 'kMaxSamplesReached' with no free SampleSlots.
///     #. GetNewSamples returns error 'kMaxSamplesReached' with no free SampleSlots regardless of the message sent.
/// @endverbatim
//@ID{[SWS_CM_00704, SWS_CM_10296]}
TEST_F(BT_Events, GetNewSamplesErrorKMaxSamplesExceeded)
{
    nrOfExpectedEvents = 2u;

    // Set the reception handler.
    SetReceiveHandlerForEvent(app3NotificationProxy->DataApp3);

    app3NotificationProxy->DataApp3.Subscribe(nrOfExpectedEvents);
    WaitForEventSubscription(app3NotificationProxy->DataApp3);

    // Send as many events as previously subscribed for
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{nrOfExpectedEvents});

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
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{nrOfExpectedEvents});
    EXPECT_TRUE(sem_.waitFor(5s));

    // Check error of GetNewSamples() with no free SampleSlots independent of received event
    INFO_PRINTF("IApp3NotificationProxy.DataApp3 - GetNewSamples() with no free SampleSlots after event was sent");
    {
        auto result = app3NotificationProxy->DataApp3.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage> sample) { samples.push_back(std::move(sample)); });

        EXPECT_FALSE(result.HasValue());
        EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kMaxSamplesExceeded));
    }
}

/// @addtogroup BT_Events_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples API test about termination condition**
///
///     SWS_CM_10291: This is tested implicitly, as subscription to the specific Event means
///                   the entries mentioned in the requirement, match the entries from the publisher.
///     SWS_CM_10293: This is tested implicitly, as subscription to the specific Event is
///                   successful, and the Event's data received matches the published data.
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
//@ID{[SWS_CM_00703, SWS_CM_10291, SWS_CM_10293, SWS_CM_10295]}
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
        // Ask App3 to send data by event (maxSampleCount+1) times and wait for receiving all events
        nrOfExpectedEvents = maxSampleCount + 1u;
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{nrOfExpectedEvents});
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
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{maxSampleCount});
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

/// @addtogroup BT_Events_Test_Cases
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
///     #. The return value of GetFreeSampleCount is 5 before using sample slots.
///     #. The return value of GetFreeSampleCount is 2 after receiving 3 events
///     #. The return value of GetFreeSampleCount is 5 after releasing sample slots.
/// @endverbatim
//@ID{[SWS_CM_00706]}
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
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{usedSampleSlot});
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

/// @addtogroup BT_Events_Test_Cases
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
///     #. The return value of GetFreeSampleCount is 4 before using sample slots.
///     #. The return value of GetFreeSampleCount is 0 after all sample slots are occupied.
///     #. The return value of GetFreeSampleCount is 4 after releasing sample slots.
/// @endverbatim
//@ID{[SWS_CM_00706]}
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
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{maxSampleCount});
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

/// @addtogroup BT_Events_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Serialization of invocations to the user's ReceiveHandler**
///
/// **Test Steps**
///     #. App1 sets up a proxy with an event receive handler, which increments a nesting depth counter, sleeps for
///     100ms and then decrements the counter
///     #. App3 sends Event 10 times
///
/// **Expected Result:**
///     #. The receive handler's nesting counter does not exceed 1
///     #. The overall test duration is at least 10 * 100ms = 1 second
/// @endverbatim
//@ID{[SWS_CM_00182]}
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
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::SendDataApp3Event{maxSampleCount});
    EXPECT_TRUE(sem_.waitFor(5s));
    auto end = std::chrono::steady_clock::now();

    auto diff = std::chrono::duration_cast<std::chrono::seconds>(end - start).count();
    EXPECT_GE(diff, 1);
}
