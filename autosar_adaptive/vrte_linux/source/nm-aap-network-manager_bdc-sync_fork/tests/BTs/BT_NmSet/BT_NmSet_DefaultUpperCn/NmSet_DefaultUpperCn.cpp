#include "CommonFuncs.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"

#include <chrono>
#include <cstring>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <signal.h>
#include <thread>

int g_rx_killswitch = 0;

///
/// @defgroup BT_NmSet_DefaultUpperCn_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_DefaultUpperCn
///     :id: TS_BT_NmSet_DefaultUpperCn
///     :status: accepted
///     :tests:
///
///         **Test Design**
///             Testing that various setting values(set the default value if set upper value) are working correctly.
///
///         .. doxygengroup:: BT_NmSet_DefaultUpperCn_Test_Cases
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

///
/// @addtogroup BT_NmSet_DefaultUpperCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(set the default value if set upper value) should work correctly.**
///
/// **Test Steps**
///     1. Power on NM
///     2. Analyze the log
///
/// **Expected Result:**
///     | Step2:Setting values(set the default value if set upper value) are output correctly to the log
///     |  nmMsgCycleTime:1.797694e+308->1
///     |  nmMsgCycleOffset:1.0->0
///     |  nmImmediateNmCycleTime:1.797694e+308->0
///     |  nmImmediateNmTransmissions:1.797694e+308->0
///     |  nmNetworkTimeout:1.797694e+308->2
///     |  nmRepeatMessageTime:1.797694e+308->1
///     |  nmWaitBusSleepTime:1.797694e+308->1
///     |  nmUserDataLength:1->0
///     |  nmUserDataOffset:1->0
///     |  nmNidPosition:2->1
///     |  nmCbvPosition:2->0
///
/// @endverbatim
TEST(BT_NmSet_DefaultUpperCn, SettingLog)
{
    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    KILL_NM();
    SYNC_LOG();
    /////////////////////////////////////////////////
    // Step2: Check log
    /////////////////////////////////////////////////
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_SET_MSGCYCLETIME "1",
            NM_SET_MSGCYCLEOFFSET "0",
            NM_SET_IMMEDIATE_CYCLETIME "0",
            NM_SET_IMMEDIATE_TRANSMISSIONS "0",
            NM_SET_NWTIMEOUT "2",
            NM_SET_REPEATMESSAGETIME "1",
            NM_SET_WAITBUSSLEEPTIME "1",
            NM_SET_USER_DATALENGTH "0",
            NM_SET_USER_DATAOFFSET "0",
            NM_SET_NID_POS "1",
            NM_SET_CBV_POS "0",
        };

        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        std::string findStr;
        for (const auto& stateLog : stateList)
        {
            std::cout << "find " << stateLog << std::endl;
            pos = str.find(stateLog, pos + 1);
            EXPECT_NE(pos, std::string::npos);
        }
    }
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
        KILL_NM();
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
        KILL_NM();
        KILL_TCPDUMP();
        return 1;
    }

    KILL_NM();
    KILL_TCPDUMP();
    return result;
}
