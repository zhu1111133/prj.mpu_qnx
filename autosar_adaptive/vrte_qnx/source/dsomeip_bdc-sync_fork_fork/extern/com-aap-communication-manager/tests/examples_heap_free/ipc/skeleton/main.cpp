/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "common.hpp"
#include "vrte/com/examples/ipcexample_skeleton.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <csignal>
#include <iostream>

using namespace std::chrono_literals;
using namespace vrte::com::examples::skeleton;

// The exampleFields datastructure.
ExampleStruct field;

using SkeletonClass = vrte::com::examples::skeleton::IpcExampleSkeleton;

/**
 * @brief The Skeleton Implementation Class.
 */
class IpcExampleSkeletonImpl : public SkeletonClass
{
    using BaseClass = SkeletonClass;

public:
    using BaseClass::BaseClass;

    ara::core::Future<SkeletonClass::exampleMethodOutput> exampleMethod(const uint32_t input) override
    {
        ara::core::Promise<SkeletonClass::exampleMethodOutput> promise;
        SkeletonClass::exampleMethodOutput returnValue;
        returnValue.output = input;
        promise.set_value(returnValue);
        return promise.get_future();
    }

    void exampleMethodFf(const uint32_t input) override
    {
        std::cout << "Fire and Forget Example Method got called with parameter value " << unsigned(input) << "."
                  << std::endl;
    }
};

/**
 * @brief The method which is registered as GetHandler for the example field.
 */
ara::core::Future<ExampleStruct> fieldGetter()
{
    ara::core::Promise<ExampleStruct> promise;
    promise.set_value(field);
    return promise.get_future();
}

/**
 * @brief The method which is registered as SetHandler for the example field.
 */
ara::core::Future<ExampleStruct> fieldSetter(const ExampleStruct& newData)
{
    ara::core::Promise<ExampleStruct> promise;

    field = newData;

    promise.set_value(field);
    return promise.get_future();
}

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
 * @brief Main function for the COM IPC example's skeleton app.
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
    ara::Runtime::GetInstance("com_example_ipc_skeleton");

    // The IPC example's Skeleton instance, it will be used for all examples.
    IpcExampleSkeletonImpl IpcExampleSkeletonImpl(IpcExampleInstance);

    // Before a Skeleton with a Field can be offered, the Field has to be updated at least once.
    IpcExampleSkeletonImpl.exampleField.RegisterGetHandler(fieldGetter);
    IpcExampleSkeletonImpl.exampleField.RegisterSetHandler(fieldSetter);
    IpcExampleSkeletonImpl.exampleField.Update(ExampleStruct{0U});

    auto result = IpcExampleSkeletonImpl.OfferService();
    if (!result.HasValue())
    {
        std::cerr << "Couldn't offer the IpcExample service!" << std::endl;
        std::abort();
    }

#ifdef ENABLE_HEAP_MEASUREMENT
    com::heap::Tracer::Enable();
#endif

    // We keep sending cyclic events until the app is terminated.
    uint32_t value = 0U;
    while (!killSwitch)
    {
        // Prepare and send an exampleEvent
        auto result = IpcExampleSkeletonImpl.exampleEvent.Send(ExampleStruct{value});
        if (!result.HasValue())
        {
            std::cerr << "Couldn't allocate a SamplePtr for exampleEvent!" << std::endl;
            std::abort();
        }
        value += 1U;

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
