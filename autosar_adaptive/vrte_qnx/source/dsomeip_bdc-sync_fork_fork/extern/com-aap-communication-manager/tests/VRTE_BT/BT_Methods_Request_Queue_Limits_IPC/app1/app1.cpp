//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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
#include "ara/com/com_error_domain.h"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "com/testing/bt/methodsrequestqueuelimitsipc/imethodapp_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <cstddef>
#include <cstdint>
#include <vector>

#define APP_NAME "/app1" /* unique identifier */
pipc::utils::Semaphore sem{0, false};
using namespace com::testing::bt::methodsrequestqueuelimitsipc::proxy;
using namespace com::testing::bt::methodsrequestqueuelimitsipc;

std::unique_ptr<TestControllerProxyImpl> controllerProxy1;
std::unique_ptr<proxy::IMethodAppProxy> methodApp3Proxy_1;
std::unique_ptr<proxy::IMethodAppProxy> methodApp3Proxy_2;
std::unique_ptr<proxy::IMethodAppProxy> methodApp3Proxy_3;
std::unique_ptr<proxy::IMethodAppProxy> methodApp3Proxy_4;

namespace tests
{
namespace binarytests
{
namespace bt_methodsrequestqueuelimitsipc
{
/// @brief Binary tests for Methods.
/// @page BT_Method_Request_Queue_Limits_IPC
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_METHODS_REQUEST_QUEUE_LIMITS_IPC
///     :id: TS_BT_METHODS_REQUEST_QUEUE_LIMITS_IPC
///     :status: accepted
///     :tests: PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_boundary, test_interface
///
///         **Test Scope**
///             Testing that method call queue limit on server side is 64, and adding more method call requests to the
///             queue will return ComErrC.
///
///         **Test Design**
///             Common Test Steps
///              1. App3 offer IMethodApp3 service and App1 subscribe it.
///              2. Perform method calls from app3 proxy 1, 2, 3 and 4.
///              3. Disconnect app3 proxy 1, after 64 valid calls, invalidating 20 method calls.
///              4. Perform method calls from app3 proxy 4, after 64 valid/invalid calls.
///              5. Process next method call from app3.
///              6. Perform method calls from app3 proxy 4, after freeing 1 slot the method queue.
///
///         .. doxygenpage::  BT_Method_Request_Queue_Limits_IPC_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Method_Request_Queue_Limits_IPC : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::Runtime::GetInstance(APP_NAME);
        controllerProxy1 = GetProxy<TestControllerProxyImpl>(app3IPC_testController_implicit);
        if (controllerProxy1 == nullptr)
        {
            std::cerr << "Could not find test controller proxy for app3!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        controllerProxy1.reset();
        methodApp3Proxy_1.reset();
        methodApp3Proxy_2.reset();
        methodApp3Proxy_3.reset();
        methodApp3Proxy_4.reset();
    }

    bool checkValue(const ara::core::Result<OutputinOut>& result, bool isValue, uint8_t expected)
    {
        if (isValue && result.HasValue())
        {
            auto testValue = result.Value();
            // std::cout << "value = " << (unsigned)testValue.outData << std::endl;
            return testValue.outData == expected;
        }
        else if (!isValue && !result.HasValue())
        {
            // std::cout << "error = " << result.Error() << std::endl;
            return true;
        }
        return false;
    }

    // Helper method to ensure that the method client is connected to method server before doing the testcase
    template<typename TMethod>
    void syncMethod(TMethod& proxyMethod)
    {
        proxyMethod(0U);
        auto controllerRet = controllerProxy1->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::ProcessNextMethodCall{1U});
        ASSERT_TRUE(controllerRet.index() == TestControllerMsgs::kOk);
    }

public:
};
} // namespace fixture

using fixture::BT_Method_Request_Queue_Limits_IPC;

/// @page BT_Method_Request_Queue_Limits_IPC_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Access the result of the method InOut which has an input and output using get()**
///
/// **Test Steps**
///     1. App1 calls the method OnlyOut of App3 thought proxy 1, 20 times, total valid calls 20, total invalid calls 0.
///     2. App1 calls the method OnlyOut of App3 thought proxy 2, 20 times, total valid calls 40, total invalid calls 0.
///     3. App1 calls the method OnlyOut of App3 thought proxy 3, 20 times, total valid calls 60, total invalid calls 0.
///     4. App1 calls the method OnlyOut of App3 thought proxy 4, 4 times, total valid calls 64, total invalid calls 0.
///     5. App1 calls the method OnlyOut of App3 thought proxy 4, 1 more time, after reaching the valid calls counter limit.
///     6. Proxy1 disconnects, total valid calls 44, total invalid calls 20.
///     7. App1 calls the method OnlyOut of App3 thought proxy 4, 1 more time, after reaching the valid calls counter limit.
///     8. App3 handles one method call, total valid calls 43, total invalid calls 20.
///     9. App1 calls the method OnlyOut of App3 thought proxy 4, 1 more time, after freeing the method queue.
///
/// **Expected Result:**
///     1. After filling the queue with 20 calls from each proxy, expect that the 21st call will return
///     ComErrc::kNetworkBindingFailure.
///     2. At step 5, the method call should return ComErrc::kCommunicationStackError.
///     3. At step 7, the method call should return ComErrc::kCommunicationStackError.
///     4. Processing the first 20 calls from proxy one should return a broken promise, since it disconnected
///     5. After proxy 3 process the other calls, all futures should be ready and have values
/// @endverbatim
/// @}
TEST_F(BT_Method_Request_Queue_Limits_IPC, TooManyPendingMethodCalls_nonFF)
{
    auto serviceOffered = controllerProxy1->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::OfferService{});
    ASSERT_TRUE(serviceOffered.index() == TestControllerMsgs::kOk);

    // Find the proxies, each proxy has its own client queue.
    methodApp3Proxy_1 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_1);
    syncMethod(methodApp3Proxy_1->inOut);

    methodApp3Proxy_2 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_2);
    syncMethod(methodApp3Proxy_2->inOut);

    methodApp3Proxy_3 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_3);
    syncMethod(methodApp3Proxy_3->inOut);

    methodApp3Proxy_4 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_4);
    syncMethod(methodApp3Proxy_4->inOut);

    auto counterReset = controllerProxy1->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::ResetCounter{});
    ASSERT_TRUE(counterReset.index() == TestControllerMsgs::kOk);

    std::vector<ara::core::Future<OutputinOut>> futureContainer;

    // Fill the first client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        futureContainer.emplace_back(methodApp3Proxy_1->inOut(static_cast<uint8_t>(i)));
    }
    auto ret_1    = methodApp3Proxy_1->inOut(static_cast<uint8_t>(20));
    auto result_1 = ret_1.GetResult();
    EXPECT_EQ(result_1.HasValue(), false);
    EXPECT_EQ(result_1.Error(), ara::com::ComErrc::kNetworkBindingFailure);

    // Fill the second client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        futureContainer.emplace_back(methodApp3Proxy_2->inOut(static_cast<uint8_t>(i + 20)));
    }

    auto ret_2    = methodApp3Proxy_2->inOut(static_cast<uint8_t>(40));
    auto result_2 = ret_2.GetResult();
    EXPECT_EQ(result_2.HasValue(), false);
    EXPECT_EQ(result_2.Error(), ara::com::ComErrc::kNetworkBindingFailure);

    // Fill the third client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        futureContainer.emplace_back(methodApp3Proxy_3->inOut(static_cast<uint8_t>(i + 40)));
    }

    auto ret_3    = methodApp3Proxy_3->inOut(static_cast<uint8_t>(60));
    auto result_3 = ret_3.GetResult();
    EXPECT_EQ(result_3.HasValue(), false);
    EXPECT_EQ(result_3.Error(), ara::com::ComErrc::kNetworkBindingFailure);

    // The fourth client queue is filled with 4 requests, then the server limit is reached...
    for (std::size_t i = 0; i < 4; ++i)
    {
        futureContainer.emplace_back(methodApp3Proxy_4->inOut(static_cast<uint8_t>(i + 60)));
    }

    // THIS IS THE TESTGOAL: Expect an error as we reached the limit of 64 (0 to 63) pending requests in the server queue
    auto ret_4    = methodApp3Proxy_4->inOut(static_cast<uint8_t>(64));
    auto result_4 = ret_4.GetResult();
    EXPECT_EQ(result_4.HasValue(), false);
    EXPECT_EQ(result_4.Error(), ara::com::ComErrc::kCommunicationStackError);

    methodApp3Proxy_1.reset();
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Expect an error as we reached the limit of 64 pending requests in the server queue, invalidated request stay
    // in the server queue until "called" by processNextMethodCall.
    ret_4    = methodApp3Proxy_4->inOut(static_cast<uint8_t>(65));
    result_4 = ret_4.GetResult();
    EXPECT_EQ(result_4.HasValue(), false);
    EXPECT_EQ(result_4.Error(), ara::com::ComErrc::kCommunicationStackError);

    // Only 64 - 20 = 44 valid ones
    auto processNextMethodCalls = controllerProxy1->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ProcessNextMethodCall{44U});
    ASSERT_TRUE(processNextMethodCalls.index() == TestControllerMsgs::kOk);

    ASSERT_EQ(futureContainer.size(), 64);
    for (size_t i = 0; i < futureContainer.size(); ++i)
    {
        if (i < 20)
        {
            ASSERT_TRUE(checkValue(futureContainer.at(i).GetResult(), false, 0));
        }
        else
        {
            ASSERT_TRUE(checkValue(futureContainer.at(i).GetResult(), true, static_cast<uint8_t>(i)));
        }
    }
}

/// @page BT_Method_Request_Queue_Limits_IPC_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Access the result of the method InOut which has an input and output using get()**
///
/// **Test Steps**
///     1. App1 calls the method onlyInFF of App3 thought proxy 1, 20 times, total valid calls 20, total invalid calls 0.
///     2. App1 calls the method onlyInFF of App3 thought proxy 2, 20 times, total valid calls 40, total invalid calls 0.
///     3. App1 calls the method onlyInFF of App3 thought proxy 3, 20 times, total valid calls 60, total invalid calls 0.
///     4. App1 calls the method onlyInFF of App3 thought proxy 4, 4 times, total valid calls 64, total invalid calls 0.
///     5. App1 calls the method onlyInFF of App3 thought proxy 4, 1 more time, after reaching the valid calls counter limit.
///     6. Proxy1 disconnects, total valid calls 44, total invalid calls 20.
///     7. App1 calls the method onlyInFF of App3 thought proxy 4, 1 more time, after reaching the valid calls counter limit.
///
/// **Expected Result:**
///     1. Processing next method call should not return any errors until the 64th method call is processed.
///     2. Processing the 65th method call should indicate that the server method queue is empty.
///     3. Total count of processed method calls should be 64.
/// @endverbatim
/// @}
TEST_F(BT_Method_Request_Queue_Limits_IPC, TooManyPendingMethodCalls_FF)
{
    auto serviceOffered = controllerProxy1->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::OfferService{});
    ASSERT_TRUE(serviceOffered.index() == TestControllerMsgs::kOk);

    // Find the proxies, each proxy has its own client queue.
    methodApp3Proxy_1 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_1);
    syncMethod(methodApp3Proxy_1->onlyInFF);

    methodApp3Proxy_2 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_2);
    syncMethod(methodApp3Proxy_2->onlyInFF);

    methodApp3Proxy_3 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_3);
    syncMethod(methodApp3Proxy_3->onlyInFF);

    methodApp3Proxy_4 = GetProxy<proxy::IMethodAppProxy>(ipcImplicitInstanceId);
    ASSERT_TRUE(methodApp3Proxy_4);
    syncMethod(methodApp3Proxy_4->onlyInFF);

    auto counterReset = controllerProxy1->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::ResetCounter{});
    ASSERT_TRUE(counterReset.index() == TestControllerMsgs::kOk);

    // Fill the first client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        methodApp3Proxy_1->onlyInFF(static_cast<uint8_t>(i));
    }
    methodApp3Proxy_1->onlyInFF(static_cast<uint8_t>(20));

    // Fill the second client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        methodApp3Proxy_2->onlyInFF(static_cast<uint8_t>(i + 20));
    }

    // Fill the third client queue with 20 requests
    for (std::size_t i = 0; i < 20; ++i)
    {
        methodApp3Proxy_3->onlyInFF(static_cast<uint8_t>(i + 40));
    }

    // The fourth client queue is filled with 4 requests, then the server limit is reached...
    for (std::size_t i = 0; i < 4; ++i)
    {
        methodApp3Proxy_4->onlyInFF(static_cast<uint8_t>(i + 60));
    }

    // THIS IS THE TESTGOAL: Expect an error as we reached the limit of 64 (0 to 63) pending requests in the server
    // queue. The 65th call should not fit in the queue.
    methodApp3Proxy_4->onlyInFF(static_cast<uint8_t>(64));

    methodApp3Proxy_1.reset();
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Expect an error as we reached the limit of 64 pending requests in the server queue, invalidated request stay
    // in the server queue until "called" by processNextMethodCall. So the 66th call should also not fit in the queue.
    methodApp3Proxy_4->onlyInFF(static_cast<uint8_t>(65));

    // Only 64 - 20 = 44 valid requests
    auto processNextMethodCalls = controllerProxy1->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ProcessNextMethodCall{44U});
    ASSERT_TRUE(processNextMethodCalls.index() == TestControllerMsgs::kOk);

    // Expect the 65th method call to indicate that the server method queue is empty and the method wasn't called.
    processNextMethodCalls = controllerProxy1->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ProcessNextMethodCall{0U});

    ASSERT_TRUE(processNextMethodCalls.index() == TestControllerMsgs::kOk);

    // Check the number of processed method calls on the server side (should be 64).
    auto processNextMethodCallsCount = controllerProxy1->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::ProcessNextMethodCallCount{64U});
    ASSERT_TRUE(processNextMethodCallsCount.index() == TestControllerMsgs::kOk);
}

} // namespace bt_methodsrequestqueuelimitsipc
} // namespace binarytests
} // namespace tests
