//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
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
#include "RestartSkeletonImpl.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/test_restart/bt_restart_serviceinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/app1" // unique identifier

namespace tests
{
namespace binarytests
{
namespace bt_restart
{
namespace
{
using namespace com::testing::proxy;
using namespace com::testing::bt::test_restart::proxy;

// Skeleton instances which offer to app2 and app4
std::unique_ptr<RestartSkeleton> restartSkeletonImplicit;
std::unique_ptr<RestartSkeleton> restartSkeletonSomeip;

/*
 * The testController proxy instances to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxyImplicit;
std::unique_ptr<TestControllerProxyImpl> testControllerProxySomeip;

// The general timeout used throughout the whole test for sem_wait or future_wait.
const std::chrono::seconds timeout{30};
} // namespace

/// @brief Binary tests subscriptions after process restart.
/// @page BT_Restart
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Restart
///     :id: TS_BT_Restart
///     :status: accepted
///     :tests: SWS_CM_EXT_00315, SWS_CM_EXT_00316,
///             SC_COM_BINDING, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Testing that the COM API after process restart is working properly.
///
///         **Test Design**
///             App1 communicates with App3 someip test controller and App5 implicit test controller. App3 redirects the
///             messages to App2 and App5 to App4. App1 creates 2 proxies which find the skeleton from App2 and App4, 2
///             skeletons which are found by App2 and App4. Event/Methold calls are checked from all 3 apps initially,
///             after a normal restart from App2 and App4 and after a restart from an abort.
///
///         .. doxygenpage:: BT_Restart_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
namespace fixture
{
class BT_Restart : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        restartSkeletonImplicit = std::make_unique<RestartSkeleton>(app1SkeletonInstanceImplicit);
        restartSkeletonImplicit->OfferService();

        testControllerProxyImplicit = GetProxy<TestControllerProxyImpl>(app1app5testControllerInstance, timeout);
        if (testControllerProxyImplicit == nullptr)
        {
            std::cout << "Could not find implicit test controller proxy!" << std::endl;
            std::abort();
        }

        restartSkeletonSomeip = std::make_unique<RestartSkeleton>(app1SkeletonInstanceSomeip);
        restartSkeletonSomeip->OfferService();

        testControllerProxySomeip = GetProxy<TestControllerProxyImpl>(testControllerInstance, timeout);
        if (testControllerProxySomeip == nullptr)
        {
            std::cout << "Could not find someip test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        restartSkeletonImplicit->StopOfferService();
        restartSkeletonImplicit.reset();
        testControllerProxyImplicit.reset();

        restartSkeletonSomeip->StopOfferService();
        restartSkeletonSomeip.reset();
        testControllerProxySomeip.reset();
    }

    // Helper method which checks the COM API for a given test controller, service proxy/skeleton tupple.
    template<typename TController, typename TSkeleton>
    void restartScenario(std::unique_ptr<TController>& testControllerProxy,
                         const ara::com::InstanceIdentifier& restartInstance,
                         TSkeleton& restartSkeleton,
                         bool abort = false)
    {
        const size_t nrOfExpectedEvents = 3;
        pipc::utils::Semaphore sem{0, false};
        std::vector<ara::com::SamplePtr<uint8_t>> samples;

        INFO_PRINTF("Send StartFindService");
        auto restartProxy = GetProxy<BT_Restart_ServiceInterfaceProxy>(restartInstance, timeout);
        ASSERT_NE(restartProxy, nullptr);

        ASSERT_EQ(restartProxy->eventUint8.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

        // Setup event handler
        SetEventHandlerToStoreReceivedData(restartProxy->eventUint8, samples, sem, nrOfExpectedEvents);

        INFO_PRINTF("Subscribe");
        restartProxy->eventUint8.Subscribe(nrOfExpectedEvents);

        INFO_PRINTF("Wait for subscription");
        ASSERT_TRUE(WaitForEventSubscription(restartProxy->eventUint8, timeout))
            << "Subscription to RestartService::eventUint8 did not complete";

        INFO_PRINTF("Request other app to connect to app1 skeleton");
        auto result = testControllerProxy
                          ->template callActionWithReturn<TestControllerMsg>(TestControllerMsgs::ProxyInit{},
                                                                             timeout * 2);
        EXPECT_FALSE(result.template get<TestControllerMsgs::MsgReply>().errorCode);

        INFO_PRINTF("Request other app to do a method call");
        result = testControllerProxy->template callActionWithReturn<TestControllerMsg>(TestControllerMsgs::MethodCall{},
                                                                                       timeout * 2);
        EXPECT_FALSE(result.template get<TestControllerMsgs::MsgReply>().errorCode);

        INFO_PRINTF("Request other app to send event");
        // Request app2 to send event with value 1.
        testControllerProxy
            ->template callAction<TestControllerMsg>(TestControllerMsgs::SendUint8Event{nrOfExpectedEvents, 1}, timeout);

        INFO_PRINTF("Wait for event");
        // Check that we didn't timeout and we got the correct values.
        ASSERT_TRUE(sem.waitFor(timeout));
        for (auto& sample : samples)
        {
            EXPECT_EQ(*sample, 1);
        }
        samples.clear();

        INFO_PRINTF("Perform method call");
        uint8_t testValue = 228U;
        auto response     = restartProxy->Increment(testValue);
        ASSERT_EQ(response.wait_for(timeout), ara::core::future_status::kReady);
        EXPECT_EQ(response.get().outData, testValue + 1U);

        // Asynchronously send events for the other app which might produce a desync during shutdown
        std::atomic<bool> runThreads{true};
        auto sendEventsThread = std::thread([&]() {
            while (runThreads.load())
            {
                restartSkeleton->eventUint8.Send(1U);
                std::this_thread::sleep_for(10ms);
            }
        });

        if (abort)
        {
            INFO_PRINTF("Request other app to shutdown(abort)");
            testControllerProxy->template callAction<TestControllerMsg>(TestControllerMsgs::Abort{}, timeout);
        }
        else
        {
            INFO_PRINTF("Request other app to shutdown(normal)");
            testControllerProxy->template callAction<TestControllerMsg>(TestControllerMsgs::Shutdown{}, timeout);
        }

        INFO_PRINTF("Wait for unsubscription");
        ASSERT_TRUE(WaitForEventSubscriptionPending(restartProxy->eventUint8, timeout))
            << "Unsubscription from RestartService::eventUint8 did not complete";

        runThreads.store(false);
        sendEventsThread.join();

        INFO_PRINTF("Request other app to start");
        result = testControllerProxy->template callActionWithReturn<TestControllerMsg>(TestControllerMsgs::StartApp{},
                                                                                       timeout);
        ASSERT_FALSE(result.template get<TestControllerMsgs::MsgReply>().errorCode);

        INFO_PRINTF("Wait for subscription");
        ASSERT_TRUE(WaitForEventSubscription(restartProxy->eventUint8, timeout))
            << "Subscription to RestartService::eventUint8 did not complete";

        INFO_PRINTF("Request other app to connect to app1 skeleton");
        result = testControllerProxy->template callActionWithReturn<TestControllerMsg>(TestControllerMsgs::ProxyInit{},
                                                                                       timeout * 2);
        EXPECT_FALSE(result.template get<TestControllerMsgs::MsgReply>().errorCode);

        INFO_PRINTF("Request other app to do a method call");
        result = testControllerProxy->template callActionWithReturn<TestControllerMsg>(TestControllerMsgs::MethodCall{},
                                                                                       timeout * 2);
        EXPECT_FALSE(result.template get<TestControllerMsgs::MsgReply>().errorCode);

        INFO_PRINTF("Request other app to send event");
        testControllerProxy
            ->template callAction<TestControllerMsg>(TestControllerMsgs::SendUint8Event{nrOfExpectedEvents, 1}, timeout);

        INFO_PRINTF("Wait for event");
        // Check that we didn't timeout and we got the correct values.
        ASSERT_TRUE(sem.waitFor(timeout));
        for (auto& sample : samples)
        {
            EXPECT_EQ(*sample, 1);
        }

        INFO_PRINTF("Perform method call");
        // We give some tries for the method client to reconnect
        bool restartClientConnected = false;
        for (int i = 0; i < 10; ++i)
        {
            auto response = restartProxy->Increment(testValue);
            ASSERT_EQ(response.wait_for(timeout), ara::core::future_status::kReady)
                << "Timeout ocurred when receiving the reply for increment";
            auto result = response.GetResult();
            if (result.HasValue())
            {
                restartClientConnected = true;
                EXPECT_EQ(result.Value().outData, testValue + 1U);
                break;
            }
            std::this_thread::sleep_for(200ms);
        }
        ASSERT_TRUE(restartClientConnected) << "The test controller method client couldn't reconnect to server!";

        // Notify the other app to stop offer RestartService.
        testControllerProxy->template callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{}, timeout);
        ASSERT_TRUE(WaitForEventSubscriptionPending(restartProxy->eventUint8, timeout))
            << "Unsubscription did not complete";
        restartProxy.reset();

        INFO_PRINTF("Notify the other app to terminate");
        testControllerProxy->template callAction<TestControllerMsg>(TestControllerMsgs::Shutdown{}, timeout);
    }
};
} // namespace fixture

using fixture::BT_Restart;

// clang-format off
/// @page BT_Restart_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Test scenario with an implicit proxy/skeleton and normal shutdown.                                   All EXPECTs pass.
///
///     2     Test scenario with an implicit proxy/skeleton and abort shutdown.                                    All EXPECTs pass.
///
///     3     Test scenario with a someip proxy/skeleton and normal shutdown.                                      All EXPECTs pass.
///
///     4     Test scenario with a someip proxy/skeleton and abort shutdown.                                       All EXPECTs pass.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. App1 sends StartFindService.
///     2. App1 sends Subscribe and waits for changing to kSubscribed state.
///     3. App1 requests App2/4 to do a StartFindService.
///     4. App1 requests App2/4 to do a method call.
///     5. App1 requests App2/4 to send Event.
///     6. App1 receives Event and verifies received data.
///     7. App1 requests App2/4 to shutdown.
///     8. App1 requests App3/5 to launch App2/4.
///     9. App3 waits for App2 to shut down and launches it again via posix_spawn.
///     10. App1 waits for changing to kSubscriptionPending state.
///     11. App1 waits for changing to kSubscribed state.
///     12. Repeat 3-7 steps.
///
/// @endverbatim
/// @}
/// @ID{[SWS_CM_EXT_00316]}
// clang-format on
namespace restart
{
TEST_F(BT_Restart, ImplicitServerRestartNormal)
{
    restartScenario(testControllerProxyImplicit, restartInstanceImplicit, restartSkeletonImplicit, false);
}

TEST_F(BT_Restart, ImplicitServerRestartAbort)
{
    // Other app is started automatically on the first machine test but on further tests we should request it's start
    auto result = testControllerProxyImplicit->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::StartApp{},
                                                                                       timeout);
    ASSERT_FALSE(result.get<TestControllerMsgs::MsgReply>().errorCode);
    restartScenario(testControllerProxyImplicit, restartInstanceImplicit, restartSkeletonImplicit, true);
}

TEST_F(BT_Restart, SomeipServerRestartNormal)
{
    restartScenario(testControllerProxySomeip, restartInstanceSomeip, restartSkeletonSomeip, false);
}

TEST_F(BT_Restart, SomeipServerRestartAbort)
{
    // Other app is started automatically on the first machine test but on further tests we should request it's start
    auto result = testControllerProxySomeip->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::StartApp{},
                                                                                     timeout);
    ASSERT_FALSE(result.get<TestControllerMsgs::MsgReply>().errorCode);
    restartScenario(testControllerProxySomeip, restartInstanceSomeip, restartSkeletonSomeip, true);
}
} // namespace restart

} // namespace bt_restart
} // namespace binarytests
} // namespace tests
