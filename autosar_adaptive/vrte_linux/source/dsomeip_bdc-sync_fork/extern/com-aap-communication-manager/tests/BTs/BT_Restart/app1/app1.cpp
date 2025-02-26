/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/test_restart/bt_restart_serviceinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/BT_Restart_app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::test_restart::proxy;

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;
// The general timeout used throughout the whole test for sem_wait or future_wait.
const std::chrono::seconds timeout{30};

///
/// @defgroup BT_Restart_tests Restart tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Restart
///     :id: TS_BT_Restart
///     :status: accepted
///     :tests: SWS_CM_00315,
///             SC_COM_BINDING, BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///             Testing that the Re-establishing Subscription after server process restarted is working properly.
///
///         .. doxygengroup:: BT_Restart_Test_Cases
///             :project: VRTE
/// @endverbatim
class BT_Restart : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance, timeout);
        if (testControllerProxy == nullptr)
        {
            std::cout << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        // app3 cannot be terminated unless app2(child process of app3) is terminated
        INFO_PRINTF("Notify to shutdown");
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::Shutdown{}, timeout);
        testControllerProxy.reset();
    }

    void TearDown()
    {
        // Notify the other app to stop offer RestartService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{}, timeout);
        ASSERT_TRUE(WaitForEventSubscriptionPending(restartProxy->eventUint8, timeout))
            << "Unsubscription did not complete";
        restartProxy.reset();
    }

    /*
     * All used Service Skeletons and Proxies of the whole Test Case.
     */
    std::unique_ptr<BT_Restart_ServiceInterfaceProxy> restartProxy;
};

/// @addtogroup BT_Restart_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Re-establishing Subscription for SOME/IP communication after server process restarted**
///
/// **Test Steps**
///     #. App1 sends StartFindService.
///     #. App1 sends Subscribe and waits for changing to kSubscribed state.
///     #. App1 requests app2 to send Event.
///     #. App1 receives Event and verifies received data.
///     #. App1 requests app2 to shutdown.
///     #. App3 waits for App2 to shut down and launches it again via posix_spawn.
///     #. App1 waits for changing to kSubscriptionPending state.
///     #. App1 waits for changing to kSubscribed state.
///     #. App1 requests app2 to send Event.
///     #. App1 receives Event and verifies received data.
///
/// **Expected Result:**
///     #. App1 receives Event after server process restarted.
/// @endverbatim
TEST_F(BT_Restart, SomeipServerRestart)
{
    const size_t nrOfExpectedEvents = 3;
    pipc::utils::Semaphore sem{0, false};
    std::vector<ara::com::SamplePtr<uint8_t>> samples;

    INFO_PRINTF("Send StartFindService");
    restartProxy = GetProxy<BT_Restart_ServiceInterfaceProxy>(restartInstance, timeout);
    ASSERT_NE(restartProxy, nullptr);

    // Setup event handler
    SetEventHandlerToStoreReceivedData(restartProxy->eventUint8, samples, sem, nrOfExpectedEvents);

    INFO_PRINTF("Subscribe");
    restartProxy->eventUint8.Subscribe(nrOfExpectedEvents);

    INFO_PRINTF("Wait for subscription");
    ASSERT_TRUE(WaitForEventSubscription(restartProxy->eventUint8, timeout))
        << "Subscription to RestartService::eventUint8 did not complete";

    INFO_PRINTF("Request app2 to send event");
    // Request app2 to send event with value 1.
    testControllerProxy->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::SendUint8Event{nrOfExpectedEvents,
                                                                                                    1},
                                                                 timeout);

    INFO_PRINTF("Wait for event");
    // Check that we didnt timeout and we got the correct values.
    EXPECT_TRUE(sem.waitFor(timeout));
    for (auto& sample : samples)
    {
        EXPECT_EQ(*sample, 1);
    }
    samples.clear();

    INFO_PRINTF("Request app2 to shutdown");
    static_cast<void>(testControllerProxy->callActionAndGetFuture<TestControllerMsg>(TestControllerMsgs::Shutdown{}));

    INFO_PRINTF("Wait for unsubscription");
    ASSERT_TRUE(WaitForEventSubscriptionPending(restartProxy->eventUint8, timeout))
        << "Unsubscription from RestartService::eventUint8 did not complete";

    INFO_PRINTF("Wait for subscription");
    ASSERT_TRUE(WaitForEventSubscription(restartProxy->eventUint8, timeout))
        << "Subscription to RestartService::eventUint8 did not complete";

    INFO_PRINTF("Request app2 to send event");
    // Request app2 to send event with value 1.
    testControllerProxy->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::SendUint8Event{nrOfExpectedEvents,
                                                                                                    1},
                                                                 timeout);
    INFO_PRINTF("Wait for event");
    // Check that we didnt timeout and we got the correct values.
    EXPECT_TRUE(sem.waitFor(timeout));
    for (auto& sample : samples)
    {
        EXPECT_EQ(*sample, 1);
    }
}
