/// @copyright : 2023 ETAS GmbH. All rights reserved.

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/app3" /* unique identifier */

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, char**)
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    // Register sigHandler for SIGINT and SIGTERM.
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        LOG_ERR("Calling signal() failed");
        exit(EXIT_FAILURE);
    }

    TestMethodsSomeipSkeletonImpl methodSomeipSkeleton(app3MethodInstance);
    methodSomeipSkeleton.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
