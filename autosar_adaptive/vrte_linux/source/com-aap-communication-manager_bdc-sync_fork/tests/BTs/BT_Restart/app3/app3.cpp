/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6
#include "ProcUtil.hpp"
#include "SharedBarrier.hpp"
#include "TestControllerDefines.hpp"
#include "ac3log/simplelogger.hpp"
#include "ara/core/initialization.h"
#include "pipc/utils/Semaphore.hpp"

#include <chrono>
#include <libgen.h>
#include <signal.h>
#include <sys/wait.h>

using namespace std::chrono_literals;

pipc::utils::Semaphore sem{0, false};

/** @brief Starts the process.*/
static void SpawnProcess(char* path, char* processName)
{
    std::string exePath(dirname(path));
    exePath                    = exePath + "/" + processName;
    const char* const dummyArg = "x";
    const char* const argv[]   = {processName, dummyArg, nullptr};
    pid_t childPid;
    auto spawnRv = posix_spawn(&childPid, exePath.c_str(), nullptr, nullptr, const_cast<char* const*>(argv), environ);
    if (spawnRv != 0)
    {
        std::cerr << "posix_spawn() failed:" << errno << std::endl;
    }
}

static void sigHandler(int)
{
    INFO_PRINTF("Caught signal");
    // Caught SIGINT or SIGTERM, now exit gracefully.
    sem.post();
}

int main(int, char* argv[])
{
    ara::core::Initialize();
    INFO_PRINTF("START");

    // Register sigHandler for SIGINT and SIGTERM.
    if (signal(SIGINT, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }
    if (signal(SIGTERM, &sigHandler) == SIG_ERR)
    {
        exit(EXIT_FAILURE);
    }

    INFO_PRINTF("Wait for app2 to become active");
    SharedBarrier Barrier{"barrier_2_procs", 2};
    Barrier.wait();

    INFO_PRINTF("Wait for app2 to become inactive");
    WaitForChangeProcessState("BT_Restart_app2", false);

    // One second sleep because of race condition between app2 restart and daemon disconnect.
    // PWI 41219
    std::this_thread::sleep_for(1s);

    INFO_PRINTF("Start app2");
    char processName[] = "BT_Restart_app2";
    SpawnProcess(argv[0], processName);
    sem.wait();

    INFO_PRINTF("END");
    return (EXIT_SUCCESS);
}
