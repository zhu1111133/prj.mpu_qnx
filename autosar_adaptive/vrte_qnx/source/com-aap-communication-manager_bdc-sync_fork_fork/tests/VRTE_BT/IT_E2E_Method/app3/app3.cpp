//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "ac3log/simplelogger.hpp"
#include "com/bosch/vrte/com/it/e2e_method_void_input/ie2emethodvoidinput_proxy.h"
#include "com/bosch/vrte/com/it/e2emethod/ie2emethod_proxy.h"
#include "utils.h"

#include "gtest/gtest.h"

#if defined(MACHINE_ID) && defined(APP_ID)
#    define CREATE_MQ_HELPER(MACHINE_ID, APP_ID) "/app3_" #    MACHINE_ID "_" #    APP_ID
#    define CREATE_MQ_NAME(MACHINE_ID, APP_ID) CREATE_MQ_HELPER(MACHINE_ID, APP_ID)
#    define MQ_APP_NAME CREATE_MQ_NAME(MACHINE_ID, APP_ID) // unique identifier
#else
#    define MQ_APP_NAME "/subscriber" // unique identifier
#endif

namespace it_method = com::bosch::vrte::com::it::e2emethod;
using namespace com::bosch::vrte::com::it::e2e_method_void_input;
using namespace std::chrono_literals;

/// @defgroup BT_E2E_Method_tests E2E Method tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_E2E_Method
///     :id: TS_BT_E2E_Method
///     :status: accepted
///     :tests: SWS_CM_EXT_90458_1, SWS_CM_EXT_10464_1, SWS_CM_EXT_90459_1, SWS_CM_EXT_90463_1,
///             SWS_CM_EXT_90465_1, SWS_CM_EXT_10465_1, SWS_CM_EXT_90482_1, SWS_CM_EXT_90476_1, SWS_CM_EXT_90477_1,
///             SWS_CM_EXT_90484_1, SWS_CM_EXT_90461, SWS_CM_EXT_90478, SWS_CM_EXT_10473_1, PRS_E2E_EXT_00828_00001,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that request&response with E2E protection via UDP is working correctly.
///
///         .. doxygengroup:: BT_E2E_Method_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_E2E_Method : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        log_init();
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);
        srand(static_cast<unsigned int>(time(NULL)));
    }

    void SetUp() override
    {
        GetE2EStateMachineStateCount = 0;
    }

    template<typename ProxyMethod>
    void callProxyMethod(ProxyMethod& Method)
    {
        uint32_t stringSize = (rand() % 100) + 1;
        string l_proxyArg(stringSize, 'A');
        INFO_PRINTF("%s: Calling method with a string of size: %d", MQ_APP_NAME, stringSize);
        ara::core::Future<it_method::OutputCalculateStringSize> l_future = Method(l_proxyArg);
        l_future.then([&Method, stringSize, this](ara::core::Future<it_method::OutputCalculateStringSize> l_return) {
            uint32_t returnValue = l_return.get().StringSize;
            INFO_PRINTF("%s: Received response with value: %d -- expecting: %d", MQ_APP_NAME, returnValue, stringSize);
            EXPECT_EQ(returnValue, stringSize);

            ara::com::e2e::SMState smstate = Method.GetE2EStateMachineState();
            INFO_PRINTF("smstate: %d GetE2EStateMachineStateCount: %d",
                        smstate,
                        GetE2EStateMachineStateCount.load(std::memory_order_relaxed));
            if (GetE2EStateMachineStateCount < 5)
            {
                EXPECT_TRUE(smstate == ara::com::e2e::SMState::kInit);
            }
            else
            {
                EXPECT_TRUE(smstate == ara::com::e2e::SMState::kValid);
            }
            GetE2EStateMachineStateCount++;
        });
    }

    void prepareProxy(std::unique_ptr<it_method::proxy::IE2EMethodProxy>& proxy, ara::com::InstanceIdentifier id)
    {
        INFO_PRINTF("IE2EMethodProxy (Instance ID : %s) - FindProxyInTime", id.ToString().data());
        proxy.reset(FindProxyInTime<it_method::proxy::IE2EMethodProxy>(id, 30));
        ASSERT_FALSE(proxy == nullptr);

        proxy->NotifyE2EErrorHandlerCalled.Subscribe(1);

        INFO_PRINTF("IE2EMethodProxy (Instance ID : %s) - Wait for successful subscription", id.ToString().data());
        waitForEventSubscription(proxy->NotifyE2EErrorHandlerCalled);
    }

    void callMethodAndCheckData(std::unique_ptr<it_method::proxy::IE2EMethodProxy>& proxy)
    {
        ara::com::e2e::SMState smstate = proxy->CalculateStringSize.GetE2EStateMachineState();
        EXPECT_EQ(smstate, ara::com::e2e::SMState::kNoData);

        uint32_t nrOfCalls = 5;
        uint8_t loopcount  = 0;
        while (nrOfCalls > 0)
        {
            try
            {
                callProxyMethod(proxy->CalculateStringSize);
            }
            catch (...)
            {
                INFO_PRINTF("%s: Something went wrong and an exception was thrown", MQ_APP_NAME);
                ASSERT_FALSE(true);
            }
            nrOfCalls--;
        }

        while (GetE2EStateMachineStateCount != 5 && loopcount < 100)
        {
            loopcount++;
            std::this_thread::sleep_for(std::chrono::milliseconds(100u));
        }
        EXPECT_EQ(GetE2EStateMachineStateCount, 5);
    }
    std::atomic<uint32_t> GetE2EStateMachineStateCount{0};
    const uint32_t timeout_{10};
};

/// @addtogroup BT_E2E_Method_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the request&response method with E2E protection whose method mode is Poll**
///
/// **Test Steps**
///     1. App3 finds the services provided by App1 and subscribes to events of it.
///     2. App1 calls ProcessNextMethodCall with empty method queue.
///     3. App1 sends the arguments of invoked E2EErrorHandler by an event to App3.
///     4. App3 verifies the data received by event.
///     5. App3 calls the method proxy, it getting data.
///     6. App3 verifies the data received by method.
///
/// **Expected Result:**
///     1. App3 verify that the event data which contains the arguments of E2EErrorHandler are correct.
///     2. App3 verify that the value resulted by CalculateStringSize is correct.
///     3. App3 verify that the SMState of the method is correctly changed.
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00828_00001]}
TEST_F(BT_E2E_Method, CallServiceMethodPoll)
{
    std::unique_ptr<it_method::proxy::IE2EMethodProxy> methodProxy{nullptr};
    prepareProxy(methodProxy, "SOMEIP:1111");

    // when method mode of skeleton is Poll and method queue on skeleton is empty, skeleton invokes E2EErrorHandler
    uint32_t noOfDataChecks = 0u;
    while (noOfDataChecks < 50)
    {
        noOfDataChecks++;
        E2EErrorHandlerData l_receivedData{0, 0, 0};
        auto result = methodProxy->NotifyE2EErrorHandlerCalled.GetNewSamples(
            [&](ara::com::SamplePtr<E2EErrorHandlerData> sample) { l_receivedData = *sample; });
        if (result.HasValue() && (result.Value() > 0))
        {
            INFO_PRINTF("l_receivedData.errorCode: %d", l_receivedData.errorCode);
            INFO_PRINTF("l_receivedData.dataID: %d", l_receivedData.dataID);
            INFO_PRINTF("l_receivedData.messageCounter: %d", l_receivedData.messageCounter);
            EXPECT_EQ(l_receivedData.errorCode, 5); // ara::com::e2e::ProfileCheckStatus::kNoNewData
            EXPECT_EQ(l_receivedData.dataID, 0);
            EXPECT_EQ(l_receivedData.messageCounter, 0);
            break;
        }
        EXPECT_LT(noOfDataChecks, 50u);
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    methodProxy->NotifyE2EErrorHandlerCalled.Unsubscribe();
    callMethodAndCheckData(methodProxy);
}

/// @addtogroup BT_E2E_Method_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the request&response method with E2E protection whose method mode is EventSingleThread**
///
/// **Test Steps**
///     1. App3 finds the services provided by App1.
///     2. App3 calls the method proxy, it getting data.
///
/// **Expected Result:**
///     1. App3 verify that the value resulted by CalculateStringSize is correct.
///     2. App3 verify that the SMState of the method is correctly changed.
/// @endverbatim
TEST_F(BT_E2E_Method, CallServiceMethodEventSingleThread)
{
    std::unique_ptr<it_method::proxy::IE2EMethodProxy> methodProxy{nullptr};
    prepareProxy(methodProxy, "SOMEIP:1112");

    callMethodAndCheckData(methodProxy);
}

/// @addtogroup BT_E2E_Method_Void_Input_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call the request&response method with E2E protection (void input case) whose method mode is
/// EventSingleThread**
///
/// **Test Steps**
///     1. App3 finds the services provided by App1.
///     2. App3 calls the method proxy, it getting data.
///
/// **Expected Result:**
///     1. App3 verify that the LiquidPercentage value returned by CheckTankFullness() is correct.
/// @endverbatim
TEST_F(BT_E2E_Method, CallCheckTankFullness)
{
    std::unique_ptr<proxy::IE2EMethodVoidInputProxy> methodProxy{nullptr};
    ara::com::InstanceIdentifier E2EMethodVoidInputInstance("SOMEIP:1113");
    INFO_PRINTF("IE2EMethodVoidInputProxy (Instance ID : %s) - FindProxyInTime",
                E2EMethodVoidInputInstance.ToString().data());
    methodProxy.reset(FindProxyInTime<proxy::IE2EMethodVoidInputProxy>(E2EMethodVoidInputInstance, 20));
    ASSERT_TRUE(methodProxy);

    {
        ara::core::Future<OutputCheckTankFullness> tankFullnessFuture = methodProxy->CheckTankFullness();
        tankFullnessFuture.wait_for(std::chrono::seconds(timeout_));
        EXPECT_TRUE(tankFullnessFuture.is_ready()) << "Didn't get reply for 1st method call";
        if (tankFullnessFuture.is_ready())
        {
            auto tankFullness = tankFullnessFuture.GetResult();
            EXPECT_TRUE(tankFullness.HasValue());
            EXPECT_EQ(tankFullness.Value().LiquidPercentage, 88u);
        }
    }
    {
        ara::core::Future<OutputCheckTankFullness> tankFullnessFuture = methodProxy->CheckTankFullness();
        tankFullnessFuture.wait_for(std::chrono::seconds(timeout_));
        ASSERT_TRUE(tankFullnessFuture.is_ready()) << "Didn't get reply for 2nd method call";
        if (tankFullnessFuture.is_ready())
        {
            auto tankFullness = tankFullnessFuture.GetResult();
            EXPECT_TRUE(tankFullness.HasValue());
            EXPECT_EQ(tankFullness.Value().LiquidPercentage, 88u);
        }
    }
}
