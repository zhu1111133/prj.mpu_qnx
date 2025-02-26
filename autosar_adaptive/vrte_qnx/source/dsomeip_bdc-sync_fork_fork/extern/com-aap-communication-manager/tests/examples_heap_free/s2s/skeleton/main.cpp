/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/s2sexample_skeleton.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <csignal>
#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::skeleton;

using SkeletonClass = vrte::com::examples::skeleton::S2SExampleSkeleton;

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
 * @brief Main function for the COM S2S example's skeleton app.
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
    ara::Runtime::GetInstance("com_example_s2s_skeleton");

    // The S2S example's Skeleton instance, it will be used for all examples.
    SkeletonClass s2sExampleSkeletonImpl(s2sExampleInstance);

    s2sExampleSkeletonImpl.OfferService();

#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Enable();
#endif

    // We keep sending cyclic events until the app is terminated.
    while (!killSwitch)
    {
        // Because of s2s configuration the actual value sent is 2
        sendEvent(s2sExampleSkeletonImpl.eventU8, static_cast<uint8_t>(0x52));
        sendEvent(s2sExampleSkeletonImpl.eventU32, 0x01b669aa);
        sendEvent(s2sExampleSkeletonImpl.eventI16, static_cast<int16_t>(0xfdff));
        sendEvent(s2sExampleSkeletonImpl.eventI32, 0x802a);
        sendEvent(s2sExampleSkeletonImpl.eventStruct,
                  Struct1{0x0000aabbccddee5e, {static_cast<int8_t>(0xde), 0xf240}, {0x01, 0}});
        sendEvent(s2sExampleSkeletonImpl.eventArray, ara::core::Array<uint8_t, 10>{0, 1, 2, 3, 4, 5, 6, 7, 8, 9});
        sendEvent(s2sExampleSkeletonImpl.eventE2E,
                  StructE2E{{0xff}, {0xfe, 0xfffd}, {0x01}, {0xfffffffffffffffc}, {0xfb}, 0x01});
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
    auto result = event.Send(value);
    if (!result.HasValue())
    {
        std::cerr << "Couldn't allocate a SamplePtr for event!" << std::endl;
        std::abort();
    }
}
