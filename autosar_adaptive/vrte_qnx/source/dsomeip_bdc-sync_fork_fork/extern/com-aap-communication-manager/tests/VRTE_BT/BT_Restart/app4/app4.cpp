//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "SharedBarrier.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/app4" // unique identifier

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    INFO_PRINTF("Caught signal");
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, char**)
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

    TestControllerSkeletonImpl testControllerSkeletonImpl(app4app5testControllerInstance,
                                                          restartInstanceImplicit,
                                                          app1SkeletonInstanceImplicit);
    INFO_PRINTF("TestController offer");
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    INFO_PRINTF("END");
    return (EXIT_SUCCESS);
}
