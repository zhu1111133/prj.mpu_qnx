//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ac3log/simplelogger.hpp"
//
#include "Definitions.hpp"
#include "TestMethodsSkeletonImpl.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <cassert>
#include <signal.h>
#include <stdlib.h>

#define APP_NAME "/app2" /* unique identifier */

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

int main(int, char*[])
{
    // register sigHandler for SIGINT and SIGTERM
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

    TestMethodsSkeletonImpl testMethodsSkeletonImpl(app1app2InstanceIdentifier);
    auto result = testMethodsSkeletonImpl.OfferService();
    assert(result.HasValue());

    sem.wait();

    return (EXIT_SUCCESS);
}
