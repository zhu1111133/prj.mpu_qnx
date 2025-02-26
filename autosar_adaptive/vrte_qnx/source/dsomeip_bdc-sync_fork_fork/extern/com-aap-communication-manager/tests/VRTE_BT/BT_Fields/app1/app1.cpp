//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "com/testing/bt/field/notification/ifieldtestdefault_proxy.h"
#include "com/testing/bt/field/notification/ifieldtestemptystruct_proxy.h"
#include "com/testing/bt/field/notification/ifieldtestpoll_skeleton.h"
#include "com/testing/bt/field/notification/ifieldtestsinglethread_skeleton.h"
#include "utils_new.h"

#include <gtest/gtest.h>
#include <memory>

#define APP_NAME "/app1"

using namespace com::testing::proxy;
using namespace com::testing::bt::field::notification::proxy;
using namespace com::testing::bt::field::notification::skeleton;

namespace tests
{
namespace binarytests
{
namespace bt_fields
{
namespace
{
/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

/*
 * Services under Test.
 */
std::unique_ptr<IFieldTestDefaultProxy> fieldTestProxy;
std::unique_ptr<IFieldTestPollSkeleton> fieldTestSkeletonPoll;
std::unique_ptr<IFieldTestSingleThreadSkeleton> fieldTestSkeletonSingleThread;

constexpr size_t nrOfExpectedEvents = 10;
pipc::utils::Semaphore sem{0, false};
constexpr std::chrono::seconds timeout{100};
} // namespace

/// @brief Binary tests for COM Fields.
/// @page BT_Fields
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Fields
///     :id: TS_BT_Fields
///     :status: accepted
///     :tests: SWS_CM_EXT_00119_1, SWS_CM_EXT_00120, SWS_CM_EXT_00316, SWS_CM_EXT_10306_1, SWS_CM_EXT_10307_1,
///             SWS_CM_ARA_EXT_00104, SWS_CM_EXT_00105, SWS_CM_EXT_10325_1, SWS_CM_EXT_10327_1, SWS_CM_EXT_10328_1,
///             SWS_CM_EXT_10335_1, SWS_CM_EXT_10338_1, SWS_CM_EXT_10339_1, SWS_CM_EXT_10340_1, SWS_CM_EXT_10415_1,
///             SWS_CM_EXT_10446 ,SWS_CM_EXT_10600, PRS_SOMEIP_00183, SC_COM_ARA_COM, SC_COM_BINDING_PIPC,
///             SC_COM_PIPC, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that the COM Fields APIs are working properly.
///
///         **Test Design**
///             Test that the Field skeleton invokes the registered handlers as required. Also that a proxy can
///             Set()/Get() Fields and receives the required notifications and futures. Each test is executed with
///             difference method processing modes. In addition, this test checks the concurrent usage of fields.
///             In addition it uses different @size annotations as event configuration to check that samples are
///             allocated without errors or exceptions.
///
///         .. doxygenpage:: BT_Fields_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_Fields : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        /* Initialization of the Test. */
        ara::Runtime::GetInstance(APP_NAME);
        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerProxy == nullptr)
        {
            std::cerr << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }

        /* START Init the fieldTestProxy. */
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        fieldTestProxy = GetProxy<IFieldTestDefaultProxy>(fieldTest_1_Instance);
        if (fieldTestProxy == nullptr)
        {
            std::cerr << "Could not find the service under test." << std::endl;
            std::abort();
        }
        /* END Init the fieldTestProxy. */

        /* START Init the polled skeleton under test. */
        fieldTestSkeletonPoll = std::make_unique<IFieldTestPollSkeleton>(fieldTest_2_Instance,
                                                                         ara::com::MethodCallProcessingMode::kPoll);
        // Registration of the Field SetHandler. Will be set to another handler is necessary in a test.
        fieldTestSkeletonPoll->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
            ara::core::Promise<TestFieldData> promise;
            promise.set_value(dataToBeSet);
            sem.post();
            return promise.get_future();
        });
        fieldTestSkeletonPoll->FieldTest.Update({});
        fieldTestSkeletonPoll->OfferService();

        auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::FindAndSubscribe{SERVICETYPE::POLLING});
        if (result.get<TestControllerMsgs::MsgReply>().errorCode != 0)
        {
            std::cerr << "Could not offer the service under test successfully." << std::endl;
            std::abort();
        }
        // app3 should receive an update
        result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::WaitForNotification{SERVICETYPE::POLLING, 1});
        ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
            << "App3 did not receive awaited notifications.";
        /* END Init the Polled skeleton under test. */

        /* START Init the SingleThreaded skeleton under test. */
        fieldTestSkeletonSingleThread
            = std::make_unique<IFieldTestSingleThreadSkeleton>(fieldTest_3_Instance,
                                                               ara::com::MethodCallProcessingMode::kEventSingleThread);
        // Registration of the Field SetHandler. Will be set to another handler is necessary in a test.
        fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
            ara::core::Promise<TestFieldData> promise;
            promise.set_value(dataToBeSet);
            sem.post();
            return promise.get_future();
        });
        fieldTestSkeletonSingleThread->FieldTest.Update({});
        fieldTestSkeletonSingleThread->OfferService();
        result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::FindAndSubscribe{SERVICETYPE::SINGLETHREAD});
        if (result.get<TestControllerMsgs::MsgReply>().errorCode != 0)
        {
            std::cerr << "Could not offer the service under test successfully." << std::endl;
            std::abort();
        }
        // app3 should receive an update
        result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
        ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
            << "App3 did not receive awaited notifications.";
        /* END Init the SingleThreaded skeleton under test. */
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
        fieldTestProxy.reset();
        fieldTestSkeletonPoll.reset();
        fieldTestSkeletonSingleThread.reset();
    }

    void SetUp()
    {
        // make sure the semaphores are all reset
        auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::ResetNotificationSemaphores{});
        ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
            << "App3 could not reset the semaphores.";
    }
};
} // namespace fixture

using fixture::BT_Fields;

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field notification test triggered right after Subscription**
///
/// **Test Steps**
///     #. App1 unsubscribes and request the initialization of Field (This should not have any effect as the field was
///        not subscribed before).
///     #. App1 subscribes and waits for the reception of the initial notification.
///     #. App1 calls Set().
///     #. App1 Unsubscribes and subscribes again. Afterwards it checks the notification.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
///
/// **Important Remark:**
///     #. This test has to be the very first test in BT_Fields because it tests the notification sent after the Field
///        subscription. The subscription is used by the following tests.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00120, SWS_CM_EXT_00316]}
/// @}
namespace notification
{
TEST_F(BT_Fields, NotificationUponSubscription)
{
    std::vector<TestFieldData> samples;
    // Unsubscribe from the Field.
    fieldTestProxy->FieldTest.Unsubscribe();
    ASSERT_EQ(fieldTestProxy->FieldTest.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    // Set Reception Handler.
    fieldTestProxy->FieldTest.SetReceiveHandler([&]() {
        fieldTestProxy->FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
            samples.emplace_back(std::move(*sample));
            sem.post();
        });
    });

    // Call App3 to initialize the field with init_value.
    TestControllerMsg responseMsg = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::InitializeField{});
    EXPECT_EQ(responseMsg.index(), TestControllerMsgs::kMsgReply);

    // Subscribe to Field.
    fieldTestProxy->FieldTest.Subscribe(nrOfExpectedEvents);
    ASSERT_TRUE(WaitForEventSubscription(fieldTestProxy->FieldTest));

    // Wait for initial notification.
    ASSERT_TRUE(sem.waitFor(timeout)) << "The expected Notification after Subscription did not appear.";

    ASSERT_TRUE(samples.size() == 1) << "We expect exactly one sample.";
    ASSERT_EQ(samples.back().Data.size(), NUMBER_OF_ELEMENTS_TEST4);
    for (size_t i = 0; i < samples[0].Data.size(); i++)
    {
        // This data is set in the TestControllerSkeletonImplementation.
        EXPECT_EQ(samples[0].Data[i], TESTDATA_TEST4_1);
    }
    samples.clear();

    // change value via Set(), the future is not relevant.
    TestFieldData testFieldData;
    testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST4, TESTDATA_TEST4_2);
    fieldTestProxy->FieldTest.Set(testFieldData);

    ASSERT_TRUE(sem.waitFor(timeout)) << "The expected Notification after Set() did not appear.";
    ASSERT_TRUE(samples.size() == 1) << "We expect exactly one sample.";
    samples.clear();

    // Unsubscribe and Subscribe again.
    fieldTestProxy->FieldTest.Unsubscribe();
    ASSERT_EQ(fieldTestProxy->FieldTest.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    fieldTestProxy->FieldTest.Subscribe(nrOfExpectedEvents);
    ASSERT_TRUE(WaitForEventSubscription(fieldTestProxy->FieldTest));

    ASSERT_TRUE(sem.waitFor(timeout)) << "The expected Notification after Subscription did not appear.";
    ASSERT_TRUE(samples.size() == 1);
    ASSERT_TRUE(compareContainers(samples.back().Data, testFieldData.Data))
        << "The received sample does not correspond to the Set() value.";

    fieldTestProxy->FieldTest.UnsetReceiveHandler();
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive Update() notifications by Proxy**
///
/// **Test Steps**
///     #. App1 sets a ReceiveHandler for the subscribed Field.
///     #. App1 calls to Update the subscribed Field.
///     #. App3 sends notification by calling Update()
///     #. App1 waits to receive the events via the set ReceiveHandler and checks received data.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10328_1, PRS_SOMEIP_00183]}
/// @}

TEST_F(BT_Fields, ReceptionOfNotificationAfterUpdate)
{
    std::vector<TestFieldData> samples;

    fieldTestProxy->FieldTest.SetReceiveHandler([&]() {
        fieldTestProxy->FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
            samples.emplace_back(std::move(*sample));
            if (samples.size() >= nrOfExpectedEvents)
            {
                sem.post();
            }
        });
    });

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::CallUpdateForField{nrOfExpectedEvents});

    // Reception Barrier.
    ASSERT_TRUE(sem.waitFor(timeout));

    ASSERT_EQ(samples.size(), nrOfExpectedEvents);

    for (const auto& sample : samples)
    {
        ASSERT_EQ(sample.Data.size(), NUMBER_OF_ELEMENTS_TEST2);
        // Data[0] and Data[1] is data which is used in the UpdateAndSetHandlerNotificationAtTheSameTime test.
        for (size_t i = 2; i < sample.Data.size(); i++)
        {
            // This data is set in the TestControllerSkeletonImplementation.
            EXPECT_EQ(sample.Data[i], TESTDATA_TEST2);
        }
    }

    fieldTestProxy->FieldTest.UnsetReceiveHandler();
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Update a Field and notify a Proxy using Skeleton Polling execution policy**
///
/// **Test Steps**
///     #. App1 Update() the Field.
///     #. App1 sends notification after poll.
///     #. App3 waits to receive the event.
///
/// **Expected Result:**
///     #. App3 received the expected notification.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00105, SWS_CM_EXT_10307_1]}
/// @}

TEST_F(BT_Fields, ProvideNotificationAfterUpdatePoll)
{
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 123);

    // Registration of the Field SetHandler.
    fieldTestSkeletonPoll->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    pipc::utils::Semaphore sem{0, false};
    std::thread thread1([&]() {
        // Its a while loop whereas the test just awaits 1 notification, because of robustness reasons in the linux pipeline.
        while (!sem.waitFor(100ms))
        {
            fieldTestSkeletonPoll->FieldTest.Update(testFieldData);
            fieldTestSkeletonPoll->ProcessNextMethodCall();
        }
    });

    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::POLLING, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "The awaited Notification was not received by App3.";

    // Thread barrier.
    sem.post();
    thread1.join();
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Update a Field and notify a Proxy using Skeleton SingleThreaded execution policy**
///
/// **Test Steps**
///     #. App1 Update() the Field.
///     #. App1 sends notification.
///     #. App3 waits to receive the event.
///
/// **Expected Result:**
///     #. App3 received the expected notification.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00105, SWS_CM_EXT_10306_1]}
/// @}
TEST_F(BT_Fields, ProvideNotificationAfterUpdateSingleThread)
{
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 123);

    // Registration of the Field SetHandler.
    fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    // Command App3 to wait for the notification invoked by the Field.Update().
    auto barrier = std::async(std::launch::async,
                              [&]() { fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData); });
    auto result  = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited notifications.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that after StopOfferService, Update() returns an error and nothing is sent.**
///
/// **Test Steps**
///     #. App1 update the field and sends a notification
///     #. App3 waits for notification
///     #. App1 stop offering service
///     #. App3 does not receive a notification
///     #. App1 update the field and does not sent a notification
///     #. App3 does not receive a notification
///     #. App1 offers service and sends a notification
///     #. App3 waits for notification
///     #. App1 update the field and sends a notification
///     #. App3 waits for notification
///
/// **Expected Result:**
///     #. App3 does not receive a notification when App1 updates field, after the service has stopped been offered.
///     #. The method Update() return the error kServiceNotOffered, after the service  has stopped been offered.
///
/// **Note:**
///     Test is currently disabled due to sporadic failure originating from SOMEIP library.
///
/// @endverbatim
/// @}
//@{[SWS_CM_EXT_00119_1]}
TEST_F(BT_Fields, UpdateAfterStopOfferServiceSingleThread)
{
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 123);

    // Registration of the Field SetHandler.
    fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    // Call Update
    auto barrier = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        EXPECT_TRUE(resultUpdate.HasValue());
    });
    auto result  = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive awaited notifications.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);

    // Stop offering
    fieldTestSkeletonSingleThread->StopOfferService();

    // Wait for other side to switch to state subscription pending
    result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForSubscriptionState{SERVICETYPE::SINGLETHREAD,
                                                     10,
                                                     ara::com::SubscriptionState::kSubscriptionPending});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not switch to subscription pending.";
    result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ExpectNoNotification{SERVICETYPE::SINGLETHREAD, 3});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did receive a notification although it should not have.";

    // Call Update()
    auto barrier2 = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        ASSERT_FALSE(resultUpdate.HasValue());
        EXPECT_EQ(resultUpdate.Error(), ara::com::ComErrc::kServiceNotOffered);
    });

    result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ExpectNoNotification{SERVICETYPE::SINGLETHREAD, 3});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did receive a notification although it should not have!";

    // This barrier should never wait.
    EXPECT_TRUE(barrier2.wait_for(timeout) == std::future_status::ready);

    // Start offering
    fieldTestSkeletonSingleThread->OfferService();
    // Wait for other side to switch to state subscribed
    result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForSubscriptionState{SERVICETYPE::SINGLETHREAD,
                                                     10,
                                                     ara::com::SubscriptionState::kSubscribed});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not switch to subscription pending.";

    result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive start offer notifications.";

    auto barrier3 = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        EXPECT_TRUE(resultUpdate.HasValue());
    });
    result        = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive awaited notifications.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier3.wait_for(timeout) == std::future_status::ready);

    auto barrier4 = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        EXPECT_TRUE(resultUpdate.HasValue());
    });
    result        = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::WaitForNotification{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive awaited notifications.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier4.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that nothing is sent when Update() which tries to send too big data returns kCommunicationStackError.**
///
/// **Test Steps**
///     #. App1 update the field with size of data too big and does not sent a notification.
///     #. App3 does not receive a notification.
///
/// **Expected Result:**
///     #. The method Update() return the error kCommunicationStackError, after communication framework reports an error.
///
/// @endverbatim
/// @}
//@{[SWS_CM_EXT_00119_1]}
TEST_F(BT_Fields, Update_CommunicationStackError)
{
    TestFieldData testFieldData;
    testFieldData.Data.resize(8192, 123);

    auto barrier = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        ASSERT_FALSE(resultUpdate.HasValue());
        EXPECT_EQ(resultUpdate.Error(), ara::com::ComErrc::kCommunicationStackError);
    });
    auto result  = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ExpectNoNotification{SERVICETYPE::SINGLETHREAD, 3});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did receive a notification although it should not have!";

    // This barrier should never wait.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that Update() updates internal value in case of no call of RegisterGetHandler.**
///
/// **Test Steps**
///     #. App1 update the field
///     #. App3 get the value
///     #. App1 update the field to a different value
///     #. App3 get the value and check that the value is updated to the second one
///
/// **Expected Result:**
///     #. The method Update() updates internal value which the client gets.
///
/// @endverbatim
/// @}
//@{[SWS_CM_EXT_00119_1]}
TEST_F(BT_Fields, Update_CheckValueDefaultGetter)
{
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 123);

    auto barrier = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        ASSERT_TRUE(resultUpdate.HasValue());
    });
    auto result  = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldGet{SERVICETYPE::SINGLETHREAD, nrOfExpectedEvents});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 1)
        << "App3 did not receive all awaited messages.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);

    testFieldData.Data.clear();
    testFieldData.Data.resize(10, 321);

    auto barrier2 = std::async(std::launch::async, [&]() {
        auto resultUpdate = fieldTestSkeletonSingleThread->FieldTest.Update(testFieldData);
        ASSERT_TRUE(resultUpdate.HasValue());
    });
    auto result2  = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldGet{SERVICETYPE::SINGLETHREAD, nrOfExpectedEvents});
    ASSERT_TRUE(result2.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // This barrier should never wait.
    EXPECT_TRUE(barrier2.wait_for(timeout) == std::future_status::ready);
}

} // namespace notification

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call Field Set() by Proxy**
///
///     SWS_CM_EXT_10291_1: This is tested implicitly, as subscription to the specific Field means
///                   the entries mentioned in the requirement, match the entries from the publisher.
///     SWS_CM_EXT_10325_1: This is tested implicitly, as subscription to the specific Field is successful,
///                   and the Field Event's data received matches the published data.
///     SWS_CM_EXT_10335_1: This is tested implicitly, as the Proxy Field's Set() method is called, which invokes
///                   the Skeleton Field's SetHandler, and its return value is set in the Proxy's future.
///     SWS_CM_EXT_10340_1: This is tested implicitly, as the Proxy Field's Set() method is called, which invokes
///                   the Skeleton Field's SetHandler, and its return value is set in the Proxy's future.
///
/// **Test Steps**
///     #. App1 calls the Field.Set() repeatingly.
///     #. App2 sets the Field and returns the future.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10325_1, SWS_CM_EXT_10327_1, SWS_CM_EXT_10335_1, SWS_CM_EXT_10340_1, SWS_CM_EXT_10415_1]}
/// @}
namespace setter
{
TEST_F(BT_Fields, CallSetSequentially)
{
    std::vector<TestFieldData> samples;
    std::vector<TestFieldData> testData;

    // Construct test data.
    for (uint16_t count = 0; count < nrOfExpectedEvents; count++)
    {
        TestFieldData testFieldData;
        testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST1, TESTDATA_TEST1);
        testFieldData.Data[0] = 1;
        testFieldData.Data[1] = count;
        testData.emplace_back(testFieldData);
    }

    // Set the reception handler.
    fieldTestProxy->FieldTest.SetReceiveHandler([&]() {
        fieldTestProxy->FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
            samples.emplace_back(std::move(*sample));
            if (samples.size() >= nrOfExpectedEvents)
            {
                sem.post();
            }
        });
    });

    // Call fieldTest.Set() and check whether the future is returned correctly and the notification of Update is received.
    for (size_t count = 0; count < nrOfExpectedEvents; count++)
    {
        auto future = fieldTestProxy->FieldTest.Set(testData[count]);
        ASSERT_EQ(future.wait_for(timeout), ara::core::future_status::kReady);
        auto output_data = future.get();
        EXPECT_TRUE(compareContainers(output_data.Data, testData[count].Data));
    }

    // Reception Barrier.
    ASSERT_TRUE(sem.waitFor(timeout));

    // Check that the event data of the setter notification are equal to the futures.
    ASSERT_EQ(samples.size(), nrOfExpectedEvents);
    for (uint16_t count = 0; count < nrOfExpectedEvents; count++)
    {
        ASSERT_EQ(samples[count].Data.size(), NUMBER_OF_ELEMENTS_TEST1);
        EXPECT_TRUE(compareContainers(samples[count].Data, testData[count].Data));
    }

    fieldTestProxy->FieldTest.UnsetReceiveHandler();
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call Field Set() in parallel by Proxy**
///
/// **Test Steps**
///     #. App1 calls Set() concurrently.
///     #. App3 returns the Set() Value as future.
///     #. App1 checks expected future and notification samples.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
/// @endverbatim
/// @}
TEST_F(BT_Fields, CallSetterConcurrently)
{
    std::vector<TestFieldData> samples;
    std::vector<TestFieldData> testData;
    // Set to 5 because of the current PIPC Limit PIPC_MAX_CONCURRENT_CLIENT_REQUESTS für parallel method executions.
    // The max samples count of the subscription is 10. As we have to expect to get all futures and notifications at once
    // without moving any sample out of the queues, an overflow can be just prevented by having 5 Setter calls at most.
    const size_t nrOfSetterCalls = 5;

    // Creation of Testdata.
    for (uint16_t cnt = 0; cnt < nrOfSetterCalls; cnt++)
    {
        TestFieldData testFieldData;
        testFieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST3, TESTDATA_TEST3);
        testFieldData.Data[0] = cnt;
        testData.push_back(testFieldData);
    }
    std::vector<ara::core::Future<TestFieldData>> futures(nrOfSetterCalls);
    std::vector<TestFieldData> returnedData;

    // Set reception Handler.
    fieldTestProxy->FieldTest.SetReceiveHandler([&]() {
        fieldTestProxy->FieldTest.GetNewSamples([&](ara::com::SamplePtr<TestFieldData> sample) {
            // Because we do not expect more samples than MAX_SAMPLE_COUNT we could move the SamplePtr instead of
            // copying the SamplePtr Data.
            // TODO: change the Nr of Expected Setter Calls higher than MAX_SAMPLE_COUNT in another test.
            samples.emplace_back(std::move(*sample));
            if (samples.size() >= nrOfSetterCalls)
            {
                sem.post();
            }
        });
    });

    // With C++17 execution header std::execution::par_unseq pure parallel execution could be enforced.
    // Ss this is a sequential execution, no further protection is necessary.
    std::for_each(std::begin(futures), std::end(futures), [&](ara::core::Future<TestFieldData>& f) {
        f = fieldTestProxy->FieldTest.Set(std::move(testData.back()));
        testData.pop_back();
    });

    std::for_each(std::begin(futures), std::end(futures), [&](ara::core::Future<TestFieldData>& f) {
        EXPECT_EQ(f.wait_for(timeout), ara::core::future_status::kReady);
        returnedData.emplace_back(f.get());
    });

    // Reception Barrier.
    ASSERT_TRUE(sem.waitFor(timeout));

    // Check Test Result.
    // It is allowed that futures are received in random order. Thus the cnt checks are not possible.
    ASSERT_EQ(samples.size(), nrOfSetterCalls);

    fieldTestProxy->FieldTest.UnsetReceiveHandler();
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide a Field Setter for a Proxy using Skeleton Polling execution policy**
///
/// **Test Steps**
///     #. App1 registers a Set Handler for the provided Field.
///     #. App1 offers the Service.
///     #. App3 calls subscribe and Set().
///     #. App1 polls periodically and returns the parameter of the Set-Handler.
///
/// **Expected Result:**
///     #. The Set Handler is invoked and App3 receives the corresponding future.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10307_1, SWS_CM_EXT_10339_1, SWS_CM_EXT_10415_1]}
/// @}
TEST_F(BT_Fields, ProvideFieldSetPoll)
{
    // Registration of the Field SetHandler.
    fieldTestSkeletonPoll->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        sem.post();
        return promise.get_future();
    });

    // Periodically call ProcessNextMethodCall as long as the Set Handler is not called.
    // Due to robustness of the test, this test does not count the samples.
    auto barrier = std::async(std::launch::async, [&]() {
        while (!sem.waitFor(100ms))
        {
            fieldTestSkeletonPoll->ProcessNextMethodCall();
        }
    });

    // Command App3 to call Field.Set() and check whether the commands future indicates that the Set future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldSet{SERVICETYPE::POLLING, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide Field Setter where a Proxy calls the Setter concurrently**
///
/// **Test Steps**
///     #. App3 calls Set() concurrently.
///     #. App1 returns the Set() Values as future after Poll.
///     #. App1 checks expected future and notification samples.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10307_1, SWS_CM_EXT_10339_1, SWS_CM_EXT_10340_1]}
/// @}
TEST_F(BT_Fields, ProvideSetterConcurrentlyPoll)
{
    std::vector<TestFieldData> samples;
    // Registration of the Field SetHandler.
    fieldTestSkeletonPoll->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        samples.emplace_back(std::move(dataToBeSet));
        if (samples.size() >= nrOfExpectedEvents)
        {
            sem.post();
        }
        return promise.get_future();
    });

    // Periodically call ProcessNextMethodCall as long as the Set Handler is not called.
    auto barrier = std::async(std::launch::async, [&]() {
        while (!sem.waitFor(100ms))
        {
            fieldTestSkeletonPoll->ProcessNextMethodCall();
        }
    });

    // Command App3 to call Field.Set() and check whether the commands future indicates that the Set future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldSet{SERVICETYPE::POLLING, nrOfExpectedEvents});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // Thread barrier.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide a Field Setter for a Proxy using Skeleton SingleThreaded execution policy**
///
/// **Test Steps**
///     #. App1 registers a Set Handler for the provided Field.
///     #. App1 offers the Service.
///     #. App3 calls subscribe and Set().
///     #. App1 invokes the register Set Handler.
///
/// **Expected Result:**
///     #. The Set Handler is invoked and App3 receives the corresponding future.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10306_1, SWS_CM_EXT_10338_1, SWS_CM_EXT_10415_1]}
/// @}
TEST_F(BT_Fields, ProvideFieldSetSingleThread)
{
    // Registration of the Field SetHandler.
    fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    // Command App3 to call Field.Set() and check whether the commands future indicates that the Set future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldSet{SERVICETYPE::SINGLETHREAD, 1});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide Field Setter where a Proxy calls the Setter concurrently**
///
/// **Test Steps**
///     #. App3 calls Set() concurrently.
///     #. App1 returns the Set() Values as future.
///     #. App1 checks expected future and notification samples.
///
/// **Expected Result:**
///     #. All received data of App1 is correct.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10306_1, SWS_CM_EXT_10338_1]}
/// @}
TEST_F(BT_Fields, ProvideSetterConcurrentlySingleThread)
{
    std::vector<TestFieldData> samples;
    // Registration of the Field SetHandler.
    fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        samples.emplace_back(std::move(dataToBeSet));
        if (samples.size() >= nrOfExpectedEvents)
        {
            sem.post();
        }
        return promise.get_future();
    });

    // Command App3 to call Field.Set() and check whether the commands future indicates that the Set future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldSet{SERVICETYPE::SINGLETHREAD, nrOfExpectedEvents});
    EXPECT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // If the Semaphore times out, not all Set Handler calls are received. Than App3 should have reported an error already.
    EXPECT_TRUE(sem.waitFor(timeout)) << "Not all expected SetHandler() calls received just " << samples.size()
                                      << " of " << nrOfExpectedEvents;
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register an empty function as setter**
///
/// **Test Steps**
///     #. App1 calls RegisterSetHandler with an empty function.
///
/// **Expected Result:**
///     #. The function call returned a CommunicationStackError.
/// @endverbatim
/// @}
TEST_F(BT_Fields, EmptySetter)
{
    // Registration of the Field Set--Handler.
    auto result = fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler({});
    EXPECT_TRUE(!result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Destroying Promise instance by ServiceProxy destructor**
///
/// **Test Steps**
///     #. App1 calls the Set method, which returns a Future.
///     #. App1 destructs the ServiceProxy before App3 returns the response of the Set method.
///     #. App1 verifies the result of the Future.
///     #. App3 returns the response of the Set method.
///     #. App1 creates a new proxy.
///     #. App1 calls the Set method of App3.
///
/// **Expected Result:**
///     #. After calling the Set method, the state of the Future is not ready.
///     #. After destructing the proxy, the state of the Future becomes ready.
///     #. The result of the Future has a domain of ara::core::FutureErrorDomain and a value of broken_promise.
///     #. After creating a new proxy, the Set method works correctly.
/// @endverbatim
/// @ID{[SWS_CM_10446]}
/// @}
TEST_F(BT_Fields, FieldProxyDestruct)
{
    TestFieldData fieldData;
    fieldData.Data.resize(NUMBER_OF_ELEMENTS_TEST1, TESTDATA_TEST1);
    fieldData.Data[0] = 1;

    // Make App3 delay the sending of the response.
    TestControllerMsg responseMsgPromise = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ResponseDelay{true});
    ASSERT_EQ(responseMsgPromise.index(), TestControllerMsgs::kMsgReply);

    // Try to set values.
    auto fieldFuture = fieldTestProxy->FieldTest.Set(fieldData);
    ASSERT_FALSE(fieldFuture.is_ready());

    // Destructs the ServiceProxy.
    fieldTestProxy.reset();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Verify the result of the Future.
    ara::core::ErrorCode result = fieldFuture.GetResult().Error();
    ASSERT_EQ(result, ara::core::future_errc::broken_promise);
    ASSERT_EQ(ara::core::FutureErrorDomain().Id(), result.Domain().Id());

    // Make App3 send the response.
    responseMsgPromise = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ResponseDelay{false});
    ASSERT_EQ(responseMsgPromise.index(), TestControllerMsgs::kMsgReply);

    // Init the fieldTestProxy.
    fieldTestProxy = GetProxy<IFieldTestDefaultProxy>(fieldTest_1_Instance);
    ASSERT_FALSE(fieldTestProxy == nullptr);

    // Try to set values.
    fieldFuture = fieldTestProxy->FieldTest.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    auto output_data = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(compareContainers(output_data.Data, fieldData.Data));
}
} // namespace setter

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide a Field Getter for a Proxy**
///
///     SWS_CM_EXT_10335_1: This is tested implicitly, as the Proxy Field's Get() method is called, which invokes
///                   the Skeleton Field's GetHandler, and its return value is set in the Proxy's future.
///     SWS_CM_EXT_10340_1: This is tested implicitly, as the Proxy Field's Get() method is called, which invokes
///                   the Skeleton Field's GetHandler, and its return value is set in the Proxy's future.
///
/// **Test Steps**
///     #. App3 calls Get() concurrently.
///     #. App1 returns the Get() Value as future after Poll.
///     #. App3 checks expected future.
///
/// **Expected Result:**
///     #. All received data of App3 is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_10307_1, SWS_CM_EXT_10339_1, SWS_CM_EXT_10340_1, SWS_CM_EXT_10335_1]}
/// @}
namespace getter
{
TEST_F(BT_Fields, ProvideGetterPoll)
{
    // create test data.
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 321);

    size_t counter = 0;

    // Registration of the Field Set- and Get-Handler.
    fieldTestSkeletonPoll->FieldTest.RegisterGetHandler([&]() {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(testFieldData);
        counter++;
        if (counter >= nrOfExpectedEvents)
        {
            sem.post();
        }
        return promise.get_future();
    });
    fieldTestSkeletonPoll->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    // Periodically call ProcessNextMethodCall as long as the Set Handler is not called.
    auto barrier = std::async(std::launch::async, [&]() {
        while (!sem.waitFor(100ms))
        {
            fieldTestSkeletonPoll->ProcessNextMethodCall();
        }
    });

    // Command App3 to call Field.Get() and check whether the commands future indicates that the Get future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldGet{SERVICETYPE::POLLING, nrOfExpectedEvents});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // Thread Barrier.
    EXPECT_TRUE(barrier.wait_for(timeout) == std::future_status::ready);
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Provide a Field Getter for a Proxy**
///
/// **Test Steps**
///     #. App3 calls Get() concurrently.
///     #. App1 returns the Get() Value as future.
///     #. App3 checks expected future.
///
/// **Expected Result:**
///     #. All received data of App3 is as expected.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10306_1, SWS_CM_EXT_10338_1]}
/// @}
TEST_F(BT_Fields, ProvideGetterSingleThread)
{
    // create test data.
    TestFieldData testFieldData;
    testFieldData.Data.resize(10, 321);

    size_t counter = 0;

    // Registration of the Field Set- and Get-Handler.
    fieldTestSkeletonSingleThread->FieldTest.RegisterGetHandler([&]() {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(testFieldData);
        counter++;
        if (counter >= nrOfExpectedEvents)
        {
            sem.post();
        }
        return promise.get_future();
    });
    fieldTestSkeletonSingleThread->FieldTest.RegisterSetHandler([&](const TestFieldData& dataToBeSet) {
        ara::core::Promise<TestFieldData> promise;
        promise.set_value(dataToBeSet);
        return promise.get_future();
    });

    // Command App3 to call Field.Get() and check whether the commands future indicates that the Get future is received by App3.
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::CallFieldGet{SERVICETYPE::SINGLETHREAD, nrOfExpectedEvents});
    ASSERT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // If the Semaphore times out, not all Get Handler calls are received. Than App3 should have reported an error already.
    EXPECT_TRUE(sem.waitFor(timeout)) << "Not all expected GetHandler() calls received just " << counter << " of "
                                      << nrOfExpectedEvents;
}

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register an empty function as getter**
///
/// **Test Steps**
///     #. App1 calls RegisterGetHandler with an empty function.
///
/// **Expected Result:**
///     #. The function call returned a CommunicationStackError.
/// @endverbatim
/// @}
TEST_F(BT_Fields, EmptyGetter)
{
    // Registration of the Field Get-Handler.
    auto result = fieldTestSkeletonSingleThread->FieldTest.RegisterGetHandler({});
    EXPECT_TRUE(!result.HasValue());
    EXPECT_EQ(result.Error(), ara::com::ComErrc::kCommunicationStackError);
}
} // namespace getter

/// @page BT_Fields_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over SOME/IP, the Field has the datatype a struct without members**
///
/// **Test Steps**
///     1. App3 offer TestEmptyStructField service and App1 subscribe it
///     2. App1 calls the getter function of TestEmptyStructField in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the setter function of TestEmptyStructField in App3 with the data to be set
///     6. App3 return with the set data
///     7. App1 verifies the received data
///     8. App1 verifies that an event was received after set
///     9. App1 calls the method of App3 to trigger the field event
///     10. App1 verifies that an event was received
///
/// **Expected Result:**
///     1. Initial notification is received by App1 after subscribe.
///     2. Setter and getter functions works as expected.
///     3. The event triggered by field update is received
/// @endverbatim
/// @}
namespace empty_struct
{
TEST_F(BT_Fields, EmptyStruct)
{
    EmptyStruct fieldData;
    // Find Service Field App3
    INFO_PRINTF("IFieldTestEmptyStructProxy - GetProxy - Instance 23235");
    auto fieldProxy = GetProxy<IFieldTestEmptyStructProxy>(fieldTest_4_Instance);
    ASSERT_TRUE(fieldProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<EmptyStruct const>> samples;

    fieldProxy->FieldTestStruct.SetReceiveHandler([&]() {
        auto result = fieldProxy->FieldTestStruct.GetNewSamples(
            [&](ara::com::SamplePtr<EmptyStruct const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });

    INFO_PRINTF("---------------------Fields-Test--------------------- \n");
    fieldProxy->FieldTestStruct.Subscribe(1);
    // Wait for successful subscription
    INFO_PRINTF("IFieldTestEmptyStructProxy - Wait for successful subscription");
    EXPECT_TRUE(WaitForEventSubscription(fieldProxy->FieldTestStruct));
    // Wait for initial notification.
    EXPECT_TRUE(sem.waitFor(timeout)) << "The expected Notification after Subscription did not appear.";
    EXPECT_EQ(samples.size(), 1);
    samples.clear();

    // Getter for fields
    INFO_PRINTF("Field - Call Getter function \n");
    auto fieldFuture = fieldProxy->FieldTestStruct.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get tha data
    INFO_PRINTF("Field - Get data \n");
    fieldData = fieldFuture.get();

    // Setter for fields
    INFO_PRINTF("Field - Call Setter function \n");

    fieldFuture = fieldProxy->FieldTestStruct.Set(fieldData);
    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());
    fieldData = fieldFuture.get();

    // Check if we have received a notification after set
    ASSERT_TRUE(sem.waitFor(timeout));
    EXPECT_EQ(samples.size(), 1);
    samples.clear();

    // Call the method from App3 to trigger the field event
    auto result = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::TriggerFieldStructUpdate{});
    EXPECT_TRUE(result.get<TestControllerMsgs::MsgReply>().errorCode == 0)
        << "App3 did not receive all awaited messages.";

    // Check if we have received a notification
    ASSERT_TRUE(sem.waitFor(timeout));
    EXPECT_EQ(samples.size(), 1);
    samples.clear();

    INFO_PRINTF("Field Test - End \n");
}
} // namespace empty_struct

} // namespace bt_fields
} // namespace binarytests
} // namespace tests
