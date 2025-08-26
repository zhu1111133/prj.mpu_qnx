// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

#include "common.hpp"
#include "vrte/com/examples/arapipcdexample_skeleton.h"

#include <csignal>
#include <iostream>

using vrte::com::examples::Outputinc;
using SkeletonClass = vrte::com::examples::skeleton::ArapipcdExampleSkeleton;

/**
 * @brief Implementation of the arapipcd example service.
 */
class ArapipcdExampleSkeletonImpl : public SkeletonClass
{
public:
    using SkeletonClass::SkeletonClass;

    /**
     * @brief Implementation of the inc function that takes a number, increases
     *        it and returns the result.
     *
     * @param inData The number to be increased.
     * @return A future containing the result.
     */
    ara::core::Future<Outputinc> inc(const uint8_t inData) override
    {
        Outputinc result;
        result.output = static_cast<uint8_t>(inData + 1);

        ara::core::Promise<Outputinc> promise;
        promise.set_value(result);
        return promise.get_future();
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

/**
 * @brief Main function for the COM arapipcd example's skeleton app.
 *
 * The app offers the inc method until it is terminated via signal.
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
    ara::Runtime::GetInstance("com_example_arapipcd_skeleton");

    // The arapipcd example's Skeleton instance, it will be used for all examples.
    ArapipcdExampleSkeletonImpl skeletonImpl(arapipcdExampleInstance);

    // Offer the method.
    skeletonImpl.OfferService();

    // We keep offering the method until the app is terminated.
    while (!killSwitch)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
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

    return 0;
}
