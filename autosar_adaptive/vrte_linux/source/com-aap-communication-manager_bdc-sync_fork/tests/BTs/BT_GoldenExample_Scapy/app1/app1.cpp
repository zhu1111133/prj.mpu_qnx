/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "ac3log/simplelogger.hpp"
#include "client_sock_utils.h"
#include "com/testing/bt/test_example/bt_example_serviceinterface_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gtest/gtest.h"

#define APP_NAME "/BT_GoldenExample_app1" // unique identifier

using namespace com::testing::bt::test_example::proxy;

/*
 * Control socket to control the tests.
 */
std::unique_ptr<sock_utils::ClientSock> controlSocket;

///
/// @defgroup BT_GoldenExample_tests API tests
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
class BT_GoldenExample : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        // The ip must be the ip of the scapy machine, and the port must be the same one
        // as in test_example.py.
        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));

        // Notify the other machine to offer ExampleService.
        controlSocket->send_message(RequestType{OFFER_EXAMPLE});
    }

    void SetUp()
    {
        // Start finding ExampleService.
        exampleProxy = GetProxy<BT_Example_ServiceInterfaceProxy>(exampleInstance);
        ASSERT_NE(exampleProxy, nullptr);
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};

    /*
     * All used Service Skeletons and Proxies of the whole Test Case.
     */
    std::unique_ptr<BT_Example_ServiceInterfaceProxy> exampleProxy;
};

/// @addtogroup BT_GoldenExample_Test_Cases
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

TEST_F(BT_GoldenExample, EventSubscribeReceive)
{
    const size_t nrOfExpectedEvents = 2u;
    pipc::utils::Semaphore sem{0, false};
    std::vector<uint8_t> samples;

    // Setup event handlers and subscribe
    exampleProxy->eventUint8.SetReceiveHandler([&]() {
        exampleProxy->eventUint8.GetNewSamples([&](ara::com::SamplePtr<uint8_t> sample) {
            samples.push_back(*sample);
            if (samples.size() == nrOfExpectedEvents)
            {
                sem.post();
            }
        });
    });

    controlSocket->send_message(RequestType{EXPECT_EVENT_SUBSCRIBE});

    exampleProxy->eventUint8.Subscribe(nrOfExpectedEvents);
    ASSERT_TRUE(WaitForEventSubscription(exampleProxy->eventUint8))
        << "Subscription to ExampleService::eventUint8 did not complete";

    // Notify the other machine to send events with value 1.
    controlSocket->send_message(RequestType{SEND_EVENT});

    // Check that we didnt timeout and we got the correct values.
    EXPECT_TRUE(sem.waitFor(timeout));
    for (auto& sample : samples)
    {
        EXPECT_EQ(sample, 1u);
    }
}

/// @addtogroup BT_GoldenExample_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method call and reply **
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

TEST_F(BT_GoldenExample, MethodCallAndReply)
{
    // Notify the other machine to wait for method call.
    controlSocket->send_message(RequestType{EXPECT_METHOD_CALL});

    // Perform the method call.
    auto methodFuture = exampleProxy->methodUint8(2u);

    // Wait for the reply.
    ASSERT_EQ(methodFuture.wait_for(timeout), ara::core::future_status::kReady);

    // Check the reply.
    ASSERT_TRUE(methodFuture.valid());
    ASSERT_EQ(methodFuture.get().outArg, 3u);
}
