//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//================================================================================

// if verbose logging output is needed, uncomment this line
#define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerImpl.hpp"
#include "ara/runtime.h"
#include "com/testing/bt/ipc/testuint8notification_skeleton.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>
#include <memory>
#include <sys/types.h>

#define APP_NAME "/app1" /* unique identifier */
using namespace std::chrono_literals;
using namespace com::testing::bt::ipc::skeleton;
using namespace com::testing::bt::ipc;
using namespace com::testing::proxy;

std::unique_ptr<TestControllerProxyImpl> controllerApp1App2;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App3;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App4;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App5;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App6;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App7;
namespace tests
{
namespace binarytests
{
namespace bt_slow_event_receivers
{
/// @brief Binary tests for IPC communication.
/// @page BT_Slow_Event_Receivers
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Slow_Event_Receivers
///     :id: TS_BT_Slow_Event_Receivers
///     :status: accepted
///     :tests: SWS_CM_EXT_10608, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that slow event receivers won't block other subscribers or provider for the same event.
///
///         **Test Design**
///             Create 6 apps and run them on the same machine, check that receiving events, simulating slow receiving
///             at some apps will not affect other apps received values, or the provider from running normally.
///
///         .. doxygenpage:: BT_Slow_Event_Receivers_Test_Cases
///             :project:  VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_Slow_Event_Receivers : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(APP_NAME);
        controllerApp1App2 = GetProxy<TestControllerProxyImpl>(app1app2ControllerInstance);
        controllerApp1App3 = GetProxy<TestControllerProxyImpl>(app1app3ControllerInstance);
        controllerApp1App4 = GetProxy<TestControllerProxyImpl>(app1app4ControllerInstance);
        controllerApp1App5 = GetProxy<TestControllerProxyImpl>(app1app5ControllerInstance);
        controllerApp1App6 = GetProxy<TestControllerProxyImpl>(app1app6ControllerInstance);
        controllerApp1App7 = GetProxy<TestControllerProxyImpl>(app1app7ControllerInstance);
        if (controllerApp1App2 == nullptr || controllerApp1App3 == nullptr || controllerApp1App4 == nullptr
            || controllerApp1App5 == nullptr || controllerApp1App6 == nullptr || controllerApp1App7 == nullptr)
        {
            std::cerr << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        controllerApp1App2.reset();
        controllerApp1App3.reset();
        controllerApp1App4.reset();
        controllerApp1App5.reset();
        controllerApp1App6.reset();
        controllerApp1App7.reset();
    }

    template<typename TControllerMsg, typename TController>
    void sendControlMsgAndCheckResponse(TControllerMsg&& msg, TController& controller)
    {
        TestControllerMsg response = controller->template callActionWithReturn<TestControllerMsg>(std::move(msg),
                                                                                                  timeout_);
        ASSERT_EQ(response.get<TestControllerMsgs::MsgReply>().errorCode, 0);
    }

    const std::chrono::seconds timeout_{1s};
};
} // namespace fixture

using fixture::BT_Slow_Event_Receivers;

/// @page BT_Slow_Event_Receivers_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication over IPC (Bidirectional, Polling)**
///
/// **Test Steps**
///     1. App1 offers TestUint8Notification service and other apps subscribe to it with the following MaxSampleCount:
///        #. Receiver App2: 9
///        #. Receiver App3: 8
///        #. Receiver App4: 6
///        #. Receiver App5: 5
///        #. Receiver App6: 2
///        #. Receiver App7: 1
///     2. App1 sends first 9 samples
///     3. Receiver apps start restituting the samples as follows:
///        #. Receiver App2: 5
///        #. Receiver App3: 8
///        #. Receiver App4: 2
///        #. Receiver App5: 0
///        #. Receiver App6: 2
///        #. Receiver App7: 1
///     4. App1 sends next 5 samples
///     5. Receiver apps start restituting the samples as follows:
///        #. Receiver App2: 5
///        #. Receiver App3: 5
///        #. Receiver App4: 1
///        #. Receiver App5: 1
///        #. Receiver App6: 2
///        #. Receiver App7: 1
///     6. App1 sends last sample
///     7. Receiver apps start restituting the samples as follows:
///        #. Receiver App2: 5
///        #. Receiver App3: 1
///        #. Receiver App4: 6
///        #. Receiver App5: 5
///        #. Receiver App6: 1
///        #. Receiver App7: 1
///
/// **Expected Result:**
///     1. App2 Skipped 0 values
///     2. App3 Skipped 9th value
///     3. App4 skipped 7th, 8th, 9th, 12th and 13th values
///     4. App5 gets only 1st, 2nd, 3rd, 4th, 5th and 15th values
///     5. App6 gets only 1st, 2nd, 10th, 11th and 15th values
///     6. App7 gets only 1st, 10th, 11th and 15th values
/// @endverbatim
/// @ID {SWS_CM_EXT_10608}
/// @}
namespace events
{
TEST_F(BT_Slow_Event_Receivers, Event_Restitution_PublisherQueue_BigEnough)
{
    TestUint8NotificationSkeleton uint8NotificationSkeleton(app1Uint8NotificationInstance);
    uint8NotificationSkeleton.OfferService();

    const uint8_t app2MaxSampleCount = 9;
    const uint8_t app3MaxSampleCount = 8;
    const uint8_t app4MaxSampleCount = 6;
    const uint8_t app5MaxSampleCount = 5;
    const uint8_t app6MaxSampleCount = 2;
    const uint8_t app7MaxSampleCount = 1;

    auto app2FoundProxy = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app2MaxSampleCount}, timeout_);
    auto app3FoundProxy = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app3MaxSampleCount}, timeout_);
    auto app4FoundProxy = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app4MaxSampleCount}, timeout_);
    auto app5FoundProxy = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app5MaxSampleCount}, timeout_);
    auto app6FoundProxy = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app6MaxSampleCount}, timeout_);
    auto app7FoundProxy = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app7MaxSampleCount}, timeout_);
    ASSERT_EQ(app2FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app3FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app4FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app5FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app6FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app7FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode,
              0);

    // Checking freeSampleCounts
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app2MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app3MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts
    {
        auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app4MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts
    {
        auto result = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app5MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts
    {
        auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app6MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    {
        auto result = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app7MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }

    {
        // Set data sequence to be sent throughout the test from App1
        uint8_t app1_data[15] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};

        // Expected data sequence received from receiving Apps 2->7
        uint8_t app2_Expected_data[15] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
        uint8_t app3_Expected_data[14] = {1, 2, 3, 4, 5, 6, 7, 8, 10, 11, 12, 13, 14, 15};
        uint8_t app4_Expected_data[9]  = {1, 2, 3, 4, 5, 6, 10, 11, 15};
        uint8_t app5_Expected_data[6]  = {1, 2, 3, 4, 5, 15};
        uint8_t app6_Expected_data[5]  = {1, 2, 10, 11, 15};
        uint8_t app7_Expected_data[3]  = {1, 10, 15};

        // Sending the first 9 samples, it is equal to the biggest maxSampleCount value
        for (uint8_t idx = 0; idx < 9; idx++)
        {
            auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
            EXPECT_TRUE(result.HasValue());
        }

        // App2 restitutes 5 samples (1 - 5)
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App3 restitutes 8 samples (1 - 8)
        for (uint8_t idx = 0; idx < 8; idx++)
        {
            auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App4 restitutes 2 samples (1 - 2)
        for (uint8_t idx = 0; idx < 2; idx++)
        {
            auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // Apps 5 restitute 0 samples, to simulate slow receivers and full samples queue

        // App6 restitutes 2 samples (1 - 2)
        for (uint8_t idx = 0; idx < 2; idx++)
        {
            auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App7 restitutes 1 samples (1)
        {
            auto res = controllerApp1App7->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // Sending the next 5 samples ( 9 until 13), in total 14 samples sent after the execution of the loop
        for (uint8_t idx = 9; idx < 14; idx++)
        {
            auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
            EXPECT_TRUE(result.HasValue());
        }

        // App2 restitutes 5 sample (6 - 10)
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App3 restitutes again all sent samples (10 - 14), the 9th got dropped because the sample queue size was too small
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App4 restitutes 1 samples (3)
        {
            auto res = controllerApp1App4->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App5 restitutes 1 sample (1)
        {
            auto res = controllerApp1App5->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // Apps 6 restitute 2 samples (10 - 11)
        for (uint8_t idx = 0; idx < 2; idx++)
        {
            auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App7 restitutes 1 sample (1)
        {
            auto res = controllerApp1App7->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // Sending the last sample ( 15 ), in total 15 samples sent after the execution of the loop
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[14]);
        EXPECT_TRUE(result.HasValue());

        // App2 restitutes again 5 samples (11 - 15), the samples queue of App2 should be empty afterwards
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App3 restitutes 1 samples (15)
        {
            auto res = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App4 restitutes 6 samples (4 - 6, 10, 11 15)
        for (uint8_t idx = 0; idx < 6; idx++)
        {
            auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App5 restitutes 5 sample (2 - 5, 15)
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App5->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App6 restitutes 1 samples (15)
        {
            auto res = controllerApp1App6->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // App7 restitutes 1 sample (15)
        {
            auto res = controllerApp1App7->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
            EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
        }

        // Check that App2 received all expected values
        for (uint8_t idx = 0; idx < 15; idx++)
        {
            auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app2_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App2 has no samples left in the queue
        {
            auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app2MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Check that App3 received all expected values. We expect that the 9th value was dropped, so from the 15 sent
        // samples, just 14 were received
        for (uint8_t idx = 0; idx < 14; idx++)
        {
            auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app3_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App3 has no samples left in the queue
        {
            auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app3MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Check that App4 received all expected values. We expect that the 7th, 8th, 9th, 12th, 13th and 14th values
        // were dropped, so from the 15 sent samples, just 9 were received
        for (uint8_t idx = 0; idx < 9; idx++)
        {
            auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app4_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App4 has no samples left in the queue
        {
            auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app4MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Check that App5 received all expected values. We expect that the 6th, 7th, 8th, 9th, 10th, 11th, 12th, 13th
        // and 14th values were dropped, so from the 15 sent samples, just 6 were received
        for (uint8_t idx = 0; idx < 6; idx++)
        {
            auto result = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app5_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App5 has no samples left in the queue
        {
            auto result = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app5MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Check that App6 received all expected values. We expect that the 3rd, 4th, 5th, 6th, 7th, 8th, 9th, 12th,
        // 13th and 14th values were dropped, so from the 15 sent samples, just 5 were received
        for (uint8_t idx = 0; idx < 5; idx++)
        {
            auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app6_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App6 has no samples left in the queue
        {
            auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app6MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Check that App7 received all expected values. We expect that the 2nd, 3rd, 4th, 5th, 6th, 7th, 8th, 9th,
        // 11th, 12th, 13th and 14th values were dropped, so from the 15 sent samples, just 3 were received
        for (uint8_t idx = 0; idx < 3; idx++)
        {
            auto result = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckValue{app7_Expected_data[idx], idx});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
        }
        // Check that App7 has no samples left in the queue
        {
            auto result = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
                TestControllerMsgs::CheckFreeSampleCount{app7MaxSampleCount});
            EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
        }

        // Call Apps to reset there proxies
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App2);
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App3);
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App4);
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App5);
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App6);
        sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App7);
    }
}

/// @page BT_Slow_Event_Receivers_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Publisher Configuration is too small to react on slow receivers. Samples are completely
/// dropped**
///
/// **Test Steps**
///     1. The Event Publisher Configuration (App1) has a maximum number of samples slots of 14. App1 wants to send in
///        total 36 samples in four charges. All subscriber have a queue size of 9
///     2. App1 sends first the first 9 samples
///     3. App2 restitutes first 9 samples, App3 restitutes 9 sample. App4 nothing. Therewith samples 1 - 9 are held in
///        the publisher sample queue
///     4. App1 sends the second charge of 9 samples. Therewith 18 samples would be in the publisher
///        sample queue, but its just 14 sample big, thus 3 samples are completely dropped
///     5. App2 restitutes 9 more samples, App3 and App4 restitute no samples. Therewith samples 1 - 9 are still held in
///        the publisher sample queue
///     6. App1 sends the last charge of 9 samples. None of these samples are received
///     7. App2, App3 and App4 restitute all samples in there queue
///     8. App1 sends the last charge of 9 samples, App2, 3 and 4 receive all 9 samples
///
///
/// **Expected Result:**
///     1. App2 receives 14 samples, 1 - 14,  28 - 36
///     2. App3 receives 14 samples, 1 - 14, 28 -36
///     3. App4 receives 9 samples, 1 - 9, 28 -36
///     4. App1 skipped every samples after the 14 samples is send because the provider queue is not huge enough
///     5. App2 and App3 just receive the first 14 samples instead of the expected 18 samples (because a developer could
///        expect that every charge of samples got restituted directly)
/// @endverbatim
/// @ID {SWS_CM_EXT_10608}
/// @}
TEST_F(BT_Slow_Event_Receivers, Event_Restitution_PublisherQueue_TooSmall)
{
    TestUint8NotificationSkeleton uint8NotificationSkeleton(app1Uint8NotificationInstance);
    uint8NotificationSkeleton.OfferService();

    const uint8_t app2MaxSampleCount = 9;
    const uint8_t app3MaxSampleCount = 9;
    const uint8_t app4MaxSampleCount = 9;

    auto app2FoundProxy = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app2MaxSampleCount}, timeout_);
    auto app3FoundProxy = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app3MaxSampleCount}, timeout_);
    auto app4FoundProxy = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app4MaxSampleCount}, timeout_);

    ASSERT_EQ(app2FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app3FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode
                  || app4FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode,
              0);

    // Checking freeSampleCounts of App2
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app2MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts of App3
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app3MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }
    // Checking freeSampleCounts of App4
    {
        auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app4MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }

    // Set data sequence to be sent throughout the test from App1
    uint8_t app1_data[] = {1,  2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15, 16, 17, 18,
                           19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36};

    // App2 restitutes 9 samples (1 - 9), than again 9 samples but only 5 are found (10, 11, 12, 13, 14) and then 9
    // samples (28 - 36)
    uint8_t app2_Expected_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 28, 29, 30, 31, 32, 33, 34, 35, 36};
    // App3 restitutes 9 samples (1 - 9), than 0, then 9 samples (10 - 14) and then 9 samples (28 - 36)
    uint8_t app3_Expected_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 28, 29, 30, 31, 32, 33, 34, 35, 36};
    // App4 restitutes 9 samples(1 - 9), before the sender app sends the last 9 events at the end of the test sequence
    // and then 9 samples (28 - 36).
    uint8_t app4_Expected_data[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 28, 29, 30, 31, 32, 33, 34, 35, 36};

    // Sending the first 9 samples, it is equal to the biggest maxSampleCount value
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
        EXPECT_TRUE(result.HasValue());
    }

    // App2 restitutes 9 samples (1 - 9)
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App3 restitutes 9 samples (1 - 9)
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App4 restitutes 0 samples, it hinders the samples 1 - 9 to be deleted from the publisher queue

    // Sending the next 9 samples ( 10 to 18), in total 18 samples sent after the execution of the loop
    for (uint8_t idx = 9; idx < 18; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);

        // Only the first 5 samples will be sent (total 14 samples are in the publishers queue), the sending of the
        // other samples will fail
        if (idx < 14)
        {
            EXPECT_TRUE(result.HasValue());
        }
        else
        {
            EXPECT_FALSE(result.HasValue());
        }
    }

    // App2 restitutes 9 samples, all other samples are dropped because no subscriber with free slots is left
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // App3 restitutes nothing, it hinders the samples 10 - 14 to be deleted from the publisher queue

    // App4 restitutes nothing, it hinders the samples 1 - 9 to be deleted from the publisher queue

    // Sending the last 10 samples ( 18 until 27), in total 27 samples sent after the execution of the loop
    for (uint8_t idx = 18; idx < 27; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
        EXPECT_FALSE(result.HasValue());
    }

    // App2 should not restitute anything anymore because no samples shall be received.
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // App3 restitutes 5 samples
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // App4 restitutes 9 samples
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App4->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // Sending the last 9 samples
    for (uint8_t idx = 27; idx < 36; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
        EXPECT_TRUE(result.HasValue());
    }

    // App2 restitutes 9 samples.
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // App3 restitutes 9 samples
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // App4 restitutes 9 samples
    for (uint8_t idx = 0; idx < 27; idx++)
    {
        controllerApp1App4->callAction<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    }

    // Check that App2 received all expected values
    for (uint8_t idx = 0; idx < 23; idx++)
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app2_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }
    // Check that App2 has no samples left in the queue
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app2MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }

    // Check that App3 received all expected values
    for (uint8_t idx = 0; idx < 23; idx++)
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app3_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }
    // Check that App3 has no samples left in the queue
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app3MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }

    // Check that App4 received all expected values
    for (uint8_t idx = 0; idx < 18; idx++)
    {
        auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app4_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }
    // Check that App4 has no samples left in the queue
    {
        auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckFreeSampleCount{app4MaxSampleCount});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, FREE_SAMPLE_COUNT_CORRECT);
    }

    // Call Apps to reset there proxies
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App3);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App4);
}
/// @page BT_Slow_Event_Receivers_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: No samples are sent out if no event subscriber has a free slot**
///
/// **Test Steps**
///     1. App1 sends as many samples as the value of the highest maxSampleCount
///     2. No samples are restituted, App1 tries to send more samples
///     3. One sample is restituted
///     4. App1 sends another sample
///     5. No samples are restituted, App1 tries to send more samples
///
/// **Expected Result:**
///     1. Sending samples is successful as at least one subscriber has a free slot
///     2. Sending samples fails as no subscriber has free slots
///     3. Restituting one sample is successful
///     4. Sending another sample is successful as one slot has become free
///     5. Sending one more sample fails as no slots are available
/// @endverbatim
TEST_F(BT_Slow_Event_Receivers, Event_NoFreeSlots)
{
    TestUint8NotificationSkeleton uint8NotificationSkeleton(app1Uint8NotificationInstance);
    uint8NotificationSkeleton.OfferService();

    const uint8_t app2MaxSampleCount{9};
    const uint8_t app3MaxSampleCount{8};
    const uint8_t app4MaxSampleCount{6};
    const uint8_t app5MaxSampleCount{5};
    const uint8_t app6MaxSampleCount{2};
    const uint8_t app7MaxSampleCount{1};

    auto app2FoundProxy = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app2MaxSampleCount}, timeout_);
    ASSERT_EQ(app2FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    auto app3FoundProxy = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app3MaxSampleCount}, timeout_);
    ASSERT_EQ(app3FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    auto app4FoundProxy = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app4MaxSampleCount}, timeout_);
    ASSERT_EQ(app4FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    auto app5FoundProxy = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app5MaxSampleCount}, timeout_);
    ASSERT_EQ(app5FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    auto app6FoundProxy = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app6MaxSampleCount}, timeout_);
    ASSERT_EQ(app6FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    auto app7FoundProxy = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{app7MaxSampleCount}, timeout_);
    ASSERT_EQ(app7FoundProxy.get<TestControllerMsgs::MsgReply>().errorCode, GET_PROXY_SUCCESSFUL);

    // Set data sequence to be sent throughout the test from App1
    std::array<uint8_t, 14> app1_data{1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14};

    // Expected data sequence received from receiving Apps 2->7
    uint8_t app2_Expected_data[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    uint8_t app3_Expected_data[9] = {1, 2, 3, 4, 5, 6, 7, 8, 13};
    uint8_t app4_Expected_data[6] = {1, 2, 3, 4, 5, 6};
    uint8_t app5_Expected_data[6] = {1, 2, 3, 4, 5, 13};
    uint8_t app6_Expected_data[2] = {1, 2};
    uint8_t app7_Expected_data[1] = {1};

    const uint8_t highestMaxSampleCount{9};
    // Sending the first 9 samples, it is equal to the highest maxSampleCount value
    for (uint8_t idx = 0; idx < highestMaxSampleCount; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
        EXPECT_TRUE(result.HasValue());
    }

    const uint8_t countHigherThanMaxSampleCount{12};
    // Sending more sample fails, as no subscriber has free slots available
    for (uint8_t idx = highestMaxSampleCount; idx < countHigherThanMaxSampleCount; idx++)
    {
        auto result = uint8NotificationSkeleton.testUint8.Send(app1_data[idx]);
        EXPECT_FALSE(result.HasValue());
        EXPECT_TRUE(result.CheckError(ara::com::ComErrc::kCommunicationStackError));
    }

    // Restitute one sample to free a slot
    auto result2 = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    EXPECT_EQ(result2.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    auto result3 = controllerApp1App5->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
    EXPECT_EQ(result3.get<TestControllerMsgs::MsgReply>().errorCode, 1);

    // Exactly one more sample can be send, as one free slot is available
    auto result4 = uint8NotificationSkeleton.testUint8.Send(app1_data[12]);
    EXPECT_TRUE(result4.HasValue());

    auto result5 = uint8NotificationSkeleton.testUint8.Send(app1_data[13]);
    EXPECT_FALSE(result5.HasValue());
    EXPECT_TRUE(result5.CheckError(ara::com::ComErrc::kCommunicationStackError));

    // App2 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app2MaxSampleCount; idx++)
    {
        auto res = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App3 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app3MaxSampleCount; idx++)
    {
        auto res = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App4 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app4MaxSampleCount; idx++)
    {
        auto res = controllerApp1App4->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App5 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app5MaxSampleCount; idx++)
    {
        auto res = controllerApp1App5->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App6 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app6MaxSampleCount; idx++)
    {
        auto res = controllerApp1App6->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // App7 restitutes all samples in queue
    for (uint8_t idx = 0; idx < app7MaxSampleCount; idx++)
    {
        auto res = controllerApp1App7->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::PollSamples{});
        EXPECT_EQ(res.get<TestControllerMsgs::MsgReply>().errorCode, 1);
    }

    // Check that App2 received all expected values
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        auto result = controllerApp1App2->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app2_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }

    // Check that App3 received all expected values
    for (uint8_t idx = 0; idx < 9; idx++)
    {
        auto result = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app3_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }

    // Check that App4 received all expected values
    for (uint8_t idx = 0; idx < 6; idx++)
    {
        auto result = controllerApp1App4->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app4_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }

    // Check that App5 received all expected values
    for (uint8_t idx = 0; idx < 6; idx++)
    {
        auto result = controllerApp1App5->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app5_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }

    // Check that App6 received all expected values
    for (uint8_t idx = 0; idx < 2; idx++)
    {
        auto result = controllerApp1App6->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::CheckValue{app6_Expected_data[idx], idx});
        EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);
    }

    // Check that App7 received all expected values
    auto result = controllerApp1App7->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CheckValue{app7_Expected_data[0], 0});
    EXPECT_EQ(result.get<TestControllerMsgs::MsgReply>().errorCode, EVENT_VALUE_CORRECT);

    // Call Apps to reset there proxies
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App3);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App4);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App5);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App6);
    sendControlMsgAndCheckResponse(TestControllerMsgs::ResetProxy{}, controllerApp1App7);
}
} // namespace events

} // namespace bt_slow_event_receivers
} // namespace binarytests
} // namespace tests
