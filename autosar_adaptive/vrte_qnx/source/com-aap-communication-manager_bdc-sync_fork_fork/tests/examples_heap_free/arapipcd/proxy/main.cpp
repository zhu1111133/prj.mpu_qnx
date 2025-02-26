// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation

#include "common.hpp"
#include "vrte/com/examples/arapipcdexample_proxy.h"

#include <iostream>

using namespace std::chrono_literals;

using vrte::com::examples::Outputinc;
using ProxyClass = vrte::com::examples::proxy::ArapipcdExampleProxy;

/**
 * @brief Main function for the COM arapipcd example's proxy app.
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
    ara::Runtime::GetInstance("com_example_arapipcd_proxy");

    // The arapipcd example's Proxy instance, it will be used for all examples.
    std::unique_ptr<ProxyClass> arapipcdExampleProxy;

    // Find the Skeleton and set up the Proxy.
    {
        std::cout << "Using FindService to find the Skeleton instance." << std::endl;
        for (size_t i = 0U; i < 10U; i++)
        {
            auto result = ProxyClass::FindService(arapipcdExampleInstance);
            if (result.HasValue() && result.Value().size() > 0U)
            {
                arapipcdExampleProxy = std::make_unique<ProxyClass>(result.Value()[0]);
                break;
            }
            std::this_thread::sleep_for(1s);
        }
        if (arapipcdExampleProxy == nullptr)
        {
            std::cerr << "Couldn't find Skeleton instance!" << std::endl;
            std::abort();
        }
    }

    std::cout << "--- Start of arapipcd example ---" << std::endl;

    for (uint8_t input = 0; input < 10; input++)
    {
        ara::core::Future<Outputinc> future = arapipcdExampleProxy->inc(input);
        future.wait_for(1s);
        if (future.is_ready())
        {
            ara::core::Result<Outputinc> result = future.GetResult();
            if (result.HasValue())
            {
                std::cout << "Called inc method with parameter value " << static_cast<int>(input)
                          << " and received return value " << static_cast<int>(result->output) << "." << std::endl;
            }
            else
            {
                std::cout << "Called inc method with parameter value " << static_cast<int>(input)
                          << " and received an error." << std::endl;
            }
        }
        // The sleep is used to ensure, that the test controller terminates the apps as required
        std::this_thread::sleep_for(500ms);
    }

    std::cout << "--- End of arapipcd example ---" << std::endl;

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
