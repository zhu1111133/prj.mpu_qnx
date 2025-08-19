//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
#include "ara/core/initialization.h"
#include "com/testing/bt/instance_specifier_stability/servicea_proxy.h"
#include "com/testing/bt/instance_specifier_stability/serviceb_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::instance_specifier_stability;
using namespace com::testing::bt::instance_specifier_stability::proxy;

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerApp2Proxy;
std::unique_ptr<TestControllerProxyImpl> testControllerApp3Proxy;

/// @brief Binary tests for stability of InstanceSpecifier (before and after IPC deployment feature).
/// @page BT_InstanceSpecifierStability
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_InstanceSpecifierStability
///     :id: TS_BT_InstanceSpecifierStability
///     :status: accepted
///     :tests: SWS_CM_EXT_00118_1, SWS_CM_EXT_00152_1, SWS_CM_EXT_10384_1, SWS_CM_EXT_10385_1, SWS_CM_EXT_00623,
///             SC_COM_BINDING, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///             Test that the same applications (app1, app2 and app3) can communicate with each others using
///             instance specifiers only (no instance identifiers). Different configurations are tested by modifing
///             the ARXMLs only (no code change).
///             The application app2 offers the ServiceA by SOMEIP or IPC, and is running on the machine FS2 or FS1.
///             The application app3 offers the ServiceB by SOMEIP or IPC, and is always running on the machine FS1.
///             The tested configurations are:
///
///             +--------------------------------+-------------------+---------------------+
///             | Configuration                  | app2/ServiceA     | app3/ServiceB       |
///             +================================+===================+=====================+
///             | cfg_someip_local_remote        | FS2, SOMEIP       | FS1, SOMEIP         |
///             +--------------------------------+-------------------+---------------------+
///             | cfg_someip_local               | FS1, SOMEIP       | FS1, SOMEIP         |
///             +--------------------------------+-------------------+---------------------+
///             | cfg_ipc_explicit_someip_remote | FS2, SOMEIP       | FS1, IPC explicit   |
///             +--------------------------------+-------------------+---------------------+
///             | cfg_ipc_explicit_local         | FS1, IPC explicit | FS1, IPC explicit   |
///             +--------------------------------+-------------------+---------------------+
///
///         .. doxygenpage:: BT_InstanceSpecifierStability_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
class BT_InstanceSpecifierStability : public testing::Test
{
public:
    static void printResolvedInstanceID(const std::string& msg, const ara::core::InstanceSpecifier& instanceSpecifier)
    {
        auto instanceIds = ara::com::runtime::ResolveInstanceIDs(instanceSpecifier);
        if (!instanceIds.HasValue())
        {
            ERR_PRINTF("Could not resolve instance id for %s", instanceSpecifier.ToString().data());
            return;
        }
        if (instanceIds.Value().size() > 1)
        {
            WARN_PRINTF("Found multiple resolved instance id for %s", instanceSpecifier.ToString().data());
        }
        auto instanceId = instanceIds.Value()[0];
        INFO_PRINTF("Resolved instance id for %s: %s->%s",
                    msg.c_str(),
                    instanceSpecifier.ToString().data(),
                    instanceId.ToString().data());
    }

    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        printResolvedInstanceID("instanceIdTestControllerApp2", instanceTestControllerApp2);
        testControllerApp2Proxy = GetProxy<TestControllerProxyImpl>(instanceTestControllerApp2);
        ASSERT_NE(testControllerApp2Proxy, nullptr)
            << "Could not find test controller proxy for " << instanceTestControllerApp2.ToString();

        printResolvedInstanceID("instanceTestControllerApp3", instanceTestControllerApp3);
        testControllerApp3Proxy = GetProxy<TestControllerProxyImpl>(instanceTestControllerApp3);
        ASSERT_NE(testControllerApp3Proxy, nullptr)
            << "Could not find test controller proxy for " << instanceTestControllerApp3.ToString();
    }

    static void TearDownTestSuite()
    {
        testControllerApp2Proxy.reset();
        testControllerApp3Proxy.reset();
    }

    void SetUp()
    {
        // Notify the other app to offer ExampleService.
        testControllerApp2Proxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});
        testControllerApp3Proxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});

        // Start finding ExampleService.
        printResolvedInstanceID("instanceSpecifierServiceARequired", instanceSpecifierServiceARequired);
        proxyApp2_ServiceA = GetProxy<ServiceAProxy>(instanceSpecifierServiceARequired);
        ASSERT_NE(proxyApp2_ServiceA, nullptr)
            << "Could not find proxy for " << instanceSpecifierServiceARequired.ToString();

        // Start finding Example2Service.
        printResolvedInstanceID("instanceSpecifierServiceBRequired", instanceSpecifierServiceBRequired);
        proxyApp3_ServiceB = GetProxy<ServiceBProxy>(instanceSpecifierServiceBRequired);
        ASSERT_NE(proxyApp3_ServiceB, nullptr)
            << "Could not find proxy for " << instanceSpecifierServiceBRequired.ToString();
    }

    void TearDown()
    {
        proxyApp2_ServiceA.reset();
        proxyApp3_ServiceB.reset();
    }

    template<typename EventT>
    void checkEvent(EventT& event, std::unique_ptr<TestControllerProxyImpl>& testController)
    {
        pipc::utils::Semaphore sem{0, false};
        std::vector<ara::com::SamplePtr<uint8_t>> samples;
        const size_t nrOfExpectedEvents = 3;

        // Setup event handlers and subscribe
        event.SetReceiveHandler([&]() {
            event.GetNewSamples([&](ara::com::SamplePtr<uint8_t> sample) {
                samples.push_back(std::move(sample));
                if (samples.size() == nrOfExpectedEvents)
                {
                    sem.post();
                }
            });
        });

        event.Subscribe(nrOfExpectedEvents);
        ASSERT_TRUE(WaitForEventSubscription(event)) << "Subscription to ExampleService::eventUint8 did not complete";

        // Notify the other app to send event with value 1.
        testController->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::SendUint8Event{nrOfExpectedEvents, 1});

        // Check that we didn't timeout and we got the correct values.
        EXPECT_TRUE(sem.waitFor(timeout));
        for (auto& sample : samples)
        {
            EXPECT_EQ(*sample, 1);
        }
    }

    template<typename MethodT>
    void checkMethod(MethodT& method)
    {
        for (uint8_t input = 0U; input < 255U; ++input)
        {
            auto methodFuture = method(input);
            auto output       = methodFuture.get();
            EXPECT_EQ(output.outData, static_cast<uint8_t>(~input));
        }
    }

    template<typename FieldT>
    void checkField(FieldT& field, std::unique_ptr<TestControllerProxyImpl>& testController)
    {
        ara::com::SampleContainer<ara::com::SamplePtr<TestData const>> samples;
        pipc::utils::Semaphore sem{0, false};

        // Set handler for notification
        field.SetReceiveHandler([&]() {
            field.GetNewSamples([&](ara::com::SamplePtr<TestData const> sample) {
                INFO_PRINTF("Received field notification with value: %d", *sample);
                EXPECT_TRUE(samples.empty()) << "Unexpected notification.";
                samples.push_back(std::move(sample));
                sem.post();
            });
        });

        // Initial notification
        {
            // Subscribe
            field.Subscribe(1);
            ASSERT_TRUE(WaitForEventSubscription(field)) << "Subscription to field did not complete.";

            // Wait for receive handler
            EXPECT_TRUE(sem.waitFor(timeout));

            EXPECT_EQ(*samples[0], 228U);
            samples.clear();
        }

        // Set & Get
        {
            uint8_t value = 123U;

            // Set new value
            auto setFuture = field.Set(value);
            setFuture.wait();
            ASSERT_TRUE(setFuture.is_ready());

            // We should receive a notification
            EXPECT_TRUE(sem.waitFor(timeout));
            EXPECT_EQ(*samples[0], value);
            samples.clear();

            // Call get and check the same value
            auto getFuture = field.Get();
            EXPECT_EQ(getFuture.get(), value);
        }

        // Some more notifications
        {
            for (uint8_t value = 0; value < 8U; ++value)
            {
                testController->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::UpdateField{value});

                EXPECT_TRUE(sem.waitFor(timeout));
                EXPECT_EQ(*samples[0], value);
                samples.clear();
            }
        }
    }

    template<typename TestProxy>
    void eventUnsubscribe(TestProxy& proxy, std::unique_ptr<TestControllerProxyImpl>& testController)
    {
        // Notify the other app to stop offer ExampleService.
        testController->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});

        // Wait for Stop offer to take effect.
        ASSERT_TRUE(WaitForEventSubscriptionPending(proxy->eventUint8))
            << "Unsubscription did not complete (eventUint8)";
        ASSERT_TRUE(WaitForEventSubscriptionPending(proxy->fieldUint8))
            << "Unsubscription did not complete (fieldUint8)";
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};

    /*
     * All used Service Proxies of the whole Test Case.
     */
    std::unique_ptr<ServiceAProxy> proxyApp2_ServiceA;
    std::unique_ptr<ServiceBProxy> proxyApp3_ServiceB;
};

/// @page BT_InstanceSpecifierStability_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that service discovery and service elements work as expected**
///
/// **Test Steps**
///     #. App1 setups event handlers and subscribe to ServiceB.
///     #. App2 sends some events.
///     #. App1 checks the received events.
///     #. App1 calls the proxy method and check the return.
///     #. App1 checks the initial value of the field notification.
///     #. App1 calls field's set and get and check the return.
///     #. App1 requests some fields updates from App2 and checks the received notifications.
///
/// **Expected Result:**
///     #. The number of received events and the values match with the expected ones.
///     #. Method returns the expected values.
///     #. Initial field notification matches.
///     #. Value of field's get matches with the one used for set.
///     #. Values of field's notification match with the expected ones.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10384_1, SWS_CM_EXT_10385_1]}
/// @}

TEST_F(BT_InstanceSpecifierStability, EventMethodField1)
{
    checkEvent(proxyApp2_ServiceA->eventUint8, testControllerApp2Proxy);
    checkMethod(proxyApp2_ServiceA->methodUint8);
    checkField(proxyApp2_ServiceA->fieldUint8, testControllerApp2Proxy);
    eventUnsubscribe(proxyApp2_ServiceA, testControllerApp2Proxy);
}

/// @page BT_InstanceSpecifierStability_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test that service discovery and service elements work as expected**
///
/// **Test Steps**
///     #. App1 setups event handlers and subscribe to ServiceB
///     #. App3 sends some events.
///     #. App1 checks the received events.
///     #. App1 calls the proxy method and check the return.
///     #. App1 checks the initial value of the field notification.
///     #. App1 calls field's set and get and check the return.
///     #. App1 requests some fields updates from App3 and checks the received notifications.
///
/// **Expected Result:**
///     #. The number of received events and the values match with the expected ones.
///     #. Method returns the expected values.
///     #. Initial field notification matches.
///     #. Value of field's get matches with the one used for set.
///     #. Values of field's notification match with the expected ones.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10384_1, SWS_CM_EXT_10385_1]}
/// @}
TEST_F(BT_InstanceSpecifierStability, EventMethodField2)
{
    checkEvent(proxyApp3_ServiceB->eventUint8, testControllerApp3Proxy);
    checkMethod(proxyApp3_ServiceB->testMethod);
    checkField(proxyApp3_ServiceB->fieldUint8, testControllerApp3Proxy);
    eventUnsubscribe(proxyApp3_ServiceB, testControllerApp3Proxy);
}
