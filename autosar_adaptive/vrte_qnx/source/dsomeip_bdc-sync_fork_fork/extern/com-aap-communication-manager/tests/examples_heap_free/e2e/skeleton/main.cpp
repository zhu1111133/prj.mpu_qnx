/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/e2e_example_skeleton.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <csignal>
#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::skeleton;

using SkeletonClass = vrte::com::examples::skeleton::E2E_ExampleSkeleton;

class SkeletonImpl : public SkeletonClass
{
    using BaseClass = SkeletonClass;

public:
    using BaseClass::BaseClass;

    ara::core::Future<SkeletonClass::isEvenOutput> isEven(const uint8_t input) override
    {
        ara::core::Promise<SkeletonClass::isEvenOutput> promise;
        SkeletonClass::isEvenOutput returnValue;
        returnValue.even = !(input & 1);
        promise.set_value(returnValue);
        return promise.get_future();
    }

    void E2EErrorHandler(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter) override
    {
    }
};

/**
 * @brief Global flag used to check for app termination.
 */
volatile bool killSwitch = false;

/**
 * @brief Signal handler to process termination requests.
 */
static void sigHandler(int)
{
    killSwitch = true;
}

template<typename EventT, typename ValueT>
void sendEvent(EventT& event, ValueT value);

/**
 * @brief Main function for the COM E2E example's skeleton app.
 *
 * The skeleton app's main function performs Service Discovery to offer the Example Service
 * and then executes example code for working with Events, Fields and Methods.
 */
int main(int, char*[])
{
    signal(SIGINT, sigHandler);
    signal(SIGTERM, sigHandler);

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
    ara::Runtime::GetInstance("com_example_e2e_skeleton");

    // The E2E example's Skeleton instance, it will be used for all examples.
    SkeletonImpl e2eExampleSkeletonImpl(e2eExampleInstance, ara::com::MethodCallProcessingMode::kEventSingleThread);

    e2eExampleSkeletonImpl.OfferService();

#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Enable();
#endif

    // We keep sending cyclic events until the app is terminated.
    while (!killSwitch)
    {
        sendEvent(e2eExampleSkeletonImpl.event_p4, 4);
        sendEvent(e2eExampleSkeletonImpl.event_p5, 5);
        sendEvent(e2eExampleSkeletonImpl.event_p6, 6);
        sendEvent(e2eExampleSkeletonImpl.event_p7, 7);
        sendEvent(e2eExampleSkeletonImpl.event_p11_both, 12);
        sendEvent(e2eExampleSkeletonImpl.event_p11_nibble, 11);
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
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

template<typename EventT, typename ValueT>
void sendEvent(EventT& event, ValueT value)
{
    ProtectMeMessage data;
    for (size_t i = 0UL; i < data.Data.size(); ++i)
    {
        data.Data[i] = static_cast<uint8_t>(value);
    }

    auto result = event.Send(data);
    if (!result.HasValue())
    {
        std::cerr << "Couldn't allocate a SamplePtr for event!" << std::endl;
        std::abort();
    }
}
