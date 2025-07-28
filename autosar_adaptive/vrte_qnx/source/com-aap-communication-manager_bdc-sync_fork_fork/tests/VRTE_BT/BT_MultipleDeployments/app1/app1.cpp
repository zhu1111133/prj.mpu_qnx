/// © 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/multipledeployments/testinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"
#include <string>
#include <sys/types.h>

static constexpr const char* APP_NAME = "/app1"; // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::multipledeployments;
using namespace com::testing::bt::multipledeployments::proxy;
using ServiceHandleContainer = ara::com::ServiceHandleContainer<TestInterfaceProxy::HandleType>;

namespace tests
{
namespace binarytests
{
namespace bt_multipledeployments
{
namespace
{
/*
 * The testController proxy instances to control the test.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerIpc;
std::unique_ptr<TestControllerProxyImpl> testControllerSomeip;
} // namespace

/// @brief Binary test for multiple deployments from one interface.
/// @page BT_MultipleDeployments
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_MultipleDeployments
///     :id: TS_BT_MultipleDeployments
///     :status: accepted
///     :tests: SC_COM_BINDING, BP_DEP_ARA_SOMEIP, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_interface
///
///         **Test Scope**
///             Test that multiple deployments can be created from a single interface.
///
///         **Test Design**
///             One test interface and 3 deployments (1 ipc, 2 someip) based on it.
///             App3 offers the 2 someip instances, App2 offers the ipc instance and one implicit.
///             App1 creates 4 proxies based on the specified instances.
///
///         .. doxygenpage:: BT_MultipleDeployments_Test_Cases
///             :project: VRTE
///
/// @endverbatim
/// @}

namespace fixture
{
class BT_MultipleDeployments : public testing::Test
{
public:
    // Helper struct to manage instances
    struct Instance
    {
        Instance(TestControllerProxyImpl* testController,
                 InstanceIdentifier id,
                 ServiceType service,
                 std::mutex& testMutex)
            : testController(testController), instanceId(id), serviceType(service), testControllerMutex(testMutex)
        {
        }

        TestControllerProxyImpl* testController;
        InstanceIdentifier instanceId;
        ServiceType serviceType;
        std::mutex& testControllerMutex;
    };

protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerIpc = GetProxy<TestControllerProxyImpl>(app1app2ControllerInstanceId);
        if (testControllerIpc == nullptr)
        {
            std::cerr << "Could not find test controller proxy app1-app2" << std::endl;
            std::abort();
        }

        testControllerSomeip = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerSomeip == nullptr)
        {
            std::cerr << "Could not find test controller proxy app1-app3" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        testControllerIpc.reset();
        testControllerSomeip.reset();
    }

    // List with tested instances.
    std::vector<Instance> instances;
    // We should protect parallel calls to test controller's callAction
    std::mutex testControllerIpcMutex;
    std::mutex testControllerSomeipMutex;
    // The general timeout used throughout the whole test for sem_wait.
    const std::chrono::seconds timeout{100s};
};
} // namespace fixture

using fixture::BT_MultipleDeployments;

/// @page BT_MultipleDeployments_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that multiple deployments can be created from one interface.**
///
/// **Test Steps**
///     1. App3 creates 2 someip skeletons and offers them.
///     2. App2 creates 1 ipc implicit and 1 ipc explicit skeleton and offers them.
///     3. App2 and App3 sends some events.
///     4. App1 creates 4 parallel threads to test that events can be received from the different deployments.
///
/// **Expected Result:**
///     1. All offered services are found.
///     2. The events are received for all the instances.
/// @endverbatim
/// @}
TEST_F(BT_MultipleDeployments, EventMethodField)
{
    instances.push_back(
        {testControllerIpc.get(), ipcImplicitInstanceId, ServiceType::kIpcImplicit, testControllerIpcMutex});
    instances.push_back(
        {testControllerIpc.get(), ipcExplicitInstanceId, ServiceType::kIpcExplicit, testControllerIpcMutex});
    instances.push_back(
        {testControllerSomeip.get(), someipInstanceId1, ServiceType::kSomeip1, testControllerSomeipMutex});
    instances.push_back(
        {testControllerSomeip.get(), someipInstanceId2, ServiceType::kSomeip2, testControllerSomeipMutex});

    pipc::utils::Semaphore instanceSem{0, false};
    std::vector<std::thread> instanceThreads;

    // Send & Receive Events
    for (Instance& instance : instances)
    {
        instanceThreads.push_back(std::thread([&] {
            auto* testController = instance.testController;
            auto instanceId      = instance.instanceId;
            auto serviceType     = instance.serviceType;
            auto& testMutex      = instance.testControllerMutex;

            {
                std::lock_guard<std::mutex> lock(testMutex);
                testController->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::OfferService{serviceType});
            }
            auto testProxy = GetProxy<TestInterfaceProxy>(instanceId);
            ASSERT_NE(testProxy, nullptr) << "Could not find test proxy " << instanceId.ToString();

            pipc::utils::Semaphore sem{0, false};
            ara::com::SampleContainer<ara::com::SamplePtr<TestData const>> samples;
            auto& event                = testProxy->testEvent;
            uint8_t nrOfExpectedEvents = 7U;

            // Setup event handlers and subscribe
            event.SetReceiveHandler([&]() {
                event.GetNewSamples([&](ara::com::SamplePtr<TestData const> sample) {
                    INFO_PRINTF("Received event with value: %d", *sample);
                    samples.push_back(std::move(sample));
                    if (samples.size() == nrOfExpectedEvents)
                    {
                        sem.post();
                    }
                });
            });

            event.Subscribe(10);
            ASSERT_TRUE(WaitForEventSubscription(event)) << "Subscription to event did not complete";

            // Notify the other app to send events.
            {
                std::lock_guard<std::mutex> lock(testMutex);
                testController->callActionWithReturn<TestControllerMsg>(
                    TestControllerMsgs::SendEvents{serviceType, nrOfExpectedEvents});
            }

            // Check that we didn't timeout and we got the correct values.
            EXPECT_TRUE(sem.waitFor(timeout));

            // Check values from other app.
            uint8_t sampleCount = 0U;
            for (auto& sample : samples)
            {
                EXPECT_EQ(*sample, sampleCount + 127U);
                sampleCount++;
            }

            // Test case for instance passed
            instanceSem.post();
        }));
    }

    // Check that all instances passed event test case
    for (size_t i = 0; i < instances.size(); ++i)
    {
        EXPECT_TRUE(instanceSem.waitFor(timeout));
    }

    for (auto& thread : instanceThreads)
    {
        thread.join();
    }
}

/// @page BT_MultipleDeployments_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that an instance specifier can be mapped to multiple instance identifier.**
///
/// **Test Steps**
///     1. App3 creates 2 someip skeletons and offers them.
///     2. App1 calls FindService using the instance specifier mapped to 2 instance identifiers.
///     3. App1 creates proxies based on the result of the FindService.
///
/// **Expected Result:**
///     1. All offered services are found, FindService should return 2 instances
///     2. The events are received for all the instances.
/// @endverbatim
/// @}
TEST_F(BT_MultipleDeployments, InstanceSpecifier)
{
    testControllerSomeip->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::OfferService{ServiceType::kSomeip1});
    testControllerSomeip->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::OfferService{ServiceType::kSomeip2});

    ara::core::InstanceSpecifier specifier("app1/app1_RootSwComponent/rp_app1_TestInterface");
    auto result = TestInterfaceProxy::FindService(specifier);
    EXPECT_TRUE(result.HasValue());
    EXPECT_EQ(result.Value().size(), 2);

    ServiceHandleContainer serviceHandlesContainer = result.Value();
    pipc::utils::Semaphore instanceSem{0, false};
    std::vector<std::thread> instanceThreads;

    for (auto& serviceHandle : serviceHandlesContainer)
    {
        instanceThreads.push_back(std::thread([&] {
            auto* testController = testControllerSomeip.get();
            auto& testMutex      = testControllerSomeipMutex;
            auto instanceId      = serviceHandle.getInstanceId();
            ServiceType serviceType{};
            if (instanceId == 1000)
            {
                serviceType = ServiceType::kSomeip1;
            }
            else if (instanceId == 2000)
            {
                serviceType = ServiceType::kSomeip2;
            }

            TestInterfaceProxy testProxy(serviceHandle);

            pipc::utils::Semaphore sem{0, false};
            ara::com::SampleContainer<ara::com::SamplePtr<TestData const>> samples;
            auto& event                = testProxy.testEvent;
            uint8_t nrOfExpectedEvents = 7U;

            // Setup event handlers and subscribe
            event.SetReceiveHandler([&]() {
                event.GetNewSamples([&](ara::com::SamplePtr<TestData const> sample) {
                    INFO_PRINTF("Received event with value: %d", *sample);
                    samples.push_back(std::move(sample));
                    if (samples.size() == nrOfExpectedEvents)
                    {
                        sem.post();
                    }
                });
            });

            event.Subscribe(10);
            ASSERT_TRUE(WaitForEventSubscription(event)) << "Subscription to event did not complete";

            // Notify the other app to send events.
            {
                std::lock_guard<std::mutex> lock(testMutex);
                testController->callActionWithReturn<TestControllerMsg>(
                    TestControllerMsgs::SendEvents{serviceType, nrOfExpectedEvents});
            }

            // Check that we didn't timeout and we got the correct values.
            EXPECT_TRUE(sem.waitFor(timeout));

            // Check values from other app.
            uint8_t sampleCount = 0U;
            for (auto& sample : samples)
            {
                EXPECT_EQ(*sample, sampleCount + 127U);
                sampleCount++;
            }

            // Test case for instance passed
            instanceSem.post();
        }));
    }

    // Check that all instances passed event test case
    for (size_t i = 0; i < serviceHandlesContainer.size(); ++i)
    {
        EXPECT_TRUE(instanceSem.waitFor(timeout));
    }

    for (auto& thread : instanceThreads)
    {
        thread.join();
    }
}

} // namespace bt_multipledeployments
} // namespace binarytests
} // namespace tests
