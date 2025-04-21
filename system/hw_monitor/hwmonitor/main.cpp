#include <unistd.h>
#include <iostream>
#include <signal.h> /*PRQA S 1014,5187 ++*/
#include <string>//#include <string.h>

#include "Log.h"
#include <ara/runtime.h> /*PRQA S 0-9999 EOF*/
#include <ara/exec/execution_client.h>
#include <ara/core/initialization.h>
#include "HwmManager.h"

//using namespace bosch::hwmonitor::main;
using bosch::hwmonitor::main::AppContext;
using bosch::hwmonitor::main::HWMonitorManager;

static void print_usage()
{
    printf("Usage:\n");
    printf(
        "hwmonitor [-h] \n"
        "\n"
        "By default(no user arguments), execute formal feature.\n"
        "otherwise, execute test case using specific option.\n"
        "\n"
        "  -t <threshold>        The threshold of total memory.\n"
        "  -p <threshold>        The threshold of CPU loading.\n"
        "  -h                    Print this message\n"
        "\n"
    );
}



static void signalHandler(int32_t sigNo)
{
    (void)sigNo;
    HWMonitorManager::instance()->exit();
}

int32_t main(int32_t argc, char *argv[])/* PRQA S 1509, 1510 ++ #RB_DEVIATION_rcma Project has more than 1 precess, so has many main functions. ignore this warning */
{
    int32_t ret;
    AppContext cxt;
    const std::string APP_NAME{"/HWMo"}; // unique identifier
    //according to AS demand, decrease to 1.5 mearns 3,221,225,472/2
    cxt.memThreshold = 1610612736; // 3 GB, Due to System reserves 2.9 GB free memory.
    cxt.cpuThreshold = 95; //only if  one of 12 cores usage exceeds 95%, give warning log.
    while ((ret = getopt(argc, argv, ":t:p:h")) != -1)
    {
        switch (ret)
        {
        case 't':
        {
            try
            {
                cxt.memThreshold = std::stoull(optarg, nullptr, 10);
            }
            catch(const std::exception& e)
            {
                fprintf(stderr, "Invalid Argument memThreshold: [E] %s", e.what());
                print_usage();
                return 0;
            }
        }
        break;
        case 'p':
        {
            try
            {
                cxt.cpuThreshold = std::stoul(optarg, nullptr, 10);
            }
            catch(const std::exception& e)
            {
                fprintf(stderr, "Invalid Argument cpuThreshold: [E] %s", e.what());
                print_usage();
                return 0;
            }
        }
        break;
        case '?':
            printf("[Line%d]%s encountered a unrecognized option: %c, argv: %s \n", __LINE__, __func__, optopt, argv[optind - 1]);
            return 0;
        case ':':
            printf("[Line%d]%s option: %c missing argument \n", __LINE__, __func__, ret);
            return 0;
        case 'h':
        default:
            print_usage();
            return 0;
        }
    }

    //Initalize adaptive AUTOSAR middleware components
    ara::core::Result<void> rt { ara::core::Initialize() };

    static_cast<void>(ara::Runtime::GetInstance(APP_NAME)); // This function initialises COM-Runtime

    //Initalize ara::log
    ara::log::Logger _logger{ara::log::CreateLogger("HWMo", "hwmonitor", ara::log::LogLevel::kVerbose)};

    if (rt.HasValue() == false)
    {
        ara::core::ErrorCode ec { rt.Error() };
        LogI() << "ara::core::Initialize failed. " << ec.Message();
        return EXIT_FAILURE;
    }

    HWMonitorManager mgr;

    LogI() << "Memory Threshold: " << cxt.memThreshold << "CPU loading Threshold: " << cxt.cpuThreshold;

    if (!mgr.init(cxt)) {
        LogE() << "HWMonitor Manager Initialize failed. ";
        return EXIT_FAILURE;
    }

    ara::exec::ExecutionClient exec_client;

    auto reportRet = exec_client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    if (reportRet)
    {
        LogV() << "Successfully reported execution state RUNNING";
    }
    else
    {
        LogV() << "Could not report execution state RUNNING, Error code:"<< reportRet.Error();
    }

    //

    signal(SIGINT, &signalHandler);
    signal(SIGTSTP, &signalHandler);
    signal(SIGTERM, &signalHandler);

    LogV() << "RUNNING";

    mgr.exec();

    LogV() << "STOP";
    // release resouce
    mgr.release();

    //release ara::com resouce
    ara::core::Deinitialize();
    return 0;
}
