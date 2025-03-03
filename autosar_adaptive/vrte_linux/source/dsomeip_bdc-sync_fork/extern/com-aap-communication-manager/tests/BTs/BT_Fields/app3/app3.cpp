/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/BT_Field_app3"

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    sem.post();
}

int main(int, char**)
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

    TestControllerSkeletonImpl testControllerSkeletonImpl(testControllerInstance, fieldTest_1_Instance);
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    ara::core::Deinitialize();

    return (EXIT_SUCCESS);
}
