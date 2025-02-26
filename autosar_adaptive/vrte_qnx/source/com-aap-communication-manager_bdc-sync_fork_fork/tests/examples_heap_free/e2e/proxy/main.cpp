/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/e2e_example_proxy.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::proxy;
using namespace std::chrono_literals;

using ProxyClass = vrte::com::examples::proxy::E2E_ExampleProxy;

template<typename EventT>
void eventExample(EventT& event);
void methodExample(ProxyClass& proxy);

/**
 * @brief Main function for the COM E2E example's proxy app.
 *
 * The proxy app's main function performs Service Discovery to find the Example Service
 * and then executes example code for working with Events, Fields and Methods.
 */
int main(int, char*[])
{
    // Call ara::core's initialization
    {
        ara::core::Result<void> result = ara::core::Initialize();
        if (!result.HasValue())
        {
            ara::core::ErrorCode errorCode = result.Error();
            std::cerr << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData()
                      << std::endl;
            std::abort();
        }
    }

    // Initialize COM with the given app name.
    // This line is only required if you don't start the app with EXM.
    ara::Runtime::GetInstance("com_example_e2e_proxy");

    // The E2E example's Proxy instance, it will be used for all examples.
    std::unique_ptr<ProxyClass> e2eExampleProxy;

    // Find the Skeleton and set up the Proxy.
    {
        std::cout << "Using FindService to find the Skeleton instance." << std::endl;
        bool skeletonFound = false;
        for (size_t i = 0U; i < 10U; i++)
        {
            auto result = ProxyClass::FindService(e2eExampleInstance);
            if (result.HasValue() && result.Value().size() > 0U)
            {
                e2eExampleProxy = std::make_unique<ProxyClass>(result.Value()[0]);
                skeletonFound   = true;
                break;
            }
            std::this_thread::sleep_for(1s);
        }
        if (!skeletonFound)
        {
            std::cerr << "Couldn't find Skeleton instance!" << std::endl;
            std::abort();
        }
    }

    // Run the examples.
    {
        std::cout << std::endl << "Profile4 event" << std::endl;
        eventExample(e2eExampleProxy->event_p4);
    }
    {
        std::cout << std::endl << "Profile5 event" << std::endl;
        eventExample(e2eExampleProxy->event_p5);
    }
    {
        std::cout << std::endl << "Profile6 event" << std::endl;
        eventExample(e2eExampleProxy->event_p6);
    }
    {
        std::cout << std::endl << "Profile7 event" << std::endl;
        eventExample(e2eExampleProxy->event_p7);
    }
    {
        std::cout << std::endl << "Profile11 nibble event" << std::endl;
        eventExample(e2eExampleProxy->event_p11_nibble);
    }
    {
        std::cout << std::endl << "Profile11 both event" << std::endl;
        eventExample(e2eExampleProxy->event_p11_both);
    }

    methodExample(*e2eExampleProxy);

    // Call ara::core's deinitialization.
    {
        ara::core::Result<void> result = ara::core::Deinitialize();
        if (!result.HasValue())
        {
            ara::core::ErrorCode errorCode = result.Error();
            std::cerr << "ara::core::Initialize error: " << errorCode.Message() << "[" << errorCode.SupportData() << "]"
                      << std::endl;
            std::abort();
        }
    }

#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Disable();
#endif

    return 0;
}

/**
 * @brief Example for working with Events.
 *
 * The example sets up an event receive handler and subscribes to the event.
 * For every received event it will print a message.
 * The example completes after having received 10 events.
 *
 * @param event Reference to the event used for the example.
 */
template<typename EventT>
void eventExample(EventT& event)
{
    size_t receivedEvents = 0U;

    std::cout << "--- Start of E2E Event example ---" << std::endl;

    // No heap measure for setting handler and subscribing
#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Disable();
#endif

    // Set up an event receive handler.
    {
        auto result = event.SetReceiveHandler([&]() {
            auto result = event.GetNewSamples([&](auto sample) {
                std::cout << "Received event no. " << receivedEvents << " with values "
                          << static_cast<int>(sample->Data[0]) << std::endl;
                receivedEvents += 1U;
            });
        });
        if (!result.HasValue())
        {
            std::cerr << "Couldn't set an event receive handler!" << std::endl;
            std::abort();
        }
    }

    // Subscribe to the event and wait until 10 events are received.
    {
        std::cout << "Subscribing and waiting for the arrival of 10 events." << std::endl;
        // The SampleCount is set to 10, thus 10 samples can be buffered until the set Receive Handler has to get the
        // samples and free the buffer.
        auto result = event.Subscribe(10U);
        if (!result.HasValue())
        {
            std::cerr << "Couldn't subscribe to the event!" << std::endl;
            std::abort();
        }

#ifdef ENABLE_HEAP_MEASUREMENT
        com::heap::Tracer::Enable();
#endif

        bool allEventsReceived = false;
        for (size_t i = 0U; i < 20U; i++)
        {
            if (receivedEvents >= 10U)
            {
                allEventsReceived = true;
                break;
            }
            std::this_thread::sleep_for(500ms);
        }
        if (!allEventsReceived)
        {
            std::cerr << "Did not receive all events!" << std::endl;
            std::abort();
        }
    }

    // Unsubscribe from the Event. The Skeleton app keeps sending Events.
    // Without unsubscribing from the Event, your console output would be flooded with event receptions output.
    event.Unsubscribe();
    std::cout << "--- End of E2E Event example ---" << std::endl;
}

/**
 * @brief Example for working with methods.
 *
 * The example calls the isEven method 10 times with an incremented input value.
 * The skeleton app returns whether the input is an even number.
 * The result is printed to console where the output should be 1 for even numbers and 0 for odd.
 *
 * @param proxy Reference to the proxy used for the example.
 */
void methodExample(ProxyClass& proxy)
{
    std::cout << "--- Start of E2E Method example ---" << std::endl;

    for (uint8_t input = 0; input < 10; ++input)
    {
        ara::core::Future<vrte::com::examples::OutputisEven> result = proxy.isEven(input);
        result.wait_for(1s);
        if (result.is_ready())
        {
            std::cout << "Called isEven with Parameter value " << unsigned(input) << " and received return value "
                      << unsigned(result.GetResult()->even) << "." << std::endl;
        }
        std::this_thread::sleep_for(10ms);
    }
    std::cout << "--- End of E2E Method example ---" << std::endl;
}