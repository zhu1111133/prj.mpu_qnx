// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2017-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

#include "Definitions.hpp"
#include "MethodSkeletonImpl.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerSkeletonImpl.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "utils_new.h"

#include <chrono>
#include <memory>
#include <thread>

#define APP_NAME "/app3" /* unique identifier */

using namespace com::bosch::vrte::com::it::method;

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
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }

    IMethodApp3SkeletonImpl methodApp3Skeleton(IMethodApp3Instance);
    methodApp3Skeleton.OfferService();

    TestControllerSkeletonImpl testControllerSkeletonImpl(testControllerInstance);
    testControllerSkeletonImpl.OfferService();

    sem.wait();
    return (EXIT_SUCCESS);
}
