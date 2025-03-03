//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "TestControllerDefines.hpp"
// #include "TestControllerSkeletonImpl_someip.hpp"
#include "TestControllerSkeletonImpl_implicit.hpp"
// #include "TestControllerSkeletonImpl_explicit.hpp"
#include "ac3log/simplelogger.hpp"
// #include "ara/com/SkeletonMethod.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"
// #include "service_deployment/SkeletonWithMethods.hpp"

#include <signal.h>

#define MQ_APP_NAME "/app3" /* unique identifier */

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

int main(int, char*[])
{
    ara::core::Initialize();
    ara::Runtime::GetInstance(MQ_APP_NAME);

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

    TestControllerSkeletonImpl_implicit testControllerSkeletonImpl_implicit(app3IPC_testController_implicit);
    // TestControllerSkeletonImpl_explicit testControllerSkeletonImpl_explicit(app3IPC_testController_explicit);
    // TestControllerSkeletonImpl_someip testControllerSkeletonImpl_someip(testControllerInstance);

    testControllerSkeletonImpl_implicit.OfferService();
    // testControllerSkeletonImpl_explicit.OfferService();
    // testControllerSkeletonImpl_someip.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
