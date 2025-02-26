/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/app3" /* unique identifier */
using namespace com::testing::skeleton;

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    // Register sigHandler for SIGINT and SIGTERM.
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }

    TestControllerSkeletonImpl testControllerSkeletonImpl(testControllerInstance);
    testControllerSkeletonImpl.OfferService();
    sem.wait();

    ara::core::Deinitialize();
    return (EXIT_SUCCESS);
}
