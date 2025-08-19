/// @copyright : 2023 ETAS GmbH. All rights reserved.

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/app2" /* unique identifier */

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(APP_NAME);

    // register sigHandler for SIGINT and SIGTERM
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

    TestMethodsIpcSkeletonImpl methodIpcSkeleton(app2MethodInstance);
    methodIpcSkeleton.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
