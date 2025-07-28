// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// Below line enables verbose logging for this test app
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h" // TODO is this the correct include path ??
#include "com/bosch/vrte/com/it/method/imethodapp1_skeleton.h"
#include "com/bosch/vrte/com/it/method/imethodapp3_proxy.h"
#include "com/bosch/vrte/com/it/method/imethodmaxslots_proxy.h"
#include "com/bosch/vrte/com/it/method/imethodprocessingmode_proxy.h"
#include "com/testing/testcontroller_proxy.h"
#include "utils_new.h"

#include "gmock/gmock-matchers.h"
#include "gtest/gtest.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <thread>

#define APP_NAME "/app1" /* unique identifier */
using namespace com::bosch::vrte::com::it::method;

namespace tests
{
namespace binarytests
{
namespace bt_methods
{
namespace
{
/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

MethodResult MtdResult;
pipc::utils::Semaphore sem{0, false};
const std::chrono::seconds timeout{100};
const std::chrono::milliseconds delayTime{100};

class IMethodApp1SkeletonImpl : public skeleton::IMethodApp1Skeleton
{
public:
    ~IMethodApp1SkeletonImpl()
    {
    }

    IMethodApp1SkeletonImpl(const ara::com::InstanceIdentifier& f_instance) : skeleton::IMethodApp1Skeleton(f_instance)
    {
    }

    /* deployed someip method */
    void MethodApp1CalledFromAppX(const MethodResult iResult) override
    {
        INFO_PRINTF("------------------Method-MethodCalled----------------- \n");
        INFO_PRINTF("Result: %d", iResult.result);
        MtdResult.result = iResult.result;
        sem.post();
    }
};

/// @brief app3 method proxies.
std::unique_ptr<proxy::IMethodApp3Proxy> methodApp3Proxy;
} // namespace

/// @brief Binary tests for Methods.
/// @page BT_Methods
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_METHODS
///     :id: TS_BT_METHODS
///     :status: accepted
///     :tests: SWS_CM_EXT_00191_1, SWS_CM_EXT_00193_1, SWS_CM_EXT_00195_1, SWS_CM_EXT_00196_1, SWS_CM_EXT_10297_1,
///             SWS_CM_EXT_10301, SWS_CM_EXT_10303_1, SWS_CM_EXT_10411,
///             SWS_CM_EXT_10414_1, SWS_CM_EXT_10446, SWS_CM_EXT_10600, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based, test_boundary
///
///         **Test Scope**
///             Testing that method communication via UDP is working correctly.
///
///         **Test Design**
///             Common Test Steps
///              1. App3 offer IMethodApp3 service and App1 subscribe it
///              2. App1 offer IMethodApp1 service and App3 subscribe it
///
///             In addition it uses different @size annotations for method configuration to check that samples are
///             allocated without errors or exceptions and different @maxslots values to check for the samplepool behaviour.
///
///         .. doxygenpage:: BT_METHODS_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_METHODS : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        // Initialize runtime
        ara::Runtime::GetInstance(APP_NAME);
        INFO_PRINTF("IMethodApp1Skeleton - OfferService");
        static IMethodApp1SkeletonImpl IMethodApp1Skeleton(IMethodApp1Instance);
        IMethodApp1Skeleton.OfferService();

        // Problem #48668
        for (int i = 0; i < 100; i++)
        {
            INFO_PRINTF("IMethodApp3Proxy - GetProxy(%d)", i);
            methodApp3Proxy = GetProxy<proxy::IMethodApp3Proxy>(IMethodApp3Instance);
            ASSERT_FALSE(methodApp3Proxy == nullptr);
        }

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        ASSERT_FALSE(testControllerProxy == nullptr);
    }

    static void TearDownTestSuite()
    {
        methodApp3Proxy.reset();
        testControllerProxy.reset();
    }

    void SetUp() override
    {
        MtdResult.result = MethodKind::kDefault;
    }

    template<typename MethodOut>
    void testMethodMaxSlots(ara::com::ProxyMethod<MethodOut, uint8_t>& isEvenMethod, uint8_t slotsCnt)
    {
        // Although we can create a samplepool with the configured value, the maxslots is still limited
        slotsCnt = std::min(slotsCnt, static_cast<uint8_t>(pipc::PIPC_MAX_CONCURRENT_CLIENT_REQUESTS));

        // Make a single call and wait for a reply so we know that the method client and server are connected
        auto syncFuture = isEvenMethod(0U);
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ProcessMethodMaxSlots{});
        ASSERT_EQ(syncFuture.get().even, true);

        // Keep method replies which are blocked because of kPoll
        std::vector<ara::core::Future<MethodOut>> methodFutures;
        for (uint8_t i = 0U; i < slotsCnt; ++i)
        {
            methodFutures.push_back(isEvenMethod(i));
        }

        // The next method call should fail because no more slots available
        auto invalidFuture    = isEvenMethod(0U);
        auto invalidFutureRet = invalidFuture.GetResult();
        EXPECT_TRUE(invalidFutureRet.CheckError(ara::com::ComErrc::kNetworkBindingFailure));

        // Check the expected values by unblocking with ProcessNextMethodCall
        for (uint8_t i = 0U; i < slotsCnt; ++i)
        {
            testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ProcessMethodMaxSlots{});
            auto futureRet = methodFutures[i].GetResult();
            ASSERT_TRUE(futureRet.HasValue());
            EXPECT_EQ(futureRet.Value().even, !(i % 2));
        }
    }

    void testMethodConcurrentProcessing(enum ProcessingMode mode, ara::com::InstanceIdentifier& instance)
    {
        bool isResponseReceive{false};
        pipc::utils::Semaphore sem1{0, false};
        pipc::utils::Semaphore sem2{0, false};

        // Make App3 send the OfferService
        auto callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::OfferService{mode});
        ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

        auto methodProcessingModeProxy = GetProxy<proxy::IMethodProcessingModeProxy>(instance);
        ASSERT_FALSE(methodProcessingModeProxy == nullptr);

        // Make App3 delay the sending of the response to the first inOutUint8 method call
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{true});
        sem.waitFor(timeout);
        EXPECT_EQ(MtdResult.result, MethodKind::kResponseDelay);

        // Wait for a while as the method request cannot be sent until the connection is established
        std::this_thread::sleep_for(delayTime);

        // Call the inOutUint8 method twice
        auto future1 = methodProcessingModeProxy->inOutUint8(1);
        future1.then([&isResponseReceive, &sem1](ara::core::Future<OutputinOutUint8> l_result) {
            EXPECT_TRUE(isResponseReceive);
            OutputinOutUint8 l_output = l_result.get();
            EXPECT_EQ(1, l_output.outData);
            sem1.post();
        });

        auto future2 = methodProcessingModeProxy->inOutUint8(2);
        future2.then([&isResponseReceive, &sem2](ara::core::Future<OutputinOutUint8> l_result) {
            EXPECT_FALSE(isResponseReceive);
            isResponseReceive         = true;
            OutputinOutUint8 l_output = l_result.get();
            EXPECT_EQ(2, l_output.outData);
            sem2.post();
        });

        EXPECT_TRUE(sem2.waitFor(timeout));

        // Make App3 send the response for the first inOutUint8 method
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{false});
        sem.waitFor(timeout);
        EXPECT_EQ(MtdResult.result, MethodKind::kResponseDelay);

        EXPECT_TRUE(sem1.waitFor(timeout));

        // Make App3 send the StopOfferService
        callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::StopOfferService{mode});
        EXPECT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

        EXPECT_TRUE(WaitForServiceUnavailable<proxy::IMethodProcessingModeProxy>(instance, timeout));
    }
};
} // namespace fixture

using fixture::BT_METHODS;

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Access the result of the method InOut which has an input and output using get()**
///
/// **Test Steps**
///     1. App1 calls the method InOut of App3 known data
///     2. App3 uses the method InOut to invert the input data and send it back
///     3. App1 verifies the sent data from App3
///     4. App3 calls a Method of App1
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00192, SWS_CM_EXT_10303_1, SWS_CM_EXT_10414_1]}
/// @}
namespace methodinout
{
TEST_F(BT_METHODS, MethodInOut_Get)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOut()\n");

    // Zero will be casted to the scoped enum: TestObject_Method within app3's method
    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }

    auto l_future = methodApp3Proxy->InOut(l_input);

    INFO_PRINTF("Get the future using Get()");
    OutputInOut l_output = l_future.get();
    INFO_PRINTF("Future returned");
    for (uint32_t i = 0, end = sizeof(l_output.odataMtd.Data); i < end; i++)
    {
        uint8_t tmp = static_cast<uint8_t>(~(i % 255));
        ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
    }

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOut{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOut);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Use is_ready () to poll if the call to the method InOut with input and output has finished**
///
/// **Test Steps**
///     1. App1 calls the method InOut of App3 known data
///     2. App3 uses the method InOut to invert the input data and send it back
///     3. App1 verifies the sent data from App3
///     4. App3 calls a Method of App1
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00193_1]}
/// @}
TEST_F(BT_METHODS, MethodInOut_Is_Ready)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOut()\n");

    // Zero will be casted to the scoped enum: TestObject_Method within app3's method
    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }

    auto l_future = methodApp3Proxy->InOut(l_input);

    INFO_PRINTF("after wait_for() 30s, Get the future if is_ready");

    l_future.wait_for(30s);
    if (l_future.is_ready() == true)
    {
        OutputInOut l_output = l_future.get();
        INFO_PRINTF("Future returned");
        for (uint32_t i = 0, end = sizeof(l_output.odataMtd.Data); i < end; i++)
        {
            uint8_t tmp = static_cast<uint8_t>(~(i % 255));
            ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
        }
    }

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOut{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOut);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Exceptionless access the result of the method InOut which has an input and output using GetResult()**
///
/// **Test Steps**
///     1. App1 calls the method InOut of App3 known data
///     2. App3 uses the method InOut to invert the input data and send it back
///     3. App1 verifies the sent data from App3
///     4. App3 calls a Method of App1
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00195_1]}
/// @}
TEST_F(BT_METHODS, MethodInOut_GetResult)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOut()\n");

    // Zero will be casted to the scoped enum: TestObject_Method within app3's method
    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }

    auto l_future = methodApp3Proxy->InOut(l_input);
    auto l_result = l_future.GetResult();

    INFO_PRINTF("Get the future using GetResult()");
    // ara::core::Result<OutputInOut, ara::core::ErrorCode> res = l_future.GetResult();
    if (l_result.HasValue())
    {
        OutputInOut l_output = l_result.Value();
        INFO_PRINTF("Future returned");
        for (uint32_t i = 0, end = sizeof(l_output.odataMtd.Data); i < end; i++)
        {
            uint8_t tmp = static_cast<uint8_t>(~(i % 255));
            ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
        }
    }

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOut{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOut);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Access the result of the method InOutStruct (which has an input and output of datatype struct without
/// members) using get()**
///
/// **Test Steps**
///     1. App1 calls the method InOutStruct of App3
///     2. App3 uses the method InOutStruct to send back the input data
///     3. App1 verifies the sent data from App3
///     4. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00195_1]}
/// @}
TEST_F(BT_METHODS, MethodInOutStruct_Get)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOutStruct()\n");

    EmptyStruct l_input;
    auto l_future = methodApp3Proxy->InOutStruct(l_input);

    INFO_PRINTF("Get the future using Get()");
    OutputInOutStruct l_output = l_future.get();
    INFO_PRINTF("Future returned");
    EXPECT_EQ(sizeof(l_output.odataMtd), 1);

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOutStruct{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOutStruct);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get notification when the result of method InOut is available which has an input and output using then()**
///
/// **Test Steps**
///     1. App1 calls the method InOut of App3 known data
///     2. App3 uses the method InOut to invert the input data and send it back
///     3. App1 verifies the sent data from App3
///     4. App3 calls a Method of App1
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00197]}
/// @}
TEST_F(BT_METHODS, MethodInOut_Then)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOut()\n");

    // Zero will be casted to the scoped enum: TestObject_Method within app3's method
    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }

    auto l_future = methodApp3Proxy->InOut(l_input);

    // ToDo: Add a "try catch" block for future.get()
    l_future.then([](ara::core::Future<OutputInOut> l_result) {
        INFO_PRINTF("Get the future using Then()");
        OutputInOut l_output = l_result.get();
        INFO_PRINTF("Future returned");
        for (uint32_t i = 0, end = sizeof(l_output.odataMtd.Data); i < end; i++)
        {
            uint8_t tmp = static_cast<uint8_t>(~(i % 255));
            ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
        }
    });

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOut{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOut);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get notification when the result of method InOutU8 is available which has an input and output using
/// then() with uint8_t(different type input and output)**
///
/// **Test Steps**
///     1. App1 calls the method InOutU8 of App3 known data
///     2. App3 uses the method InOutU8 to invert the input data and send it back
///     3. App1 verifies the sent data from App3
///     4. App3 calls a Method of App1
///     5. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00197]}
/// @}
TEST_F(BT_METHODS, MethodInOutU8_Then)
{
    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOutU8()\n");

    auto l_future = methodApp3Proxy->InOutU8(MethodKind::kInOutU8);

    // ToDo: Add a "try catch" block for future.get()
    l_future.then([](ara::core::Future<OutputInOutU8> l_result) {
        INFO_PRINTF("Get the future using Then()");
        OutputInOutU8 l_output = l_result.get();
        INFO_PRINTF("Future returned");
        ASSERT_EQ(MethodKind::kInOutU8, l_output.odataMtd);
    });

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Check result of app1's method call from app3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOutU8{});
    // Wait for a successful output
    INFO_PRINTF("Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOutU8);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Access the result of the method InOutStructTlv using get()**
///
/// **Test Steps**
///     1. App1 calls the method InOutStructTlv of App3
///     2. App3 uses the method InOutStructTlv to send back the input data
///     3. App1 verifies the sent data from App3
///     4. App1 verifies if the call of App3 happened
///
/// **Expected Result:**
///     1. The received data of App1 is correct
///     2. App3's method is called from App1
/// @endverbatim
/// @ID{[SWS_CM_EXT_00195_1]}
/// @}
TEST_F(BT_METHODS, MethodInOutStructTlv_Get)
{
    INFO_PRINTF("---------------- Methods -----------------\n");
    INFO_PRINTF("Calling InOutStructTlv()\n");

    StructTlv l_input{ara::core::Optional<uint16_t>(0x3412),
                      ara::core::Optional<ara::core::String>({"This is a test string!"}),
                      ara::core::Optional<ara::core::Vector<uint16_t>>(ara::core::Vector<uint16_t>(7, 0x3333U))};
    auto l_future = methodApp3Proxy->InOutStructTlv(l_input);

    INFO_PRINTF("Getting the future using Get()\n");
    OutputInOutStructTlv l_output = l_future.get();
    INFO_PRINTF("Future returned\n");

    if (l_output.outStructTlv.a.has_value())
    {
        ASSERT_TRUE(l_input.a.has_value());
        ASSERT_EQ(*l_output.outStructTlv.a, *l_input.a);
    }

    if (l_output.outStructTlv.b.has_value())
    {
        ASSERT_TRUE(l_input.b.has_value());
        ASSERT_EQ(*l_output.outStructTlv.b, *l_input.b);
    }

    if (l_output.outStructTlv.c.has_value() && !l_output.outStructTlv.c->empty())
    {
        ASSERT_TRUE(l_input.c.has_value());
        ASSERT_FALSE(l_input.c->empty());
        EXPECT_THAT(*l_output.outStructTlv.c, testing::ElementsAreArray(*l_input.c));
    }

    INFO_PRINTF("---------------------Methods--------------------- \n");
    INFO_PRINTF("Checking the result of App1's method call from App3\n");

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InOutStructTlv{});
    INFO_PRINTF("Waiting for a successful result\n");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInOutStructTlv);
    INFO_PRINTF("---------------- Methods End -----------------\n");
}
} // namespace methodinout

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The Method has only an input**
///
/// **Test Steps**
///     1. App1 calls the method OnlyIn of App3 with known data as input
///     2. App3 verifies the input data
///     3. App3 calls a Method of App1 if the data transmission was successful
///
/// **Expected Result:**
///     1. App3's method is called from App1
/// @endverbatim
/// @}
namespace methodin
{
TEST_F(BT_METHODS, MethodOnlyInput)
{
    INFO_PRINTF("Call OnlyIn of AppX\n");

    // Zero will be casted to the scoped enum: TestObject_Method within app3's method
    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }

    methodApp3Proxy->OnlyIn(l_input);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::In{});
    // Wait for a successful output
    INFO_PRINTF("FromApp1: - Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kIn);
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The Method has only an input with uint8_t(different type input)**
///
/// **Test Steps**
///     1. App1 calls the method OnlyInU8 of App3 with known data as input
///     2. App3 verifies the input data
///     3. App3 calls a Method of App1 if the data transmission was successful
///
/// **Expected Result:**
///     1. App3's method is called from App1
/// @endverbatim
/// @}
TEST_F(BT_METHODS, MethodOnlyInU8)
{
    INFO_PRINTF("Call OnlyInU8 of AppX\n");
    methodApp3Proxy->OnlyInU8(MethodKind::kInU8);

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::InU8{});
    // Wait for a successful output
    INFO_PRINTF("FromApp1: - Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kInU8);
    INFO_PRINTF("---------Methods End--------------------- \n");
}
} // namespace methodin

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The Method has only an output**
///
/// **Test Steps**
///     1. App1 calls the method OnlyOut of App3
///     2. App3 sends known data to App1
///
/// **Expected Result:**
///     1. The received data of App1 is correct
/// @endverbatim
/// @}
namespace methodout
{
TEST_F(BT_METHODS, MethodOnlyOutput)
{
    INFO_PRINTF("-----------------Methods------------------\n");

    auto l_future = methodApp3Proxy->OnlyOut();

    OutputOnlyOut l_output = l_future.get();
    for (uint32_t i = 0u, end = sizeof(l_output.odataMtd.Data); i < end; i++)
    {
        uint8_t tmp = static_cast<uint8_t>(~(i % 255));
        ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
    }
    INFO_PRINTF("---------Methods End--------------------- \n");
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The Method has only an output with uint8_t(different type output)**
///
/// **Test Steps**
///     1. App1 calls the method OnlyOutU8 of App3
///     2. App3 sends known data to App1
///
/// **Expected Result:**
///     1. The received data of App1 is correct
/// @endverbatim
/// @}
TEST_F(BT_METHODS, MethodOnlyOutputU8)
{
    INFO_PRINTF("-----------------Methods------------------\n");

    auto l_future = methodApp3Proxy->OnlyOutU8();

    OutputOnlyOutU8 l_output = l_future.get();
    ASSERT_EQ(MethodKind::kOutU8, l_output.odataMtd);
    INFO_PRINTF("---------Methods End--------------------- \n");
}
} // namespace methodout

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The Method has only an input**
///
/// **Test Steps**
///     1. App1 calls the method VoidMethod of App3.
///     2. App3 set promise and send the future.
///
/// **Expected Result:**
///     1. App3's method is called from App1 and returned future is set.
/// @endverbatim
/// @}
namespace methodvoidout
{
TEST_F(BT_METHODS, MethodVoidReturn)
{
    INFO_PRINTF("Call VoidMethod of AppX\n");

    auto l_future = methodApp3Proxy->VoidMethod();

    ASSERT_EQ(l_future.wait_for(5s), ara::core::future_status::kReady);
    EXPECT_TRUE(l_future.GetResult().HasValue());

    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::VoidRetMethod{});
    // Wait for a successful output
    INFO_PRINTF("FromApp1: - Wait for a successful result");
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kVoidRetMethod);
    INFO_PRINTF("---------Methods End--------------------- \n");
}
} // namespace methodvoidout

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MaxSlots configuration for Methods**
///
/// **Test Steps**
///     #. App3 offers a skeleton with mode kPoll.
///     #. App1 finds the offered service.
///     #. For each method App1 calls the method the maxslots configured number of times.
///     #. App1 checks that the next call returns an invalid future because samplepool is empty.
///     #. App1 requests the App3 to call skeleton ProcessNextMethodCall.
///     #. App1 checks that the method calls were successful.
///
/// **Expected Result:**
///     #. The configured maxslots work as expected.
/// @endverbatim
/// @}
namespace methodmaxslots
{
TEST_F(BT_METHODS, MethodMaxSlots)
{
    auto methodMaxSlotsProxy = GetProxy<proxy::IMethodMaxSlotsProxy>(IMethodMaxSlotsInstance);
    ASSERT_FALSE(methodMaxSlotsProxy == nullptr);

    testMethodMaxSlots(methodMaxSlotsProxy->isEven_19slots, 19U);
    testMethodMaxSlots(methodMaxSlotsProxy->isEven_20slots, 20U);
    testMethodMaxSlots(methodMaxSlotsProxy->isEven_21slots, 21U);
}
} // namespace methodmaxslots

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Processing mode of service method is polling**
///
/// **Test Steps**
///     #. App3 sends OfferService from the kPoll mode skeleton.
///     #. App1 sends FindService.
///     #. App1 calls the inOutUint8 method of App3 twice.
///     #. App3 calls ProcessNextMethodCall twice.
///     #. App1 receives the response of inOutUint8 method twice.
///     #. App3 sends StopOfferService.
///
/// **Expected Result:**
///     #. The return value of ProcessNextMethodCall is true for the first call and false for the second call.
///     #. App1 receives the response of the first inOutUint8 method, and then receives the response of the second
///        inOutUint8 method.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10411]}
/// @}
namespace methodprocessingmode
{
TEST_F(BT_METHODS, MethodProcessingModePoll)
{
    bool isResponseReceive{false};
    pipc::utils::Semaphore sem1{0, false};
    pipc::utils::Semaphore sem2{0, false};

    // Make App3 send the OfferService
    auto callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::OfferService{kPoll});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    auto methodProcessingModeProxy = GetProxy<proxy::IMethodProcessingModeProxy>(pollModeInstance);
    ASSERT_FALSE(methodProcessingModeProxy == nullptr);

    // Wait for a while as the method request cannot be sent until the connection is established
    std::this_thread::sleep_for(delayTime);

    // Call the inOutUint8 method twice
    auto future1 = methodProcessingModeProxy->inOutUint8(1);
    future1.then([&isResponseReceive, &sem1](ara::core::Future<OutputinOutUint8> l_result) {
        EXPECT_FALSE(isResponseReceive);
        isResponseReceive         = true;
        OutputinOutUint8 l_output = l_result.get();
        EXPECT_EQ(1, l_output.outData);
        sem1.post();
    });

    auto future2 = methodProcessingModeProxy->inOutUint8(2);
    future2.then([&isResponseReceive, &sem2](ara::core::Future<OutputinOutUint8> l_result) {
        EXPECT_TRUE(isResponseReceive);
        OutputinOutUint8 l_output = l_result.get();
        EXPECT_EQ(2, l_output.outData);
        sem2.post();
    });

    // Wait for a while to prevent the execution of the test controller method before the processing of the inOutUint8
    // method in App3
    std::this_thread::sleep_for(delayTime);

    // Make App3 call ProcessNextMethodCall twice
    callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ProcessNextMethodCall{});
    EXPECT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    EXPECT_TRUE(sem1.waitFor(timeout));
    EXPECT_TRUE(sem2.waitFor(timeout));

    // Make App3 send the StopOfferService
    callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::StopOfferService{kPoll});
    EXPECT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    EXPECT_TRUE(WaitForServiceUnavailable<proxy::IMethodProcessingModeProxy>(pollModeInstance, timeout));
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Processing mode of service method is event-driven (concurrent)**
///
/// **Test Steps**
///     #. App3 sends OfferService from the kEvent mode skeleton.
///     #. App1 sends FindService.
///     #. App1 calls the inOutUint8 method of App3 twice.
///     #. App3 processes the two inOutUint8 method requests. Execution of the first inOutUint8 method is delayed.
///     #. App1 receives the response of inOutUint8 method twice.
///     #. App3 sends StopOfferService.
///
/// **Expected Result:**
///     #. App1 receives the response of the first inOutUint8 method after receiving the response of the second
///        inOutUint8 method.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10411]}
/// @}
TEST_F(BT_METHODS, MethodProcessingModeEvent)
{
    testMethodConcurrentProcessing(kEvent, eventModeInstance);
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Processing mode of service method is event-driven (sequential)**
///
/// **Test Steps**
///     #. App3 sends OfferService from the kEventSingleThread mode skeleton.
///     #. App1 sends FindService.
///     #. App1 calls the inOutUint8 method of App3 twice.
///     #. App3 processes the two inOutUint8 method requests. Execution of the first inOutUint8 method is delayed.
///     #. App1 receives the response of inOutUint8 method twice.
///     #. App3 sends StopOfferService.
///
/// **Expected Result:**
///     #. App1 receives the response of the first inOutUint8 method, and then receives the response of the second
///        inOutUint8 method.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10411]}
/// @}
TEST_F(BT_METHODS, MethodProcessingModeEventSingleThread)
{
    bool isResponseReceive{false};
    pipc::utils::Semaphore sem1{0, false};
    pipc::utils::Semaphore sem2{0, false};

    // Make App3 send the OfferService
    auto callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::OfferService{kEventSingleThread});
    ASSERT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    auto methodProcessingModeProxy = GetProxy<proxy::IMethodProcessingModeProxy>(eventSingleThreadModeInstance);
    ASSERT_FALSE(methodProcessingModeProxy == nullptr);

    // Make App3 delay the sending of the response to the first inOutUint8 method call
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{true});
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kResponseDelay);

    // Wait for a while as the method request cannot be sent until the connection is established
    std::this_thread::sleep_for(delayTime);

    // Call the inOutUint8 method twice
    auto future1 = methodProcessingModeProxy->inOutUint8(1);
    future1.then([&isResponseReceive, &sem1](ara::core::Future<OutputinOutUint8> l_result) {
        EXPECT_FALSE(isResponseReceive);
        isResponseReceive         = true;
        OutputinOutUint8 l_output = l_result.get();
        EXPECT_EQ(1, l_output.outData);
        sem1.post();
    });

    auto future2 = methodProcessingModeProxy->inOutUint8(2);
    future2.then([&isResponseReceive, &sem2](ara::core::Future<OutputinOutUint8> l_result) {
        EXPECT_TRUE(isResponseReceive);
        OutputinOutUint8 l_output = l_result.get();
        EXPECT_EQ(2, l_output.outData);
        sem2.post();
    });

    // Wait for a while to prevent the execution of the test controller method before the processing of the inOutUint8
    // method in App3
    std::this_thread::sleep_for(delayTime);

    // Make App3 send the response for the first inOutUint8 method
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{false});
    sem.waitFor(timeout);
    EXPECT_EQ(MtdResult.result, MethodKind::kResponseDelay);

    EXPECT_TRUE(sem1.waitFor(timeout));
    EXPECT_TRUE(sem2.waitFor(timeout));

    // Make App3 send the StopOfferService
    callActionRet = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::StopOfferService{kEventSingleThread});
    EXPECT_TRUE(callActionRet.get<TestControllerMsgs::MsgReply>().errorCode == 0);

    EXPECT_TRUE(WaitForServiceUnavailable<proxy::IMethodProcessingModeProxy>(eventSingleThreadModeInstance, timeout));
}

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Processing mode of service method is not specified (default)**
///
/// **Test Steps**
///     #. App3 sends OfferService from the skeleton without specifying the processing mode.
///     #. App1 sends FindService.
///     #. App1 calls the inOutUint8 method of App3 twice.
///     #. App3 processes the two inOutUint8 method requests. Execution of the first inOutUint8 method is delayed.
///     #. App1 receives the response of inOutUint8 method twice.
///     #. App3 sends StopOfferService.
///
/// **Expected Result:**
///     #. App1 receives the response of the first inOutUint8 method after receiving the response of the second
///        inOutUint8 method.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10411]}
/// @}
TEST_F(BT_METHODS, MethodProcessingModeDefault)
{
    testMethodConcurrentProcessing(kDefault, defaultModeInstance);
}
} // namespace methodprocessingmode

/// @page BT_METHODS_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Destroying Promise instance by ServiceProxy destructor**
///
/// **Test Steps**
///     #. App1 calls the InOutU8 method of App3, which returns a Future.
///     #. App1 destructs the ServiceProxy before App3 returns the response of the InOutU8 method.
///     #. App1 verifies the result of the Future.
///     #. App3 returns the response of the InOutU8 method.
///     #. App1 creates a new proxy.
///     #. App1 calls the InOut method of App3.
///
/// **Expected Result:**
///     #. After calling the InOutU8 method, the state of the Future is not ready.
///     #. After destructing the proxy, the state of the Future becomes ready.
///     #. The result of the Future has a domain of ara::core::FutureErrorDomain and a value of broken_promise.
///     #. After creating a new proxy, the InOut method works correctly.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10446]}
/// @}
namespace methodproxydestruct
{
TEST_F(BT_METHODS, MethodProxyDestruct)
{
    // Make App3 delay the sending of the response
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{true});
    // Wait for a successful output
    sem.waitFor(timeout);
    ASSERT_EQ(MtdResult.result, MethodKind::kResponseDelay);

    // Call the InOutU8 method
    auto inOutU8future = methodApp3Proxy->InOutU8(MethodKind::kInOutU8);
    ASSERT_FALSE(inOutU8future.is_ready());

    // Destructs the ServiceProxy
    methodApp3Proxy.reset();
    ASSERT_TRUE(inOutU8future.is_ready());

    // Verify the result of the Future
    ara::core::ErrorCode result = inOutU8future.GetResult().Error();
    ASSERT_EQ(ara::core::future_errc::broken_promise, result);
    ASSERT_EQ(ara::core::FutureErrorDomain().Id(), result.Domain().Id());

    // Make App3 send the response
    testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::ResponseDelay{false});
    // Wait for a successful output
    sem.waitFor(timeout);
    ASSERT_EQ(MtdResult.result, MethodKind::kResponseDelay);

    INFO_PRINTF("IMethodApp3Proxy - GetProxy");
    methodApp3Proxy = GetProxy<proxy::IMethodApp3Proxy>(IMethodApp3Instance);
    ASSERT_FALSE(methodApp3Proxy == nullptr);

    INFO_PRINTF("-----------------Methods------------------\n");
    INFO_PRINTF("Call InOut()\n");

    DataMessage l_input;
    for (uint32_t i = 0, end = sizeof(l_input.Data); i < end; i++)
    {
        l_input.Data[i] = static_cast<uint8_t>(i % 255);
    }
    auto l_future = methodApp3Proxy->InOut(l_input);

    INFO_PRINTF("Get the future using Get()");
    OutputInOut l_output = l_future.get();
    INFO_PRINTF("Future returned");
    for (uint32_t i = 0, end = sizeof(l_output.odataMtd.Data); i < end; i++)
    {
        uint8_t tmp = static_cast<uint8_t>(~(i % 255));
        ASSERT_EQ(tmp, l_output.odataMtd.Data[i]);
    }

    INFO_PRINTF("---------Methods End--------------------- \n");
}
} // namespace methodproxydestruct

} // namespace bt_methods
} // namespace binarytests
} // namespace tests
