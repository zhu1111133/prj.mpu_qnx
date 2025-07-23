#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/runtime.h"
#include "com/testing/bt/ipc/testfields_proxy.h"
#include "com/testing/bt/ipc/testfields_skeleton.h"
#include "com/testing/bt/ipc/testmethods_proxy.h"
#include "com/testing/bt/ipc/teststringnotification_proxy.h"
#include "com/testing/bt/ipc/teststringnotification_skeleton.h"
#include "com/testing/bt/ipc/testuint8notification_proxy.h"
#include "com/testing/bt/ipc/testuint8notification_skeleton.h"
#include "TestControllerImpl.hpp"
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

///
/// @defgroup BT_IPC_tests BT IPC tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_IPC
///     :id: TS_BT_IPC
///     :status: accepted
///     :tests: SWS_CM_00129, SWS_CM_10412, SWS_CM_10413, SC_COM_BINDING, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Testing that Event, Field and Method communication over IPC are working correctly. Three apps run on the
///             same machine.
///
///         .. doxygengroup:: BT_IPC_Test_Cases
///             :project:  VRTE
/// @endverbatim
class BT_IPC : public testing::Test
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, EventPolling)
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, EventAsync)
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

/// @addtogroup BT_IPC_Test_Cases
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
//@ID{[SWS_CM_10412]}
//@ID{[SWS_CM_10413]}
TEST_F(BT_IPC, Field)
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, FieldNoSet)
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, FieldNoGet)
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, FieldGet)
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
    controllerApp1App3->callAction<TestControllerMsg>(TestControllerMsgs::TriggerFieldUpdate{FieldTriggerCase::kFieldGet});

    INFO_PRINTF("Check that error is returned if GetNewSamples is called\n");
    // Wait for new event
    auto result = fieldProxy->fieldGet.GetNewSamples([&](ara::com::SamplePtr<TestFieldData const>) {});
    ASSERT_FALSE(result.HasValue());

    INFO_PRINTF("Field Test get - End \n");
}

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, FieldSet)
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

/// @addtogroup BT_IPC_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Field Communication over IPC (Unidirectional), the Field has get set method available**
///
/// **Test Steps**
///     1. App3 offers TestFields service
///     2. App1 calls the setter function of TestFields in App3
///     3. App3 returns with the values
///     4. App1 verifies the received data
///     5. App1 calls the getter function and verifies recieved data
///     6. App1 performs an update of the data
///     7. App1 calls the setter function of TestFields
///     8. App1 verifies the received data is updated
///     9. App1 calls the getter function and verifies recieved data
///
/// **Expected Result:**
///     1. The data retrieved by the field getter is correct.
///     2. App3 send the correct data to App1.
/// @endverbatim
TEST_F(BT_IPC, FieldGetSet)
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
    INFO_PRINTF("Field GetSet - Call Getter function for reciving updated data\n");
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, Method)
{
    INFO_PRINTF("TestMethodsProxy - GetProxy");
    auto methodProxy = GetProxy<TestMethodsProxy>(app3MethodInstance);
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

/// @addtogroup BT_IPC_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method Communication over IPC, the Method has only an input**
///
/// **Test Steps**
///     1. App3 offer TestMethods service and App1 subscribe it
///     2. App1 calls the function onlyIn of App3
///     3. App3 verifies the input data
///     4. App3 calls a Method of App1 if the data transmisson was successfull
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. App1 send the data by a method to App3.
///     2. After App1 call a method of App3, App3 call back a method of App1.
/// @endverbatim
TEST_F(BT_IPC, MethodonlyInput)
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

/// @addtogroup BT_IPC_Test_Cases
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
TEST_F(BT_IPC, MethodonlyOutput)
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

/// @addtogroup BT_IPC_Test_Cases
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

//@ID{[SWS_CM_10234]}
TEST_F(BT_IPC, MethodVectorLarge)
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

/// @addtogroup BT_IPC_Test_Cases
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
/*-- Start --*/
TEST_F(BT_IPC, String_Send_And_Receive)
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
        auto data          = stringNotificationSkeleton.testString.Allocate();
        data.Value()->data = testString;
        stringNotificationSkeleton.testString.Send(std::move(data).Value());
    }

    // Wait for new event
    ASSERT_TRUE(sem.waitFor(std::chrono::milliseconds(100)));
    ASSERT_EQ(samples.front()->data, testString);

    // Unsubscribe and check that no further data is received
    stringNotificationProxy->testString.Unsubscribe();
    // Send event to app 3, on reception of the event, app3 will NOT send any data back
    {
        INFO_PRINTF("TestStringNotificationSkeleton - Sending event");
        auto data          = stringNotificationSkeleton.testString.Allocate();
        data.Value()->data = testString;
        stringNotificationSkeleton.testString.Send(std::move(data).Value());
    }

    // Expect no new events
    ASSERT_FALSE(sem.waitFor(std::chrono::milliseconds(100)));
}
