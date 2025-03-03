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

#include "Definitions.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/runtime.h"
#include "com/testing/bt/ipc/testemptyinterface_skeleton.h"
#include "com/testing/bt/ipc/testemptystructfield_proxy.h"
#include "com/testing/bt/ipc/testemptystructfield_skeleton.h"
#include "com/testing/bt/ipc/testemptystructnotification_proxy.h"
#include "com/testing/bt/ipc/testemptystructnotification_skeleton.h"
#include "com/testing/bt/ipc/testfields_proxy.h"
#include "com/testing/bt/ipc/testfields_skeleton.h"
#include "com/testing/bt/ipc/testmanyevents_proxy.h"
#include "com/testing/bt/ipc/testmanyevents_skeleton.h"
#include "com/testing/bt/ipc/testmethods_proxy.h"
#include "com/testing/bt/ipc/teststringnotification_proxy.h"
#include "com/testing/bt/ipc/teststringnotification_skeleton.h"
#include "com/testing/bt/ipc/testuint8notification_proxy.h"
#include "com/testing/bt/ipc/testuint8notification_skeleton.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>
#include <memory>

#define APP_NAME "/app1" /* unique identifier */
using namespace std::chrono_literals;
using namespace com::testing::bt::ipc::skeleton;
using namespace com::testing::bt::ipc::proxy;
using namespace com::testing::bt::ipc;
using namespace com::testing::proxy;
using ControllerMsgContainer = TestControllerMsgs::Msg;

std::unique_ptr<TestControllerProxyImpl> controllerApp1App2;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App3;
namespace tests
{
namespace binarytests
{
namespace bt_ipc
{
/// @brief Binary tests for IPC communication.
/// @page BT_IPC_Implicit
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_IPC_Implicit
///     :id: TS_BT_IPC_Implicit
///     :status: accepted
///     :tests: SWS_CM_EXT_00111, SWS_CM_EXT_00112, SWS_CM_EXT_00129_1, SWS_CM_EXT_00202, SWS_CM_EXT_00204_1,
///             SWS_CM_EXT_00208, SWS_CM_EXT_00212, SWS_CM_EXT_00213, SWS_CM_EXT_00214, SWS_CM_EXT_00215,
///             SWS_CM_EXT_00216, SWS_CM_EXT_00316, SWS_CM_EXT_10412_1, SWS_CM_EXT_10413_1, SWS_CM_EXT_00502,
///             SWS_CM_EXT_00505, SWS_CM_EXT_10410, SWS_CM_EXT_10446, SWS_CM_EXT_10600, SB_LIB_COM_MNGR,
///             SB_EXE_ARAPIPCD, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that Event, Field and Method communication over IPC are working correctly.
///
///         **Test Design**
///             Create three apps and run them on the same machine, check that the Event (Polling and Async),
///             Field's and Method's APIs are communicating correctly between the 3 apps.
///
///             FMEA_REF: 5_Failures_MitigationFunction:
///                   Function 1: Offering a service instance for IPC.
///                   Failure: Configuration Error
///                   Description: - user has provided identical instance identifier more than once.
///
///
///         .. doxygenpage:: BT_IPC_Implicit_Test_Cases
///             :project:  VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_IPC_Implicit : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(APP_NAME);
        controllerApp1App2 = GetProxy<TestControllerProxyImpl>(app1app2ControllerInstance);
        controllerApp1App3 = GetProxy<TestControllerProxyImpl>(app1app3ControllerInstance);
        if (controllerApp1App2 == nullptr || controllerApp1App3 == nullptr)
        {
            std::cerr << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        controllerApp1App2.reset();
        controllerApp1App3.reset();
    }

    template<typename TControllerMsg, typename TController>
    void sendControlMsgAndCheckResponse(TControllerMsg&& msg, TController& controller)
    {
        TestControllerMsg response = controller->template callActionWithReturn<TestControllerMsg>(std::move(msg),
                                                                                                  timeout_);
        ASSERT_EQ(response.get<TestControllerMsgs::MsgReply>().errorCode, 0);
    }

    const std::chrono::seconds timeout_{1s};

public:
};
} // namespace fixture

using fixture::BT_IPC_Implicit;

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication over IPC (Bidirectional, Polling)**
///
/// **Test Steps**
///     1. App1 and App3 offer TestUint8Notification service and subscribe to each other
///     2. App1 sends an event to App3
///     3. App3 automatically inverts the content and sends it back to App1
///     4. App1 verifies the received data
///     5. App1 unsubscribes and checks if no further data is received
///
/// **Expected Result:**
///     1. No received data is available before App1 send data.
///     2. When App1 receive event from App3, the payload is the inverse of the data which is sent from App1.
///     3. No further data is received after App1 unsubscribe to the event.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00212, SWS_CM_EXT_00316]}
/// @}
namespace events
{
TEST_F(BT_IPC_Implicit, EventPolling)
{
    INFO_PRINTF("TestUint8NotificationSkeleton - OfferService");
    TestUint8NotificationSkeleton uint8NotificationSkeleton(app1Uint8NotificationInstance);
    uint8NotificationSkeleton.OfferService();

    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::PerformFindService{FindServiceType::kFindServiceUint8},
                                        timeout_);

    INFO_PRINTF("TestUint8NotificationProxy - GetProxy");
    auto uint8NotificationProxy = GetProxy<TestUint8NotificationProxy>(app3Uint8NotificationInstance);
    ASSERT_TRUE(uint8NotificationProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;

    // Check that no data is available before we have subscribed and subscribe
    {
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.HasValue());
    }

    ASSERT_EQ(uint8NotificationProxy->testUint8.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    uint8NotificationProxy->testUint8.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestUint8NotificationProxy - Wait for successful subscription");
    WaitForEventSubscription(uint8NotificationProxy->testUint8);

    // There should still be no data so far
    {
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.Value());
    }

    // Send event to app 3, on reception of the event, app3 will send the inverted event back
    {
        INFO_PRINTF("TestUint8NotificationSkeleton - Sending event");
        auto data = uint8NotificationSkeleton.testUint8.Allocate();
        FillContainer(data.Value()->data);
        uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
    }

    // Wait for new event
    uint32_t noOfDataChecks = 0u;
    while (noOfDataChecks < 10)
    {
        noOfDataChecks++;
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        if (((int)result.HasValue() > 0) && ((int)result.Value() > 0))
        {
            INFO_PRINTF("TestUint8NotificationProxy - Number of data received %d \n", result.Value());
            break;
        }
        ASSERT_LT(noOfDataChecks, 10);
        std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }

    // Event received, check payload is the inverse of the send data
    {
        INFO_PRINTF("TestUint8NotificationSkeleton - data received \n");
        auto payload = samples.front().Get();
        ASSERT_TRUE(CheckPayload(payload->data, true));
    }

    // Unsubscribe and check that no further data is received
    uint8NotificationProxy->testUint8.Unsubscribe();
    ASSERT_EQ(uint8NotificationProxy->testUint8.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    // Send event to app 3, on reception of the event, app3 will NOT send any data back
    {
        INFO_PRINTF("TestUint8NotificationSkeleton - Sending event");
        auto data = uint8NotificationSkeleton.testUint8.Allocate();
        FillContainer(data.Value()->data);
        uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
    }

    // Wait for new events
    noOfDataChecks = 0u;
    while (noOfDataChecks < 10)
    {
        noOfDataChecks++;
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.HasValue());
        std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }
    EXPECT_EQ(noOfDataChecks, 10u);
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication over IPC with datatype a struct without members**
///
/// **Test Steps**
///     1. App1 and App3 offer TestEmptyStructNotification service and subscribe to each other
///     2. App1 sends an event to App3
///     3. App3 automatically sends the content back to App1
///     4. App1 verifies the received data
///
/// **Expected Result:**
///     1. No received data is available before App1 send data.
///     2. App1 send data and receive back an event from App3.
///     3. No further data is received after App1 unsubscribe to the event.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, EventPolling_EmptyStruct)
{
    INFO_PRINTF("TestEmptyStructNotification - OfferService");
    TestEmptyStructNotificationSkeleton emptyStructNotificationSkeleton(app1EmptyStructNotificationInstance);
    emptyStructNotificationSkeleton.OfferService();

    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::PerformFindService{FindServiceType::kFindServiceEmptyStruct},
                                        timeout_);

    INFO_PRINTF("TestEmptyStructNotification - GetProxy");
    auto emptyStructNotificationProxy = GetProxy<TestEmptyStructNotificationProxy>(app3EmptyStructNotificationInstance);
    ASSERT_TRUE(emptyStructNotificationProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<EmptyStruct const>> samples;

    // Check that no data is available before we have subscribed and subscribe
    {
        auto result = emptyStructNotificationProxy->testEmptyStruct.GetNewSamples(
            [&](ara::com::SamplePtr<EmptyStruct const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.HasValue());
    }

    ASSERT_EQ(emptyStructNotificationProxy->testEmptyStruct.GetSubscriptionState(),
              ara::com::SubscriptionState::kNotSubscribed);

    emptyStructNotificationProxy->testEmptyStruct.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestEmptyStructNotificationProxy - Wait for successful subscription");
    WaitForEventSubscription(emptyStructNotificationProxy->testEmptyStruct);

    // There should still be no data so far
    {
        auto result = emptyStructNotificationProxy->testEmptyStruct.GetNewSamples(
            [&](ara::com::SamplePtr<EmptyStruct const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.Value());
    }

    // Send event to app 3, on reception of the event, app3 will send the event back
    {
        INFO_PRINTF("TestEmptyStructNotificationSkeleton - Sending Event");
        auto data = emptyStructNotificationSkeleton.testEmptyStruct.Allocate();
        emptyStructNotificationSkeleton.testEmptyStruct.Send(std::move(data).Value());
    }

    // Wait for new event
    uint32_t noOfDataChecks = 0u;
    while (noOfDataChecks < 10)
    {
        noOfDataChecks++;
        auto result = emptyStructNotificationProxy->testEmptyStruct.GetNewSamples(
            [&](ara::com::SamplePtr<EmptyStruct const> sample) { samples.push_back(std::move(sample)); });
        if (((int)result.HasValue() > 0) && ((int)result.Value() > 0))
        {
            INFO_PRINTF("TestEmptyStructNotificationProxy - Number of data received %d \n", result.Value());
            break;
        }
        ASSERT_LT(noOfDataChecks, 10);
        std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }

    emptyStructNotificationProxy->testEmptyStruct.Unsubscribe();
    ASSERT_EQ(emptyStructNotificationProxy->testEmptyStruct.GetSubscriptionState(),
              ara::com::SubscriptionState::kNotSubscribed);
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication over IPC (Bidirectional, EventHandler)**
///
/// **Test Steps**
///     1. App1 and App3 offer TestUint8Notification service and subscribe to each other
///     2. App1 sets the EventHandler
///     3. App1 sends an event to App3
///     4. App3 automatically inverts the content and sends it back to App1
///     5. App1 verifies the received data
///     6. App1 unsets the EventHandler and checks if no further data is received
///
/// **Expected Result:**
///     1. No received data is available before App1 send data.
///     2. When App1 receive event from App3, the payload is the inverse of the data which is sent from App1.
///     3. No further data is received after App1 unsubscribe to the event.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00212, SWS_CM_EXT_00316]}
/// @}
TEST_F(BT_IPC_Implicit, EventAsync)
{
    INFO_PRINTF("TestUint8NotificationSkeleton - OfferService");
    TestUint8NotificationSkeleton uint8NotificationSkeleton(app1Uint8NotificationInstance);
    uint8NotificationSkeleton.OfferService();

    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::PerformFindService{FindServiceType::kFindServiceUint8},
                                        timeout_);

    INFO_PRINTF("TestUint8NotificationProxy - GetProxy");
    auto uint8NotificationProxy = GetProxy<TestUint8NotificationProxy>(app3Uint8NotificationInstance);
    ASSERT_TRUE(uint8NotificationProxy != nullptr);

    // Check that no data is available before we have subscribed and subscribe
    {
        ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        EXPECT_FALSE(result.HasValue());
    }

    bool expectHandlerCall = false;
    pipc::utils::Semaphore sem{0, false};

    uint8NotificationProxy->testUint8.SetReceiveHandler([&]() {
        ASSERT_TRUE(expectHandlerCall);
        expectHandlerCall = false;
        ara::com::SampleContainer<ara::com::SamplePtr<DataMessage const>> samples;
        auto result = uint8NotificationProxy->testUint8.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessage const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        auto payload = samples.front().Get();
        ASSERT_TRUE(CheckPayload(payload->data, true));
        sem.post();
    });

    ASSERT_EQ(uint8NotificationProxy->testUint8.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    uint8NotificationProxy->testUint8.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestUint8NotificationProxy - Wait for successful subscription");
    WaitForEventSubscription(uint8NotificationProxy->testUint8);

    // Send event to app 3, on reception of the event, app3 will send the inverted event back
    {
        INFO_PRINTF("TestUint8NotificationSkeleton - Sending event");
        expectHandlerCall = true;
        auto data         = uint8NotificationSkeleton.testUint8.Allocate();
        FillContainer(data.Value()->data);
        uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
    }

    // Wait that the EventHandler checks were executed
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));

    // unsubscribe, check no further calls happen
    uint8NotificationProxy->testUint8.Unsubscribe();
    ASSERT_EQ(uint8NotificationProxy->testUint8.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    {
        INFO_PRINTF("TestUint8NotificationSkeleton - Sending event");
        auto data = uint8NotificationSkeleton.testUint8.Allocate();
        FillContainer(data.Value()->data);
        uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
    }

    EXPECT_FALSE(sem.waitFor(std::chrono::milliseconds(100)));

    // Subscribe and Unset the receive handler and check that no further calls happen
    uint8NotificationProxy->testUint8.Subscribe(1);
    // Wait for successful subscription
    INFO_PRINTF("TestUint8NotificationProxy - Wait for successful subscription");
    WaitForEventSubscription(uint8NotificationProxy->testUint8);

    uint8NotificationProxy->testUint8.UnsetReceiveHandler();

    // Send event to app 3, on reception of the event, app3 will send the inverted event back
    {
        INFO_PRINTF("TestUint8NotificationSkeleton - Sending event");
        auto data = uint8NotificationSkeleton.testUint8.Allocate();
        FillContainer(data.Value()->data);
        uint8NotificationSkeleton.testUint8.Send(std::move(data).Value());
    }

    EXPECT_FALSE(sem.waitFor(std::chrono::milliseconds(100)));
}
} // namespace events

namespace fields
{
/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional)**
///
/// **Test Steps**
///     1. App3 offer TestFields service and App1 and App2 subscribe it
///     2. App1 calls the getter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the setter function of TestFields in App3 with the data to be set
///     6. App3 sets the data and return with the set data
///     7. App1 verifies the received data
///     8. App2 verifies that a event was received
///     9. App1 calls the method of App3 to trigger the field event
///     10. App3 triggers the field event with send data
///     11. App1 verifies the received data
///     12. App2 verifies that a event was received
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App1 send the data by setter to App3 and App3 send the received data back to App1 correctly.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00213, SWS_CM_EXT_00215, SWS_CM_EXT_10412_1, SWS_CM_EXT_10413_1]}
/// @}
TEST_F(BT_IPC_Implicit, Field)
{
    TestFieldData fieldData;

    controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::ClearFieldEventCache{}, timeout_);
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    // Find Service Field App3
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<TestFieldData const>> samples;

    pipc::utils::Semaphore sem{0, false};
    fieldProxy->fieldTest.SetReceiveHandler([&]() {
        auto result = fieldProxy->fieldTest.GetNewSamples(
            [&](ara::com::SamplePtr<TestFieldData const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });

    INFO_PRINTF("---------------------Fields-Test--------------------- \n");
    fieldProxy->fieldTest.Subscribe(1);
    // Wait for successful subscription
    INFO_PRINTF("TestFieldsProxy - Wait for successful subscription");
    EXPECT_TRUE(WaitForEventSubscription(fieldProxy->fieldTest));
    // Wait for initial notification.
    EXPECT_TRUE(sem.waitFor(timeout_)) << "The expected Notification after Subscription did not appear.";
    for (auto& sample : samples)
    {
        EXPECT_TRUE(CheckPayload(sample->values));
    }
    samples.clear();

    // Getter for fields
    INFO_PRINTF("Field - Call Getter function \n");
    auto fieldFuture = fieldProxy->fieldTest.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get tha data
    INFO_PRINTF("Field - Get data \n");
    fieldData = fieldFuture.get();

    // Check if the received value equals the default data
    ASSERT_TRUE(CheckPayload(fieldData.values));

    // Setter for fields
    INFO_PRINTF("Field - Call Setter function \n");

    // fill the value to be set in the field
    FillContainer(fieldData.values, true);
    fieldFuture = fieldProxy->fieldTest.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check if the received value equals the set data
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    // Check if we have received a notification with the same data
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));

    auto payload = samples.front().Get();
    ASSERT_TRUE(CheckPayload(payload->values, true));
    samples.clear();

    // Check if App2 was notified by the Field Event, after using the Set function.
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyFieldUpdate{true}, controllerApp1App2);

    // Call the method and trigger the event of the field.
    INFO_PRINTF("Call Method to trigger field update \n");
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kField},
                                                      timeout_);

    // Wait for new event.
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    payload = samples.front().Get();
    ASSERT_TRUE(CheckPayload(payload->values, false));
    samples.clear();

    // Check if App2 received the event.
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyFieldUpdate{false}, controllerApp1App2);

    INFO_PRINTF("Field Test - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Update Overflow over IPC. **
///
/// **Test Steps**
///     1. App3 offers TestFields service and App1 subscribes it.
///     2. App1 tells App3 to overflow with updates.
///     3. After overflow, App1 will call field.set().
///     4. App1 shall receive back the set() data.
///
/// **Expected Result:**
///     1. App1 shall receive back the set() data.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldUpdateOverflow)
{
    TestFieldData fieldData;

    // Find Service Field App3
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23230");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldOverflowInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    fieldProxy->fieldTest.Subscribe(10);
    INFO_PRINTF("TestFieldsProxy - Wait for successful subscription");
    EXPECT_TRUE(WaitForEventSubscription(fieldProxy->fieldTest));

    INFO_PRINTF("Call Method to trigger field overflow update \n");
    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kFieldOverflow},
                                        timeout_);

    // The callAction method will return after all Updates are made.

    // fill the value to be set in the field
    FillContainer(fieldData.values, true);
    try
    {
        auto fieldFuture = fieldProxy->fieldTest.Set(fieldData);
        fieldFuture.wait();
        ASSERT_TRUE(fieldFuture.is_ready());

        // Get the data
        auto retData = fieldFuture.get();
        // Check if the received value equals the set data
        ASSERT_TRUE(CheckPayload(retData.values, true));
    }
    catch (...)
    {
        ASSERT_TRUE(false);
    }

    INFO_PRINTF("Field Update Overflow Test - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has no set method available**
///
/// **Test Steps**
///     1. App3 offers TestFields service and App1 and App2 subscribe it
///     2. App1 calls the getter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the method of App3 to trigger the field event
///     6. App3 triggers the field event with send data
///     7. App1 verifies the received data
///     8. App2 verifies that an event was received
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App3 send the correct data to App1.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldNoSet)
{
    TestFieldData fieldData;

    controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::ClearFieldEventCache{}, timeout_);
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    // Find Service Field App3
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<TestFieldData const>> samples;

    pipc::utils::Semaphore sem{0, false};
    fieldProxy->fieldNoSet.SetReceiveHandler([&]() {
        auto result = fieldProxy->fieldNoSet.GetNewSamples(
            [&](ara::com::SamplePtr<TestFieldData const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });
    fieldProxy->fieldNoSet.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestFieldsProxy - Wait for successful subscription");
    WaitForEventSubscription(fieldProxy->fieldNoSet);

    INFO_PRINTF("---------------------Fields-Test-no-set----------------- \n");
    // Wait for initial notification.
    EXPECT_TRUE(sem.waitFor(timeout_)) << "The expected Notification after Subscription did not appear.";
    for (auto& sample : samples)
    {
        EXPECT_TRUE(CheckPayload(sample->values));
    }
    samples.clear();

    // Getter for fields
    INFO_PRINTF("Field No Set - Call Getter function \n");
    auto fieldFuture = fieldProxy->fieldNoSet.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    INFO_PRINTF("Field No Set - Get data \n");
    fieldData = fieldFuture.get();

    // Check if the received value equals the default data
    ASSERT_TRUE(CheckPayload(fieldData.values));

    // Call the method and trigger the event of the field
    INFO_PRINTF("Call Method with input parameter \n");
    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kFieldNoSet}, timeout_);

    // Wait for new event
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    auto payload = samples.front().Get();
    ASSERT_TRUE(CheckPayload(payload->values, false));
    samples.clear();

    // Check if App2 received the event
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyFieldUpdate{false}, controllerApp1App2);

    INFO_PRINTF("Field Test No set - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has no get method available**
///
/// **Test Steps**
///     1. App3 offer TestFields service and App1 and App2 subscribe it
///     2. App1 calls the setter function of TestFields in App3 with the data to be set
///     3. App3 sets the data and return with the set data
///     4. App1 verifies the received data
///     5. App2 verifies that a event was received
///     6. App1 calls the method of App3 to trigger the field event
///     7. App3 triggers the field event with send data
///     8. App1 verifies the received data
///     9. App2 verifies that an event was received
///
/// **Expected Result:**
///     1. App1 send the data by setter to App3 and App3 send the received data back to App1 correctly.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldNoGet)
{
    TestFieldData fieldData;

    controllerApp1App2->callAction<TestControllerMsg>(TestControllerMsgs::ClearFieldEventCache{}, timeout_);
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    // Find Service Field App3
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<TestFieldData const>> samples;

    pipc::utils::Semaphore sem{0, false};

    fieldProxy->fieldNoGet.SetReceiveHandler([&]() {
        auto result = fieldProxy->fieldNoGet.GetNewSamples(
            [&](ara::com::SamplePtr<TestFieldData const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });

    fieldProxy->fieldNoGet.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestFieldsProxy - Wait for successful subscription");
    WaitForEventSubscription(fieldProxy->fieldNoGet);

    INFO_PRINTF("---------------------Fields-Test-no-get----------------- \n");
    // Wait for initial notification.
    EXPECT_TRUE(sem.waitFor(timeout_)) << "The expected Notification after Subscription did not appear.";
    for (auto& sample : samples)
    {
        EXPECT_TRUE(CheckPayload(sample->values));
    }
    samples.clear();

    // Try to set values
    INFO_PRINTF("Field No Get - Try Setter function \n");
    FillContainer(fieldData.values, true);
    auto fieldFuture = fieldProxy->fieldNoGet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    // Check if we have received a notification with the same data
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    auto payload = samples.front().Get();
    ASSERT_TRUE(CheckPayload(payload->values, true));
    samples.clear();

    // Check if App2 was notified by the Field Event, after using the Set function.
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyFieldUpdate{true}, controllerApp1App2);

    INFO_PRINTF("Call Method with input parameter \n");
    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kFieldNoGet}, timeout_);

    // Wait for new event
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    payload = samples.front().Get();
    ASSERT_TRUE(CheckPayload(payload->values, false));
    samples.clear();

    // check if the event was also received by App2
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyFieldUpdate{false}, controllerApp1App2);

    INFO_PRINTF("Field Test No get - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has only get method available**
///
/// **Test Steps**
///     1. App3 offers TestFields service
///     2. App1 calls the getter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the method of App3 to trigger an update of the data
///     6. App1 checks that error is returned if GetNewSamples is called
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App3 send the correct data to App1.
///     3. GetNewSamples returns error if called.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldGet)
{
    TestFieldData fieldData;
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    // Find Service Field App3
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    INFO_PRINTF("Field Get - Call Getter function \n");
    auto fieldFuture = fieldProxy->fieldGet.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    INFO_PRINTF("Field Get - Get Data \n");
    fieldData = fieldFuture.get();

    // Check if the received value equals the default data
    ASSERT_TRUE(CheckPayload(fieldData.values));

    // Call the method and trigger the event of the field
    INFO_PRINTF("Call Method with input parameter \n");
    controllerApp1App3->callAction<TestControllerMsg>(
        TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kFieldGet});

    INFO_PRINTF("Check that error is returned if GetNewSamples is called\n");
    // Wait for new event
    auto result = fieldProxy->fieldGet.GetNewSamples([&](ara::com::SamplePtr<TestFieldData const>) {});
    ASSERT_FALSE(result.HasValue());

    INFO_PRINTF("Field Test get - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has only set method available**
///
/// **Test Steps**
///     1. App3 offers TestFields service
///     2. App1 calls the setter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 performs an update of the data
///     6. App1 calls the setter function of TestFields in App3
///     7. App3 returns with the values
///     8. App1 verifies the received data
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App3 send the correct data to App1.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldSet)
{
    TestFieldData fieldData;
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    // Try to set values
    INFO_PRINTF("Field Set - Try Setter function \n");
    FillContainer(fieldData.values, true);
    auto fieldFuture = fieldProxy->fieldSet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    INFO_PRINTF("Field Set - Try Setter function with new data\n");
    FillContainer(fieldData.values);
    fieldFuture = fieldProxy->fieldSet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values));

    INFO_PRINTF("Field Test set - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has get set method available**
///
/// **Test Steps**
///     1. App3 offers TestFields service
///     2. App1 calls the setter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the getter function and verifies received data
///     6. App1 performs an update of the data
///     7. App1 calls the setter function of TestFields
///     8. App1 verifies the received data is updated
///     9. App1 calls the getter function and verifies received data
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App3 send the correct data to App1.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldGetSet)
{
    TestFieldData fieldData;
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    // Try to set values
    INFO_PRINTF("Field GetSet - Try Setter function \n");
    FillContainer(fieldData.values, true);
    auto fieldFuture = fieldProxy->fieldGetSet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    // Get Field data for verification
    INFO_PRINTF("Field GetSet - Call Getter function for receiving updated data\n");
    fieldFuture = fieldProxy->fieldGetSet.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    INFO_PRINTF("Field GetSet - Get Updated Data \n");
    fieldData = fieldFuture.get();

    // Check if the received value equals the set data
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    // Set field data to different value
    INFO_PRINTF("Field GetSet - Try Setter function with new data\n");
    FillContainer(fieldData.values);
    fieldFuture = fieldProxy->fieldGetSet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values));

    // Get Field data for verification
    INFO_PRINTF("Field GetSet - Call Getter function for reciving updated data\n");
    fieldFuture = fieldProxy->fieldGetSet.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    INFO_PRINTF("Field GetSet - Get Updated Data \n");
    fieldData = fieldFuture.get();

    // Check if the received value equals the set data
    ASSERT_TRUE(CheckPayload(fieldData.values));

    INFO_PRINTF("Field Test GetSet - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has the datatype a struct without members**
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
///
/// **Expected Result:**
///     1. Initial notification is received by App1 after subscribe.
///     2. Setter and getter functions works as expected.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, FieldStruct)
{
    EmptyStruct fieldData;
    // Find Service Field App3
    INFO_PRINTF("TestEmptyStructFieldProxy - GetProxy - Instance 23233");
    auto fieldProxy = GetProxy<TestEmptyStructFieldProxy>(app3EmptyStructFieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<EmptyStruct const>> samples;

    pipc::utils::Semaphore sem{0, false};
    fieldProxy->fieldStructTest.SetReceiveHandler([&]() {
        auto result = fieldProxy->fieldStructTest.GetNewSamples(
            [&](ara::com::SamplePtr<EmptyStruct const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });

    INFO_PRINTF("---------------------Fields-Test--------------------- \n");
    fieldProxy->fieldStructTest.Subscribe(1);
    // Wait for successful subscription
    INFO_PRINTF("TestEmptyStructFieldProxy - Wait for successful subscription");
    EXPECT_TRUE(WaitForEventSubscription(fieldProxy->fieldStructTest));
    // Wait for initial notification.
    EXPECT_TRUE(sem.waitFor(timeout_)) << "The expected Notification after Subscription did not appear.";
    EXPECT_EQ(samples.size(), 1);
    samples.clear();

    // Getter for fields
    INFO_PRINTF("Field - Call Getter function \n");
    auto fieldFuture = fieldProxy->fieldStructTest.Get();

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get tha data
    INFO_PRINTF("Field - Get data \n");
    fieldData = fieldFuture.get();

    // Setter for fields
    INFO_PRINTF("Field - Call Setter function \n");

    fieldFuture = fieldProxy->fieldStructTest.Set(fieldData);
    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());
    fieldData = fieldFuture.get();

    // Check if we have received a notification with the same data
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));

    EXPECT_EQ(samples.size(), 1);
    samples.clear();

    INFO_PRINTF("Field Test - End \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Destroying Promise instance by ServiceProxy destructor**
///
/// **Test Steps**
///     1. App1 calls the Set method, which returns a Future.
///     2. App1 destructs the ServiceProxy before App3 returns the response of the Set method.
///     3. App1 verifies the result of the Future.
///     4. App3 returns the response of the Set method.
///     5. App1 creates a new proxy.
///     6. App1 calls the Set method of App3.
///
/// **Expected Result:**
///     1. After calling the Set method, the state of the Future is not ready.
///     2. After destructing the proxy, the state of the Future becomes ready.
///     3. The result of the Future has a domain of ara::core::FutureErrorDomain and a value of broken_promise.
///     4. After creating a new proxy, the Set method works correctly.
/// @endverbatim
/// @ID{[SWS_CM_10446]}
/// @}
TEST_F(BT_IPC_Implicit, FieldProxyDestruct)
{
    TestFieldData fieldData;
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::ResetFieldData{}, timeout_);

    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    auto fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    // Make App3 delay the sending of the response
    auto callActionRet = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::FieldResponseDelay{true});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    // Try to set values
    INFO_PRINTF("Field Set - Try Setter function \n");
    FillContainer(fieldData.values, true);
    auto fieldFuture = fieldProxy->fieldSet.Set(fieldData);
    ASSERT_FALSE(fieldFuture.is_ready());

    // Destructs the ServiceProxy
    fieldProxy.reset();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Verify the result of the Future
    ara::core::ErrorCode result = fieldFuture.GetResult().Error();
    ASSERT_EQ(ara::core::future_errc::broken_promise, result);
    ASSERT_EQ(ara::core::FutureErrorDomain().Id(), result.Domain().Id());

    // Make App3 send the response
    callActionRet = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::FieldResponseDelay{false});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    // Init the fieldProxy
    INFO_PRINTF("TestFieldsProxy - GetProxy - Instance 23232");
    fieldProxy = GetProxy<TestFieldsProxy>(app3FieldInstance);
    ASSERT_TRUE(fieldProxy != nullptr);

    // Try to set values
    INFO_PRINTF("Field Set - Try Setter function \n");
    FillContainer(fieldData.values, true);
    fieldFuture = fieldProxy->fieldSet.Set(fieldData);

    // Wait for the future to have data and check is valid
    fieldFuture.wait();
    ASSERT_TRUE(fieldFuture.is_ready());

    // Get the data
    fieldData = fieldFuture.get();

    // Check received values
    ASSERT_TRUE(CheckPayload(fieldData.values, true));

    INFO_PRINTF("Field Test set - End \n");
}
} // namespace fields

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has an in and output**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     2. App1 calls the function inOut of App3
///     3. App3 uses the function inOut to invert the input data and send it back
///     4. App1 verifies the sent data from App3
///     5. App3 calls a Method of App1
///     6. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. App1 send the data by a method to App3 and App3 send the inverted data back to App1 as a return value correctly.
///     2. After App1 call a method of App3, App3 call back a method of App1.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00214]}
/// @}
namespace methods
{
TEST_F(BT_IPC_Implicit, Method)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(ara::com::InstanceIdentifier("any"));
    ASSERT_TRUE(methodProxy != nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call inOut()\n");

    DataMessage inMsg;
    FillContainer(inMsg.data);
    auto methodFuture  = methodProxy->inOut(inMsg);
    OutputinOut outMsg = methodFuture.get();
    ASSERT_TRUE(CheckPayload(outMsg.outData.data, true));

    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has an in and output with datatype a struct without members**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     2. App1 calls the function inOutStruct of App3
///     3. App3 uses the function inOutStruct to send back the input data
///     4. App1 verifies the sent data from App3
///
/// **Expected Result:**
///     1. App1 send the data by a method to App3 and App3 send the data back to App1 as a return value correctly.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00214]}
/// @}
TEST_F(BT_IPC_Implicit, MethodStruct)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(ara::com::InstanceIdentifier("any"));
    ASSERT_TRUE(methodProxy != nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call inOutStruct()\n");

    EmptyStruct inMsg;
    auto methodFuture        = methodProxy->inOutStruct(inMsg);
    OutputinOutStruct outMsg = methodFuture.get();
    EXPECT_EQ(sizeof(outMsg.outData), 1);

    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has only an input**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     2. App1 calls the function onlyIn of App3
///     3. App3 verifies the input data
///     4. App3 calls a Method of App1 if the data transmission was successful
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. App1 send the data by a method to App3.
///     2. After App1 call a method of App3, App3 call back a method of App1.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, MethodonlyInput)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(app3MethodInstance);
    ASSERT_TRUE(methodProxy != nullptr);

    INFO_PRINTF("Call onlyIn of AppX\n");

    DataMessage inMsg;
    FillContainer(inMsg.data);
    methodProxy->onlyIn(inMsg);

    // Check that onlyIn method was called. We need some sleep here because onlyIn is fire and forget
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    sendControlMsgAndCheckResponse(TestControllerMsgs::VerifyOnlyInMethod{}, controllerApp1App3);

    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has only an output**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     2. App1 calls the function onlyOut of App3
///     3. App3 sends known data to App1
///     4. App1 verifies the received data
///
/// **Expected Result:**
///     1. App3 send the correct data by a method to App1 as a return value.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, MethodonlyOutput)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(app3MethodInstance);
    ASSERT_TRUE(methodProxy != nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");

    auto methodFuture    = methodProxy->onlyOut();
    OutputonlyOut outMsg = methodFuture.get();
    ASSERT_TRUE(CheckPayload(outMsg.outData.data, true));

    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has a vector as in and output**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     3. App1 calls the function inOutVector of App3 known data
///     4. App3 uses the function inOutVector to invert the input data and send it back
///     5. App1 verifies the sent data from App3
///
/// **Expected Result:**
///     1. App1 send the data by a method to App3 and App3 send the inverted data back to App1 as a return value correctly.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10234_1]}
/// @}
TEST_F(BT_IPC_Implicit, MethodVectorLarge)
{
    const uint32_t sentVectorLength = 15535;
    const uint32_t startValueSelect = 0xCAFEAFFE;
    const uint32_t endValueSelect   = 0xDEADBEEF;

    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(app3MethodInstance);
    ASSERT_TRUE(methodProxy != nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call inOutVector()\n");

    DataMessageLong inMsg;
    inMsg.startValue = startValueSelect;
    inMsg.endValue   = endValueSelect;
    inMsg.data.resize(sentVectorLength);
    FillContainer(inMsg.data);

    auto methodFuture        = methodProxy->inOutVector(inMsg);
    OutputinOutVector outMsg = methodFuture.get();
    // Check if start and end values have been swapped.
    ASSERT_EQ(outMsg.outDataVector.startValue, endValueSelect);
    ASSERT_EQ(outMsg.outDataVector.endValue, startValueSelect);
    // Check if vector values have been inverted.
    ASSERT_TRUE(CheckPayload(outMsg.outDataVector.data, true));

    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Destroying Promise instance by ServiceProxy destructor**
///
/// **Test Steps**
///     1. App1 calls the onlyOut method of App3, which returns a Future.
///     2. App1 destructs the ServiceProxy before App3 returns the response of the onlyOut method.
///     3. App1 verifies the result of the Future.
///     4. App3 returns the response of the onlyOut method.
///     5. App1 creates a new proxy.
///     6. App1 calls the inOut method of App3.
///
/// **Expected Result:**
///     1. After calling the onlyOut method, the state of the Future is not ready.
///     2. After destructing the proxy, the state of the Future becomes ready.
///     3. The result of the Future has a domain of ara::core::FutureErrorDomain and a value of broken_promise.
///     4. After creating a new proxy, the inOut method works correctly.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10446]}
/// @}
TEST_F(BT_IPC_Implicit, MethodProxyDestruct)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(ara::com::InstanceIdentifier("any"));
    ASSERT_TRUE(methodProxy != nullptr);

    // Make App3 delay the sending of the response
    auto callActionRet = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ResponseDelay{true});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    // Call the onlyOut method
    auto onlyOutFuture = methodProxy->onlyOut();
    ASSERT_FALSE(onlyOutFuture.is_ready());

    // Destructs the ServiceProxy
    methodProxy.reset();
    ASSERT_TRUE(onlyOutFuture.is_ready());

    // Verify the result of the Future
    ara::core::ErrorCode result = onlyOutFuture.GetResult().Error();
    ASSERT_EQ(ara::core::future_errc::broken_promise, result);
    ASSERT_EQ(ara::core::FutureErrorDomain().Id(), result.Domain().Id());

    // Make App3 send the response
    callActionRet = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ResponseDelay{false});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    INFO_PRINTF("TestMethodsProxy - GetProxy(NEW)");
    auto methodNewProxy = GetProxy<TestMethodsProxy>(ara::com::InstanceIdentifier("any"));
    ASSERT_TRUE(methodNewProxy != nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call inOut()\n");

    DataMessage inMsg;
    FillContainer(inMsg.data);
    auto methodFuture  = methodNewProxy->inOut(inMsg);
    OutputinOut outMsg = methodFuture.get();
    ASSERT_TRUE(CheckPayload(outMsg.outData.data, true));

    INFO_PRINTF("---------Methods End--------------------- \n");
}
} // namespace methods

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Event Communication over IPC (Bidirectional, Polling) for string send and receive test**
///
/// **Test Steps**
///     1. App1 and App3 offer TestStringNotification service and subscribe to each other
///     2. App1 sends an event to App3 (Payload: String)
///     3. App3 automatically sends the same payload back to App1
///     4. App1 verifies that the send string equals the received string
///     5. App1 unsubscribes and checks if no further data is received
///
/// **Expected Result:**
///     1. The string which App1 sent equals the string which app3 sent.
/// @endverbatim
/// @}
/*-- Start --*/
namespace Events
{
TEST_F(BT_IPC_Implicit, String_Send_And_Receive)
{
    // Local Variable
    string testString = "Hallo Welt!\0"; // String that is send

    INFO_PRINTF("TestStringNotificationSkeleton - OfferService");
    TestStringNotificationSkeleton stringNotificationSkeleton(app1StringNotificationInstance);
    stringNotificationSkeleton.OfferService();

    controllerApp1App3
        ->callAction<TestControllerMsg>(TestControllerMsgs::PerformFindService{FindServiceType::kFindServiceString},
                                        timeout_);

    INFO_PRINTF("TestStringNotificationProxy - GetProxy");
    auto stringNotificationProxy = GetProxy<TestStringNotificationProxy>(app3StringNotificationInstance);
    ASSERT_TRUE(stringNotificationProxy != nullptr);
    ara::com::SampleContainer<ara::com::SamplePtr<DataMessageText const>> samples;

    // Check that no data is available before we have subscribed and subscribe
    {
        auto result = stringNotificationProxy->testString.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessageText const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_FALSE(result.HasValue());
    }

    pipc::utils::Semaphore sem{0, false};
    stringNotificationProxy->testString.SetReceiveHandler([&]() {
        auto result = stringNotificationProxy->testString.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessageText const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_TRUE(result.HasValue() && result.Value() > 0);
        sem.post();
    });
    stringNotificationProxy->testString.Subscribe(1);

    // Wait for successful subscription
    INFO_PRINTF("TestStringNotificationProxy - Wait for successful subscription");
    WaitForEventSubscription(stringNotificationProxy->testString);

    // Check that no data is available before we have subscribed and subscribe
    {
        auto result = stringNotificationProxy->testString.GetNewSamples(
            [&](ara::com::SamplePtr<DataMessageText const> sample) { samples.push_back(std::move(sample)); });
        ASSERT_EQ(0u, (int)result.Value());
    }

    // Send event to app 3
    {
        INFO_PRINTF("TestStringNotificationSkeleton - Sending event");
        const DataMessageText dataMessageText{testString};
        stringNotificationSkeleton.testString.Send(dataMessageText);
    }

    // Wait for new event
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(samples.front()->data, testString);

    // Unsubscribe and check that no further data is received
    stringNotificationProxy->testString.Unsubscribe();
    // Send event to app 3, on reception of the event, app3 will NOT send any data back
    {
        INFO_PRINTF("TestStringNotificationSkeleton - Sending event");
        const DataMessageText dataMessageText{testString};
        stringNotificationSkeleton.testString.Send(dataMessageText);
    }

    // Expect no new events
    ASSERT_FALSE(sem.waitFor(std::chrono::milliseconds(100)));
}

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Service with many events.**
///
/// **Test Steps**
///     1. Create lots of skeletons.
///     2. Create lost of proxys.
///
/// **Expected Result:**
///     1. Skeleton offer service is ok.
///     2. Proxy subscribes is ok.
/// @endverbatim
/// @}
TEST_F(BT_IPC_Implicit, TestSkeletonWithManyEvents)
{
    for (uint8_t i = 0U; i < 20U; i++)
    {
        TestManyEventsSkeleton skeleton(app1ManyEventsInstance);
        auto offerResult = skeleton.OfferService();
        ASSERT_TRUE(offerResult.HasValue());
    }

    TestManyEventsSkeleton skeleton(app1ManyEventsInstance);
    auto offerResult = skeleton.OfferService();
    for (uint8_t i = 0U; i < 20U; i++)
    {
        auto proxy = GetProxy<TestManyEventsProxy>(app1ManyEventsInstance);
        ASSERT_TRUE(proxy);
        bool subscribed = SubscribeEvents(proxy->event1,
                                          proxy->event2,
                                          proxy->event3,
                                          proxy->event4,
                                          proxy->event5,
                                          proxy->event6,
                                          proxy->event7,
                                          proxy->event8,
                                          proxy->event9,
                                          proxy->event10);
        ASSERT_TRUE(subscribed);
    }
}
} // namespace Events

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Offering a Service Instance without Events, Methods or Fields**
///
/// **Test Steps**
///     1. App1 offers TestEmptyInterface service
///     2. App3 finds the service
///
/// **Expected Result:**
///     1. Even though the service interface is empty, the service is offered and can be discovered.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00112]}
/// @}
namespace empty
{
TEST_F(BT_IPC_Implicit, Empty_Service_Interface)
{
    INFO_PRINTF("TestEmptyInterfaceSkeleton - OfferService");
    TestEmptyInterfaceSkeleton emptyInterfaceSkeleton(app1EmptyInstance);
    ASSERT_TRUE(emptyInterfaceSkeleton.OfferService());

    TestControllerMsg response = controllerApp1App3->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::PerformFindService{FindServiceType::kFindServiceEmpty}, timeout_);
    ASSERT_EQ(response.get<TestControllerMsgs::MsgReply>().errorCode, 0);
}
} // namespace empty

/// @page BT_IPC_Implicit_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Creating skeleton with same instance identifier twice**
///
/// **Test Steps**
///     1. App1 creates a skeleton with an instance identifier
///     2. App1 creates another skeleton with the same instance identifier
///
/// **Expected Result:**
///     1. First creation succeds while the 2nd fails.
///
///     Note: It relates to the FMEA function 1: Offering a service instance for IPC.
/// @endverbatim
/// @ID{[SWS_CM_EXT_00208, SWS_CM_EXT_10410]}
/// @}
namespace duplicate
{
TEST_F(BT_IPC_Implicit, DuplicatedSkeletonConstructionWithSameID)
{
    TestEmptyInterfaceSkeleton emptyInterfaceSkeleton(app1EmptyInstance);

    try
    {
        TestEmptyInterfaceSkeleton emptyInterfaceSkeleton2(app1EmptyInstance);
        FAIL() << "Constructing the same skeleton twice must throw";
    }
    catch (ara::com::ComException& e)
    {
        ASSERT_EQ(e.Error(), ara::com::ComErrc::kNetworkBindingFailure);
    }
    catch (...)
    {
        FAIL() << "Some unexpected exception was caught";
    }
}
} // namespace duplicate

} // namespace bt_ipc
} // namespace binarytests
} // namespace tests
