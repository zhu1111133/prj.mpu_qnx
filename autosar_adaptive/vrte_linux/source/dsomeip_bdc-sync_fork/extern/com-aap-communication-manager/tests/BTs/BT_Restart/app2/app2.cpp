/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "SharedBarrier.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/BT_Restart_app2" // unique identifier

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    INFO_PRINTF("Caught signal");
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int argc, char**)
{
    ara::core::Initialize();
    INFO_PRINTF("START");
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

    if (argc == 1)
    {
        INFO_PRINTF("Wait for app3 to become active");
        SharedBarrier Barrier{"barrier_2_procs", 2};
        Barrier.wait();
    }

    INFO_PRINTF("TestController offer");
    TestControllerSkeletonImpl testControllerSkeletonImpl(testControllerInstance);
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    INFO_PRINTF("END");
    return (EXIT_SUCCESS);
}
