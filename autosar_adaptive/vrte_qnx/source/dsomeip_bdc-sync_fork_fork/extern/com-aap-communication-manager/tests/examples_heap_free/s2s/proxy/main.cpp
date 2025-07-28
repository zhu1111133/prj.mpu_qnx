/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/s2sexample_proxy.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::proxy;
using namespace std::chrono_literals;

using ProxyClass = vrte::com::examples::proxy::S2SExampleProxy;

template<typename EventT>
void eventExample(EventT& event);

/**
 * @brief Main function for the COM S2S example's proxy app.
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
    ara::Runtime::GetInstance("com_example_s2s_proxy");

    // The S2S example's Proxy instance, it will be used for all examples.
    std::unique_ptr<ProxyClass> s2sExampleProxy;

    // Find the Skeleton and set up the Proxy.
    {
        std::cout << "Using FindService to find the Skeleton instance." << std::endl;
        bool skeletonFound = false;
        for (size_t i = 0U; i < 10U; i++)
        {
            auto result = ProxyClass::FindService(s2sExampleInstance);
            if (result.HasValue() && result.Value().size() > 0U)
            {
                s2sExampleProxy = std::make_unique<ProxyClass>(result.Value()[0]);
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
        std::cout << std::endl << "eventU8" << std::endl;
        eventExample(s2sExampleProxy->eventU8);
    }
    {
        std::cout << std::endl << "eventU32" << std::endl;
        eventExample(s2sExampleProxy->eventU32);
    }
    {
        std::cout << std::endl << "eventI16" << std::endl;
        eventExample(s2sExampleProxy->eventI16);
    }
    {
        std::cout << std::endl << "eventI32" << std::endl;
        eventExample(s2sExampleProxy->eventI32);
    }
    {
        std::cout << std::endl << "eventStruct" << std::endl;
        eventExample(s2sExampleProxy->eventStruct);
    }
    {
        std::cout << std::endl << "eventArray" << std::endl;
        eventExample(s2sExampleProxy->eventArray);
    }
    {
        std::cout << std::endl << "eventE2E" << std::endl;
        eventExample(s2sExampleProxy->eventE2E);
    }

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
    static volatile size_t receivedEvents = 0U;

    std::cout << "--- Start of S2S Event example ---" << std::endl;

    // No heap measure for setting handler and subscribing
#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Disable();
#endif

    // Set up an event receive handler.
    {
        auto result = event.SetReceiveHandler([&]() {
            auto result = event.GetNewSamples([](auto) {
                std::cout << "Received event no. " << receivedEvents << std::endl;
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
    std::cout << "--- End of S2S Event example ---" << std::endl;
}