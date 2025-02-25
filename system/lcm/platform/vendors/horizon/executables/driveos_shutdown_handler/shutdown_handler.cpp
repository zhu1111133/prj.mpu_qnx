#include "ara/core/initialization.h"
#include "ara/log/logger.h"

#include <cstdlib>  // std::system
#include <cstring>  // std::strcmp
#include <iostream>
#include <thread>

#ifdef VRTE_R2408
#ifdef __cplusplus
extern "C" {
#endif
#include <sys/shutdown.h> //for qnx shutdown API
#include "hb_shutdown.h" //for hb shutdown API

#ifdef __cplusplus
}
#endif
#endif

static ara::log::Logger& logger{ara::log::CreateLogger(ara::core::StringView("SDOS"),
                                                ara::core::StringView("Shutdown OS handler"))};
namespace Executable
{
#ifdef VRTE_R2408
char shutdownReason[] = "Graceful shutdown";
static int shutdownOSCmd()
{
    logger.LogInfo() << "OS shutdown mode: SHUTDOWN_MODE_OS_OFF";
    logger.LogInfo() << "OS shutdown system: SHUTDOWN_REBOOT";
    shutdown_mode_set(SHUTDOWN_MODE_OS_OFF);
    shutdown_system(SHUTDOWN_REBOOT,FLAG_VERBOSE);
    //shutdown_system_with_reason(SHUTDOWN_SYSTEM ,FLAG_VERBOSE ,shutdownReason);
    //shutdown_system_with_reason(SHUTDOWN_REBOOT ,FLAG_VERBOSE ,shutdownReason);
    return EXIT_SUCCESS;
}
#else
static int32_t shutdownOSCmd()
{
    std::cout << "Graceful shutdown start,Linux OS!" << std::endl;
    const std::string command{"reboot osoff"};
    const int32_t ret = std::system(command.c_str());
    return ret;
}
#endif
}

int32_t main(int32_t argc, char** argv)
{
    int32_t retVal = EXIT_SUCCESS;

    constexpr const int32_t MAX_ARGS_NUM = 2;
    if(argc > MAX_ARGS_NUM) {
        std::cout << "Input args is larger then " << MAX_ARGS_NUM << std::endl;
        return EXIT_FAILURE;
    } else if(argc > 1) {
        if(argv == nullptr) {
            std::cout << "Input args is null!" << std::endl;
            return EXIT_FAILURE;
        } else {}
    } else {}

#ifdef VRTE_R2408
    hb_shutdown_init();
#endif

    ara::core::Result<void> rt = ara::core::Initialize();

    if (rt.HasValue())
    {
        logger.LogInfo() << "Lcm trigger OS shutdown start";

        retVal = Executable::shutdownOSCmd();
        if (EXIT_SUCCESS == retVal)
        {
            logger.LogInfo() << "Shutdown OS successfully ";
        }
        else
        {
            logger.LogInfo() << "Shutdown OS failed ";
        }

        logger.LogInfo() << "Lcm trigger OS shutdown end";


        rt = ara::core::Deinitialize();

        if (false == rt.HasValue())
        {
            const ara::core::ErrorCode ec = rt.Error();
            std::cerr << "De-initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

            retVal = EXIT_FAILURE;
        }
    }
    else
    {
        const ara::core::ErrorCode ec = rt.Error();
        std::cerr << "Initialize error: " << ec.Message() << "[" << ec.SupportData() << "]\n";

        retVal = EXIT_FAILURE;
    }

    return retVal;
}
