//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "SkeletonImpls.hpp"
#include "ara/core/initialization.h"
#include "ara/runtime.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#define APP_NAME "/app3" /* unique identifier */

pipc::utils::Semaphore sem{0, false};

static void sigHandler(int)
{
    // caught SIGINT or SIGTERM, now exit gracefully
    sem.post();
}

void publisher_routine(uint8_t process_index)
{
    ara::core::Initialize();
    std::string app_name = APP_NAME;
    app_name.append("_");
    app_name.append(std::to_string(process_index));
    ara::Runtime::GetInstance(app_name);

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

    TestThreadPoolSkeletonImpl testSkeleton(skeletonIPCInstances[process_index]);
    testSkeleton.OfferService();

    sem.wait();

    exit(EXIT_SUCCESS);
}

int main(int, char*[])
{
    for (uint8_t i = 0; i <= 2; i++)
    {
        pid_t c_pid = fork();
        if (c_pid == -1)
        {
            ERR_PRINTF("fork() failed: %d", errno);
        }
        else if (c_pid == 0)
        {
            publisher_routine(i);
        }
    }

    return (EXIT_SUCCESS);
}
