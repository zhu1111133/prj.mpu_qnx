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

#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl_app1.hpp"
#include "ara/core/initialization.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>

#define APP_NAME "/app5" // unique identifier

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, char** argv)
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

    char processName[] = "BT_Restart_app4";
    std::string appExe(dirname(argv[0]));
    appExe = appExe + "/" + processName;

    TestControllerSkeletonImpl_app1 testControllerSkeletonImpl(app1app5testControllerInstance,
                                                               app4app5testControllerInstance,
                                                               appExe,
                                                               processName);
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
