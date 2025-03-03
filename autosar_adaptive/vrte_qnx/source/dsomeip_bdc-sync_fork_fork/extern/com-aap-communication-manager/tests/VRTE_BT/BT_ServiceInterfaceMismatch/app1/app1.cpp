//================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------
// Copyright (c) 2022-24 Robert Bosch GmbH/ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH/ETAS GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//================================================================================

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "TestControllerImpl.hpp"
#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "impl_type_datamessage_1.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <chrono>
#include <climits>

#define APP_NAME "/app1" /* unique identifier */
using namespace std::chrono_literals;
using namespace com::testing::proxy;
using ControllerMsgContainer = TestControllerMsgs::Msg;

std::unique_ptr<TestControllerProxyImpl> controllerApp1App2;
std::unique_ptr<TestControllerProxyImpl> controllerApp1App3;
namespace tests
{
namespace binarytests
{
namespace bt_serviceInterfaceMismatch
{
/// @brief Binary tests for IPC communication.
/// @page BT_ServiceInterfaceMismatch
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_ServiceInterfaceMismatch
///     :id: TS_BT_ServiceInterfaceMismatch
///     :status: accepted
///     :tests: SWS_CM_EXT_10444, SB_LIB_COM_MNGR, SB_EXE_ARAPIPCD, SB_LIB_PIPC
///     :tags: test_fault_inj, test_req_based
///
///         **Test Scope**
///             The test scope is to verify that service interfaces which do not match but have the same Ids configured
///             lead to the expected erroneous behavior. It is possible that mismatches are detected, but some cases are
///             impossible to detect if the configuration does not match. This tests aims for the failure modes which
///             were detected in the Software FMEA for IPC communication.
///
///         **Test Design**
///             Create three apps and run them on the same machine. Each App has a different Service Interface
///             configuration using the same Ids. Therewith, the test is able to simulate misconfiguration of not
///             matching Service Interface Designs and Deployments on the same Machine.
///
///         .. doxygenpage:: BT_ServiceInterfaceMismatch_Test_Cases
///             :project:  VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_ServiceInterfaceMismatch : public testing::Test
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

    void SetUp()
    {
        auto res_skeleton1_offerService = skeleton_1.OfferService();
        auto res_skeleton4_offerService = skeleton_4.OfferService();

        ASSERT_TRUE(res_skeleton1_offerService.HasValue());
        ASSERT_TRUE(res_skeleton4_offerService.HasValue());

        auto res_controller_app1app2
            = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::FindService{}, timeout_);
        ASSERT_EQ(res_controller_app1app2.get<TestControllerMsgs::MsgReply>().errorCode, 0);

        auto res_controller_app1app3
            = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::FindService{}, timeout_);
        ASSERT_EQ(res_controller_app1app3.get<TestControllerMsgs::MsgReply>().errorCode, 0);
    }

    void TearDown()
    {
        auto res_controller_app1app2
            = controllerApp1App2->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::TearDownSD{}, timeout_);
        ASSERT_EQ(res_controller_app1app2.get<TestControllerMsgs::MsgReply>().errorCode, 0);
        auto res_controller_app1app3
            = controllerApp1App3->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::TearDownSD{}, timeout_);
        ASSERT_EQ(res_controller_app1app3.get<TestControllerMsgs::MsgReply>().errorCode, 0);
        skeleton_1.StopOfferService();
        skeleton_4.StopOfferService();
    }

    template<typename TControllerMsg, typename TController>
    void sendControlMsgAndCheckResponse(TControllerMsg&& msg, TController& controller)
    {
        TestControllerMsg response = controller->template callActionWithReturn<TestControllerMsg>(std::move(msg),
                                                                                                  timeout_);
        ASSERT_EQ(response.get<TestControllerMsgs::MsgReply>().errorCode, 0U);
    }

public:
    TestInterface1SkeletonImpl skeleton_1{serviceIdentifierInterface1,
                                          ara::com::MethodCallProcessingMode::kEventSingleThread};
    TestInterface4SkeletonImpl skeleton_4{serviceIdentifierInterface4,
                                          ara::com::MethodCallProcessingMode::kEventSingleThread};

    const std::chrono::seconds timeout_{15s};
};
} // namespace fixture

using fixture::BT_ServiceInterfaceMismatch;

/// @page BT_ServiceInterfaceMismatch_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton Event and Proxy Event have the same ID but different datatypes**
///
/// **Test Steps**
///     1. Call the test controller so that App2 and App3 Subscribe to Event message. Check that the Subscribe to Event
///        was successful.
///     2. Send an event of type std::Array<uint8_t, 4> filled with 0xFF.
///     3. Call the test controller so that App2 and App3 check the event and check the received value.
///     4. Check the reply of App2 and App3 after the value was checked.
///
/// **Expected Result:**
///     1. App2: The received value is not correct. The event is deserialized as uint32_t and the value is 4. This is
///        the case, because the array length field is at the start of the blob which is going to be deserialized by
///        App2. The array length field is 4 bytes (uint32_t) long.
///     2. App3: The received value is not correct. The event is deserialized as uint64_t and the expected value is the
///        value of the array length field plus the array user data. So that, the expected value is 4 (dez) shifted to
///        the upper half of the uint64_t and the array user data (4 times 0xFF).
///
/// @endverbatim
/// @}
namespace event_mismatch
{
TEST_F(BT_ServiceInterfaceMismatch, Uint8Array_To_Uint32_and_Uint64_t_Event_Mismatch)
{
    sendControlMsgAndCheckResponse(TestControllerMsgs::Subscribe{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::Subscribe{}, controllerApp1App3);

    DataMessage_1 data{};
    data.data.fill(UCHAR_MAX);
    skeleton_1.testEvent.Send(data);

    // These checks have the check value implementation in the app2 and app3 testController implementation.
    // The expected values in the test controller implementation are due to the expected results description of this test.
    sendControlMsgAndCheckResponse(TestControllerMsgs::GetEventSamples{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::GetEventSamples{}, controllerApp1App3);
}
} // namespace event_mismatch

/// @page BT_ServiceInterfaceMismatch_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton Method and Proxy Method have the same ID but different datatypes**
///
/// **Test Steps**
///     1. Call the test controller so that App2 and App3 call the offered method.
///     2. App2 and App3 call the method, the ComProcessingMode is kEventSingleThread so that no further action is
///        required to execute the method. The method has an array with four elements of uint8_t as input parameter. It
///        returns the sum of the four elements as return value of type uint64_t.
///     3. Call the test controller so that App2 and App3 check the return value of the method call.
///     4. Check the reply of App2 and App3 whether the expected wrongly interpreted value was received.
///
/// **Expected Result:**
///     1. App2: No value is received, expected is an Array with four elements of type uint8_t, but an Error of type
///        Com::12 CommunicationStack Error.
///     2. App3: No call is received, an error happens in the stack and an error result of type Com::12
///        CommunicationStack is returned.
///
/// @endverbatim
/// @}
namespace method_mismatch
{
TEST_F(BT_ServiceInterfaceMismatch, Method_Mismatch)
{
    // App2 and App3 will call the method provided by this test runner App and future is stored as member of the
    // respective test controller.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallMethod{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallMethod{}, controllerApp1App3);

    // App2 and App3 will check the return value of the method call. It is expected by the test controller, that a
    // result of type Com::12 CommunicationStack Error is returned.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CheckMethodCallReturnValue{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::CheckMethodCallReturnValue{}, controllerApp1App3);
}

/// @page BT_ServiceInterfaceMismatch_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton FireAndForget Method and Proxy FireAndForget Method have the same ID but different datatypes**
///
/// **Test Steps**
///     1. Call the test controller so that App2 and App3 call the offered method.
///     2. App2 and App3 call the method, the ComProcessingMode is kEventSingleThread so that no further action is
///        required to execute the method. App1 implemented the method with an array of four elements of uint8_t as
///        input parameter. It stores the input parameter value in a test local variable which is checked by the test.
///
/// **Expected Result:**
///     1. App2: No call is received, an error happens in the stack and the request is "silently discarded" with an
///        error log message.
///     2. App3: No call is received, an error happens in the stack and the request is "silently discarded" with an
///        error log message.
///
/// @endverbatim
/// @}
TEST_F(BT_ServiceInterfaceMismatch, MethodFF_Mismatch)
{
    // Calls the FireAndForget method of the test runner App with 0x9876543210 as input parameter.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFFMethod{}, controllerApp1App2);
    std::this_thread::sleep_for(5s);
    ASSERT_FALSE(skeleton_1.ffMethodParameter.called);
    // Calls the FireAndForget method of the test runner App with 0.928734598347f as input parameter.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFFMethod{}, controllerApp1App3);
    std::this_thread::sleep_for(5s);
    ASSERT_FALSE(skeleton_1.ffMethodParameter.called);
}
} // namespace method_mismatch

/// @page BT_ServiceInterfaceMismatch_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Skeleton Field and Proxy Field have the same ID but different datatypes**
///
/// **Test Steps**
///     1. Call the test controller so that App2 and App3 subscribe to the offered field.
///     2. App2 and App3 receive the initial value of the field as notification.
///     3. Call the test controller so that App2 and App3 check the received value.
///     4. Call the test controller so that App2 and App3 call the Get method of the field.
///     5. Call the test controller so that App2 and App3 call the Set method of the field.
///
/// **Expected Result:**
///     1. Step 3: App2: Call to GetNewSamples returns a network binding error. App 3: Call to GetNewSamples returns a
///        network binding error.
///     2. Step 4: App2: Call to Get returns a communication stack error. App 3: Call to Get returns a communication
///        stack error.
///     3. Step 5: App2: Call to Set returns a communication stack error. App 3: Call to Set returns a communication
///        stack error.
///
/// @endverbatim
/// @}
namespace field_mismatch
{
TEST_F(BT_ServiceInterfaceMismatch, Field_Mismatch)
{
    TestFieldData_1 fieldData;
    uint8_t i = 0;
    for (auto value = fieldData.values.begin(); value != fieldData.values.end(); ++value)
    {
        *value = i++ % static_cast<uint8_t>(UCHAR_MAX);
    }
    skeleton_1.testField.Update(fieldData);

    sendControlMsgAndCheckResponse(TestControllerMsgs::SubscribeField{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::SubscribeField{}, controllerApp1App3);

    // App2 and App3 will check the received value of the field. It is expected by the test controller, that a
    // result of type Network Binding Error is returned.
    sendControlMsgAndCheckResponse(TestControllerMsgs::GetFieldSamples{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::GetFieldSamples{}, controllerApp1App3);

    // App2 and App3 will check the return value of the method call. It is expected by the test controller, that a
    // result of type Com::12 CommunicationStack Error is returned.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFieldGetter{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFieldGetter{}, controllerApp1App3);

    // App2 and App3 will check the return value of the method call. It is expected by the test controller, that a
    // result of type Com::12 CommunicationStack Error is returned.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFieldSetter{}, controllerApp1App2);
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallFieldSetter{}, controllerApp1App3);
}
} // namespace field_mismatch

/// @page BT_ServiceInterfaceMismatch_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Proxy Method and Skeleton Event have the same ID**
///
/// **Test Steps**
///     1. Call the test controller so that App2 finds service Interface_4.
///     2. App1 offers an event with the same ID like App2 calls a method.
///     3. Call the test controller so that App2 calls the method.
///
/// **Expected Result:**
///     1. A communication stack error on App2 side is expected.
///
/// @endverbatim
/// @}
namespace service_interface_component_mismatch
{
TEST_F(BT_ServiceInterfaceMismatch, service_interface_component_mismatch)
{
    // This request App2 to call a method from client side, which is an event on server side.
    sendControlMsgAndCheckResponse(TestControllerMsgs::CallWrongMethodComponent{}, controllerApp1App2);
}
} // namespace service_interface_component_mismatch

} // namespace bt_serviceInterfaceMismatch
} // namespace binarytests
} // namespace tests
