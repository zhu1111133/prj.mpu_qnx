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

int subscription_state = 0;
int not_first_start    = 0;
int g_rx_killswitch    = 0;

/// @defgroup BT_NmStartStop_StartStopCn_Tests NM starts and stops in kNoCom tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmStartStop_StartStopCn
///     :id: TS_BT_NmStartStop_StartStopCn
///     :status: accepted
///     :tests: SWS_ANM_00088, SWS_ANM_00090,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that NM starting and stopping is working correctly.
///
///         .. doxygengroup:: BT_NmStartStop_StartStopCn_Test_Cases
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

/// @addtogroup BT_NmStartStop_StartStopCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should start and stop successfully in kNoCom**
///
/// **Test Steps**
///     1. Start NM
///     2. Stop NM with reveiving SIGTERM
///
/// **Expected Result:**
///     | Step1:Start NM successfully and CN is kNoCom
///     | Step2:Stop NM successfully
///
/// @endverbatim
TEST(BT_NmStartStop_StartStopCn, NoCom)
{
    ara::nm::proxy::NetworkStateProxy* l_proxy = nullptr;
    StateMgmtClient stateMgmt;

    l_proxy = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy, nullptr);

    /////////////////////////////////////////////////
    // : Power on nm.
    /////////////////////////////////////////////////
    auto requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(requestedState, NetworkStateType::kNoCom);
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    /////////////////////////////////////////////////
    // : NM receive SIGTERM
    /////////////////////////////////////////////////
    std::cout << "send SIGTERM to rb-nm" << std::endl;
    SEND_SIGTERM_TO_NM();

    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    SYNC_LOG();
    // waiting flush log file.
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
}

/// @addtogroup BT_NmStartStop_StartStopCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should start and stop successfully in kNoCom**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1:NM start and stop successfully
///
/// @endverbatim
TEST(BT_NmStartStop_StartStopCn, NoComLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        std::cout << "not find " SENT_MESSAGE_SUCCESS << std::endl;
        EXPECT_EQ(str.find(SENT_MESSAGE_SUCCESS, pos + 1), std::string::npos);
        std::cout << "find " NM_INITIALIZE_COMPLETED << std::endl;
        pos = str.find(NM_INITIALIZE_COMPLETED, pos + 1);
        EXPECT_NE(pos, std::string::npos);
        std::cout << "find " NM_TERMINATE_COMPLETED << std::endl;
        pos = str.find(NM_TERMINATE_COMPLETED, pos + 1);
        EXPECT_NE(pos, std::string::npos);
        std::cout << "not find " NM_ABORTED << std::endl;
        pos = str.find(NM_ABORTED, pos + 1);
        EXPECT_EQ(pos, std::string::npos);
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
