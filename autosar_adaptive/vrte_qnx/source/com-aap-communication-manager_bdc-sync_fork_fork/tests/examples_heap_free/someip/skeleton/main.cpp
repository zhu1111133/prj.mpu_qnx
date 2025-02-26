/// @copyright : 2024 ETAS GmbH & DENSO Corporation. All rights reserved.

#include "ara/com/com_error_domain.h"
#include "common.hpp"
#include "vrte/com/examples/someipexample_skeleton.h"

// In case heap measurement shall be performed
#ifdef ENABLE_HEAP_MEASUREMENT
#    include "tracer.hpp"
#endif

#include <csignal>
#include <iostream>
#include <mutex>

using namespace std::chrono_literals;
using namespace vrte::com::examples::skeleton;

// The exampleFields datastructure.
ExampleStruct field;

using SkeletonClass = vrte::com::examples::skeleton::SomeipExampleSkeleton;

/**
 * @brief The Skeleton Implementation Class.
 */
class SomeipExampleSkeletonImpl : public SkeletonClass
{
    using BaseClass = SkeletonClass;

public:
    using BaseClass::BaseClass;

    ara::core::Future<SkeletonClass::exampleMethodOutput> exampleMethod(const uint32_t input) override
    {
        // start_doc_tag_skeleton_heapfree_methods_promise_probe_allocation
        // Calculate the amount of memory needed by the promise
        const size_t requiredPromiseStorage{
            ara::core::pmr::get_size_of_promise_instance<SkeletonClass::exampleMethodOutput>()};

        // Protect probing and actual allocation
        allocMutex_.lock();

        // Check if the promise could be allocated
        if (!promiseResource_.probe_allocation(requiredPromiseStorage))
        {
            // The case of overflow must be handled manually.
            std::cout << "Could not allocate promise" << std::endl;

            // We return default-constructor future object which is by definition not valid.
            return ara::core::Future<SkeletonClass::exampleMethodOutput>{};
        }
        // end_doc_tag_skeleton_heapfree_methods_promise_probe_allocation

        // start_doc_tag_skeleton_heapfree_methods_promise_allocate
        // Create the promise by using the allocator, so that the defined promiseResource is used instead of the heap.
        ara::core::Promise<SkeletonClass::exampleMethodOutput> promise(std::allocator_arg, promiseAllocator_);

        // End of protection for probing and actual allocation
        allocMutex_.unlock();
        // end_doc_tag_skeleton_heapfree_methods_promise_allocate

        SkeletonClass::exampleMethodOutput returnValue;
        returnValue.output = input;

        // The set_value could be deferred in another thread and executed asynchronously later.
        // The promise can be destroyed afterwards. The contained shared-state will continue to live until the
        // future gets destroyed.
        promise.set_value(returnValue);

        // The future of the promise is handed back
        return promise.get_future();
    }

    void exampleMethodFf(const uint32_t input) override
    {
        std::cout << "Fire and Forget Example Method got called with parameter value " << unsigned(input) << "."
                  << std::endl;
    }

private:
    // We define a memory resource to be used for the allocator. Roughly, this is the memory location
    // where the data will be stored. It has to be made sure that it outlives both the promise and the future created in
    // exampleMethod.
    ara::core::pmr::safe_memory_resource promiseResource_{
        ara::core::pmr::get_storage_requirement_of_promise<SkeletonClass::exampleMethodOutput, 10>()};

    // We define an allocator used later to allocate the promise. It has to be made sure that it outlive both the
    // promise and the future created in exampleMethod.
    ara::core::pmr::polymorphic_allocator<int> promiseAllocator_{&promiseResource_};

    // Mutex to protect probing for allocation and actual allocation */
    std::mutex allocMutex_;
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
 * @brief Main function for the COM SOME/IP example's skeleton app.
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
    ara::Runtime::GetInstance("com_example_someip_skeleton");

    // The SOME/IP example's Skeleton instance, it will be used for all examples.
    SomeipExampleSkeletonImpl SomeipExampleSkeletonImpl(SomeipExampleInstance);

    // Before a Skeleton with a Field can be offered, the Field has to be updated at least once.
    SomeipExampleSkeletonImpl.exampleField.RegisterGetHandler(fieldGetter);
    SomeipExampleSkeletonImpl.exampleField.RegisterSetHandler(fieldSetter);
    SomeipExampleSkeletonImpl.exampleField.Update(ExampleStruct{0U});

    auto result = SomeipExampleSkeletonImpl.OfferService();
    if (!result.HasValue())
    {
        std::cerr << "Couldn't offer the SomeipExample service!" << std::endl;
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
        auto result = SomeipExampleSkeletonImpl.exampleEvent.Send(ExampleStruct{value});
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
