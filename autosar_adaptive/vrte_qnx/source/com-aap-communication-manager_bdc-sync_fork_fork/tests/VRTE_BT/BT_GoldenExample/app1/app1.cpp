/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "com/testing/bt/test_example/bt_example_serviceinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::test_example::proxy;

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

/// @brief Golden example.
/// @defgroup BT_GoldenExample_tests API tests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_GoldenExample
///     :id: TS_BT_GoldenExample
///     :status: accepted
///     :tests: ...
///
///         **Test Design**
///             Testing that the COM API is working properly.
///
///         .. doxygengroup:: BT_GoldenExample_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}
class BT_GoldenExample : public testing::Test
{
public:
    void eventUint8Handler()
    {
        eventHandlerCounter--;
        if (eventHandlerCounter == 0)
        {
            eventHandlerSemaphore.post();
        }
    }

    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerProxy == nullptr)
        {
            std::cout << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
    }

    void SetUp()
    {
        // Notify the other app to offer ExampleService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});

        // Start finding ExampleService.
        exampleProxy = GetProxy<BT_Example_ServiceInterfaceProxy>(exampleInstance);
        ASSERT_NE(exampleProxy, nullptr);
    }

    void TearDown()
    {
        // Notify the other app to stop offer ExampleService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});

        // Wait for Stop offer to take effect.
        ASSERT_TRUE(WaitForEventSubscriptionPending(exampleProxy->eventUint8)) << "UNsubscription did not complete";
        exampleProxy.reset();
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};

    /*
     * All used synchonization variables and conditions of the whole Test Case test fixtures.
     */
    pipc::utils::Semaphore eventHandlerSemaphore{0, false};
    std::atomic<size_t> eventHandlerCounter{0};

    /*
     * All used Service Skeletons and Proxies of the whole Test Case.
     */
    std::unique_ptr<BT_Example_ServiceInterfaceProxy> exampleProxy;
};

/// @addtogroup BT_GoldenExample_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscription of a SOMEIP Event and reception of two Events**
///
/// **Test Steps**
///     #. ...
///
/// **Expected Result:**
///     #. ...
///
/// **status: accepted**
///     **tests:**
///             ...
///
///     **Test Design**
///             Testing that the COM API is working properly.
/// @endverbatim
/// @}
TEST_F(BT_GoldenExample, EventSubscribeReceive1)
{
    const size_t nrOfExpectedEvents = 3;
    pipc::utils::Semaphore sem{0, false};
    std::vector<ara::com::SamplePtr<uint8_t>> samples;

    // Setup event handlers and subscribe
    exampleProxy->eventUint8.SetReceiveHandler([&]() {
        exampleProxy->eventUint8.GetNewSamples([&](ara::com::SamplePtr<uint8_t> sample) {
            samples.push_back(std::move(sample));
            if (samples.size() == nrOfExpectedEvents)
            {
                sem.post();
            }
        });
    });

    exampleProxy->eventUint8.Subscribe(nrOfExpectedEvents);
    ASSERT_TRUE(WaitForEventSubscription(exampleProxy->eventUint8))
        << "Subscription to ExampleService::eventUint8 did not complete";

    // Notify the other app to send event with value 1.
    testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::SendUint8Event{nrOfExpectedEvents, 1});

    // Check that we didnt timeout and we got the correct values.
    EXPECT_TRUE(sem.waitFor(timeout));
    for (auto& sample : samples)
    {
        EXPECT_EQ(*sample, 1);
    }
}

/// @addtogroup BT_GoldenExample_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscription of a SOMEIP Event and reception of two Events**
///
/// **Test Steps**
///     #. ...
///
/// **Expected Result:**
///     #. ...
///
/// **status: accepted**
///     **tests:**
///             ...
///
///     **Test Design**
///             Testing that the COM API is working properly.
/// @endverbatim
/// @}

TEST_F(BT_GoldenExample, EventSubscribeReceive2)
{
    std::vector<ara::com::SamplePtr<uint8_t>> samples;

    exampleProxy->eventUint8.SetReceiveHandler([this]() { eventUint8Handler(); });

    const size_t nrOfExpectedEvents = 2;
    // Set the expected sample count expected to be received.
    eventHandlerCounter = nrOfExpectedEvents;

    exampleProxy->eventUint8.Subscribe(nrOfExpectedEvents);
    ASSERT_TRUE(WaitForEventSubscription(exampleProxy->eventUint8))
        << "Subscription to ExampleService::eventUint8 did not complete";

    // Call the test satelite that will sent the expected events.
    TestControllerMsg responseMsg = testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::SendUint8Event{nrOfExpectedEvents, 5});
    EXPECT_EQ(responseMsg.index(), TestControllerMsgs::kMsgReplySendUint8Event);

    // Wait that the EventHandler posts.
    ASSERT_TRUE(eventHandlerSemaphore.waitFor(timeout));
    EXPECT_EQ(eventHandlerCounter, 0);

    // Get all available samples and check the content.
    auto result = exampleProxy->eventUint8.GetNewSamples(
        [&](ara::com::SamplePtr<uint8_t> sample) { samples.push_back(std::move(sample)); });
    ASSERT_TRUE(result.HasValue());
    ASSERT_EQ(2, result.Value());
    ASSERT_EQ(samples.size(), 2);
    for (auto& sample : samples)
    {
        ASSERT_EQ(*sample, 5);
    }
}
