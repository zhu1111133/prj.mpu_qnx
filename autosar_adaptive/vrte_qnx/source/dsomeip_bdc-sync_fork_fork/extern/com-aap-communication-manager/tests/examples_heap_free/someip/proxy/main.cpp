/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/someipexample_proxy.h"

#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/vector.h>

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::proxy;

using ProxyClass = vrte::com::examples::proxy::SomeipExampleProxy;
using Callable   = std::function<void(ara::core::Future<vrte::com::examples::OutputexampleMethod>)>;

void EventExample(ProxyClass& someipExampleProxy);
void FieldExample(ProxyClass& someipExampleProxy);
void MethodExample(ProxyClass& someipExampleProxy);
void FireAndForgetMethodExample(ProxyClass& someipExampleProxy);
void MethodExampleWithContinuation(ProxyClass& proxy);

// We define a global memory resource to be used for the allocator. Roughly, this is the memory location
// where the data will be stored.
ara::core::pmr::safe_memory_resource memoryResource{ara::core::pmr::get_storage_requirement_of_callable<Callable, 10>()};

// We define a global allocator used later to allocate the continuation (then) clause
ara::core::pmr::polymorphic_allocator<int> allocator{&memoryResource};

/**
 * @brief Main function for the COM SOME/IP example's proxy app.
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
    ara::Runtime::GetInstance("com_example_someip_proxy");

    // The SOME/IP example's Proxy instance, it will be used for all examples.
    std::unique_ptr<ProxyClass> someipExampleProxy;

    // Find the Skeleton and set up the Proxy.
    {
        std::cout << "Using FindService to find the Skeleton instance." << std::endl;
        for (size_t i = 0U; i < 100U; i++)
        {
            auto result = ProxyClass::FindService(SomeipExampleInstance);
            if (result.HasValue() && result.Value().size() > 0U)
            {
                someipExampleProxy = std::make_unique<ProxyClass>(result.Value()[0]);
                break;
            }
            std::this_thread::sleep_for(100ms);
        }
        if (someipExampleProxy == nullptr)
        {
            std::cerr << "Couldn't find Skeleton instance!" << std::endl;
            std::abort();
        }
    }

#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Enable();
#endif

    // Run the examples.
    EventExample(*someipExampleProxy);
    FieldExample(*someipExampleProxy);
    MethodExample(*someipExampleProxy);
    FireAndForgetMethodExample(*someipExampleProxy);
    MethodExampleWithContinuation(*someipExampleProxy);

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
 * @param proxy Reference to the proxy used for the example.
 */
void EventExample(ProxyClass& proxy)
{
#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Disable();
#endif
    volatile size_t receivedEvents = 0U;

    std::cout << "--- Start of SOME/IP Event example ---" << std::endl;

    // Set up an event receive handler.
    {
        auto result = proxy.exampleEvent.SetReceiveHandler([&]() {
            auto result = proxy.exampleEvent.GetNewSamples([&receivedEvents](ara::com::SamplePtr<ExampleStruct> sample) {
                std::cout << "Received event no. " << receivedEvents << " with value " << sample->value << "."
                          << std::endl;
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
        auto result = proxy.exampleEvent.Subscribe(10U);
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
    proxy.exampleEvent.Unsubscribe();
    std::cout << "--- End of SOME/IP Event example ---" << std::endl;
}

/**
 * @brief Example for working with Fields.
 *
 * The example sets up an event receive handler and subscribes to the event of the example Field.
 * For each Field.Set an event with the set value is returned by the skeleton app.
 * For every received event it will print a message.
 * The example completes after setting the field value 10 times.
 *
 * @param proxy Reference to the proxy used for the example.
 */
void FieldExample(ProxyClass& proxy)
{
#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Disable();
#endif
    volatile size_t receivedEvents = 0U;

    std::cout << "--- Start of SOME/IP Field example ---" << std::endl;

    // Set up an event receive handler.
    {
        auto result = proxy.exampleField.SetReceiveHandler([&]() {
            auto result = proxy.exampleField.GetNewSamples([&receivedEvents](ara::com::SamplePtr<ExampleStruct> sample) {
                std::cout << "Received field notification no. " << receivedEvents << " with value " << sample->value
                          << "." << std::endl;
                receivedEvents += 1U;
            });
        });
        if (!result.HasValue())
        {
            std::cerr << "Couldn't set an event receive handler!" << std::endl;
            std::abort();
        }
    }

    // Subscribe to the field.
    // A notification is sent after field.Set() got called.
    {
        std::cout << "Subscribing ExampleField." << std::endl;

        auto result = proxy.exampleField.Subscribe(1U);
        if (!result.HasValue())
        {
            std::cerr << "Couldn't subscribe to the field!" << std::endl;
            std::abort();
        }

#ifdef ENABLE_HEAP_MEASUREMENT
        com::heap::Tracer::Enable();
#endif

        uint32_t value = 0U;
        for (size_t i = 0U; i < 10U; i++)
        {
            proxy.exampleField.Set(ExampleStruct{value});
            value++;
            std::this_thread::sleep_for(10ms);
        }
    }

    // Unsubscribe from the Field because the Example has finished.
    proxy.exampleField.Unsubscribe();
    std::cout << "--- End of SOME/IP Field example ---" << std::endl;
}

/**
 * @brief Example for working with methods.
 *
 * The example calls the exampleMethod 10 times with an incremented input value.
 * The skeleton app returns the input as return value of the method.
 * The result is printed to console where the input shall be equal to the output.
 *
 * @param proxy Reference to the proxy used for the example.
 */
void MethodExample(ProxyClass& proxy)
{
    std::cout << "--- Start of SOME/IP Method example ---" << std::endl;

    for (uint32_t input = 0; input < 10; input++)
    {
        ara::core::Future<vrte::com::examples::OutputexampleMethod> result = proxy.exampleMethod(input);
        result.wait_for(1s);
        if (result.is_ready())
        {
            std::cout << "Called exampleMethod with Parameter value " << unsigned(input)
                      << " and received return value " << unsigned(result.GetResult()->output) << "." << std::endl;
        }
        std::this_thread::sleep_for(10ms);
    }
    std::cout << "--- End of SOME/IP Method example ---" << std::endl;
}

/**
 * @brief Example for working with methods.
 *
 * The example calls the example Fire and Forget Method 10 times with an incremented input value.
 * The skeleton app prints the input to console. This is the case, because a Fire And Forget Method
 * return value is of type void. The output of the Skeleton app visualizes you, that the examples works.
 *
 * @param proxy Reference to the proxy used for the example.
 */
void FireAndForgetMethodExample(ProxyClass& proxy)
{
    std::cout << "--- Start of SOME/IP Fire and Forget Method example ---" << std::endl;
    // The Report about receive method calls is printed by the skeleton app.
    for (uint32_t input = 0; input < 10; input++)
    {
        proxy.exampleMethodFf(input);
        std::this_thread::sleep_for(10ms);
    }
    std::cout << "--- End of SOME/IP Fire and Forget Method example ---" << std::endl;
}

/**
 * @brief Example for using methods with continuation ("then").
 *
 * The example calls the exampleMethod 10 times with an incremented input value.
 * The skeleton app returns the input as return value of the method.
 * The result is collected in a continuation lambda and is printed to the console where the
 * input shall be equal to the output.
 *
 * @param proxy Reference to the proxy used for the example.
 */
void MethodExampleWithContinuation(ProxyClass& proxy)
{
    std::cout << "--- Start of SOME/IP Method example with continuation ---" << std::endl;

    std::array<ara::core::Future<void>, 10> resultFutures;
    for (uint32_t index = 0; index < 10; index++)
    {
        auto future = proxy.exampleMethod(index);
        // We do not wait here for the result to be ready, but just add a continuation "then"

        // start_doc_tag_proxy_heapfree_future_then_allocate
        auto futureThen = future.then(allocator, // Pass the allocator to then() in order to use it to allocate the
                                                 // continuation (i.e. the then-future)
                                      [index](ara::core::Future<vrte::com::examples::OutputexampleMethod> future) {
                                          // Check if method was executed successfully
                                          auto result = future.GetResult();
                                          if (result.HasValue())
                                          {
                                              std::cout << "Called exampleMethod with Parameter value "
                                                        << unsigned(index) << " and received return value "
                                                        << unsigned(result->output) << "." << std::endl;
                                          }
                                          else
                                          {
                                              std::cout << "Error during method invocation" << std::endl;
                                          }
                                      });
        // end_doc_tag_proxy_heapfree_future_then_allocate

        // If the allocation of the then-future failed due to overflow, we get an invalid future.
        // start_doc_tag_proxy_heapfree_future_then_check
        if (!futureThen.valid())
        {
            std::cout << "Failed to allocate then-future for index " << index << std::endl;
        }
        // end_doc_tag_proxy_heapfree_future_then_check

        resultFutures[index] = std::move(futureThen);
    }
    // Wait for all futures to become ready before terminating
    std::cout << "Wait for all futures to become ready before terminating" << std::endl;
    for (uint32_t index = 0; index < 10; ++index)
    {
        if (resultFutures[index].valid())
        {
            auto status = resultFutures[index].wait_for(1s);
            if (status != ara::core::future_status::kReady)
            {
                std::cout << "Result for index " << index << " not received" << std::endl;
            }
        }
    }
    std::cout << "--- End of SOME/IP Method example with continuation ---" << std::endl;
}
