#include "ac3log/simplelogger.hpp"
//
#include "TestControllerSkeletonImpl.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"

#include <signal.h>
#include <stdlib.h>

#define MQ_APP_NAME "/app2" /* unique identifier */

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

    // initialize runtime
    ara::Runtime::GetInstance(MQ_APP_NAME);

    TestControllerSkeletonImpl testControllerSkeletonImpl(app1app2ControllerInstance);
    testControllerSkeletonImpl.OfferService();

    sem.wait();

    return (EXIT_SUCCESS);
}
