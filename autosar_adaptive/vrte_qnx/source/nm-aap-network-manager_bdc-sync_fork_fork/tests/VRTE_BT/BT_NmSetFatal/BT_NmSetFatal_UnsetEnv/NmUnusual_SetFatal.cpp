#include "CommonFuncs.h"
#include "SMClient.h"
#include "UdpClient.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "ara/nm/networkstate_proxy.h"

#include <chrono>
#include <cstring>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <signal.h>
#include <thread>

int g_rx_killswitch = 0;

/// @defgroup BT_NmSetFatal_UnsetEnv_Tests Unusual Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSetFatal_UnsetEnv
///     :id: TS_BT_NmSetFatal_UnsetEnv
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that unusual settings (stop NM immediately) is working correctly.
///
///         .. doxygengroup:: BT_NmSetFatal_UnsetEnv_Test_Cases
///             :project: VRTE
/// @endverbatim

void sigHandler(int Sig)
{
    if ((Sig == SIGINT) || (Sig == SIGTERM))
    {
        g_rx_killswitch = 1;
        std::exit(EXIT_SUCCESS);
    }
    else
    {
        { /* code */
        }
    }
}

void sigInit()
{
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler                = sigHandler;
    act.sa_flags                  = 0;
    ara::log::Logger& udpNmLogger = ara::log::CreateLogger("Proxy", "Proxy logger");

    if (-1 == sigaction(SIGINT, &act, NULL))
    {
        udpNmLogger.LogError() << "Cannot register SIGINT";
    }
    if (-1 == sigaction(SIGTERM, &act, NULL))
    {
        udpNmLogger.LogError() << "Cannot register SIGTERM";
    }
}

/// @addtogroup BT_NmSetFatal_UnsetEnv_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should stop without setting ECUCFG_ENV_VAR_ROOTFOLDER.**
///
/// **Test Steps**
///     1. Power on NM
///
/// **Expected Result:**
///     Step1:NM stops and output error log without abort
///
/// @endverbatim
TEST(BT_NmSetFatal_UnsetEnv, FatalLog)
{
    KILL_NM();
    SYNC_LOG();

    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_NOT_FOUND,
            NM_ABORTED,
            NM_NOT_FOUND,
            NM_CONFIG_COULDNOT_LOAD,
            NM_COULDNOT_GET_MACHINE_LIST,
            NM_CONFIG_FATAL_ENDLOG,
        };

        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        bool bNotFound  = false;
        for (const auto& stateLog : stateList)
        {
            if (bNotFound == false)
            {
                if (stateLog.find(NM_NOT_FOUND) != std::string::npos)
                {
                    bNotFound = true;
                    continue;
                }
                std::cout << "find " << stateLog << std::endl;
                pos = str.find(stateLog, pos + 1);
                EXPECT_NE(pos, std::string::npos);
            }
            else
            {
                std::cout << "not find " << stateLog << std::endl;
                EXPECT_EQ(str.find(stateLog, pos + 1), std::string::npos);
                bNotFound = false;
            }
        }
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
}

int main(int argc, char* argv[])
{
    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    ara::core::Result<void> rt = ara::core::Initialize();
    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        KILL_TCPDUMP();
        return 1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    int result = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (!rt.HasValue())
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        KILL_TCPDUMP();
        return 1;
    }
    KILL_NM();
    KILL_TCPDUMP();
    return result;
}
