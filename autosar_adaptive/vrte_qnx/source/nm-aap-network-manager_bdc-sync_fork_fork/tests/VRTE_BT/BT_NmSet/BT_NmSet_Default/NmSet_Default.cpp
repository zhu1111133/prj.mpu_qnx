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

/// @defgroup BT_NmSet_Default_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_Default
///     :id: TS_BT_NmSet_Default
///     :status: accepted
///     :tests: PRS_NM_00013, PRS_NM_00074, PRS_NM_00075,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that various setting values(set the default value if not set) are working correctly.
///
///         .. doxygengroup:: BT_NmSet_Default_Test_Cases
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

/// @addtogroup BT_NmSet_Default_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(set the default value if not set) should work correctly.**
///
/// **Test Steps**
///     1. Power on NM
///     2. Analyze the log
///
/// **Expected Result:**
///     | Step2: Setting values(set the default value if not set) are output correctly to the log
///     |  nmPncParticipation:0
///     |  nmCbvPosition:0
///     |  nmMsgCycleTime:1
///     |  nmImmediateNmCycleTime:0
///     |  nmImmediateNmTransmissions:0
///     |  nmNetworkTimeout:2
///     |  nmNidPosition:1
///     |  nmRepeatMessageTime:1
///     |  nmUserDataLength:0
///     |  nmUserDataOffset:0
///     |  nmWaitBusSleepTime:1
///     |  allNmMessagesKeepAwake:0
///     |  nmPnHandleMultipleNetworkRequests:0
///     |  nmMsgCycleOffset:0
///
/// @endverbatim
TEST(BT_NmSet_Default, SettingLog)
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
            NM_SET_KEEPAWAKE "0",
            NM_SET_PNHANDLE_MULTI_REQUEST "0",
            NM_SET_PNCPARTICIPATION "0",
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
