#include "CommonFuncs.h"
#include "NmChannelConfig.h"
#include "SMClient.h"
#include "UdpServerClient.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "ara/nm/networkstate_proxy.h"

#include <chrono>
#include <cstring>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <signal.h>
#include <thread>

int g_rx_killswitch = 0;

/// @defgroup BT_NmUnusual_MsgDisableCn_Tests Unusual Msg tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmUnusual_MsgDisableCn
///     :id: TS_BT_NmUnusual_MsgDisableCn
///     :status: accepted
///     :tests: SWS_ANM_00012, SWS_ANM_00017,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that NM cannot send and receive NMMsg (on RepeatMessageState and NormalOperationState) is working
///             correctly.
///
///         .. doxygengroup:: BT_NmUnusual_MsgDisableCn_Test_Cases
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

/// @addtogroup BT_NmUnusual_MsgDisableCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly without receiving and sending NMMsg(on RepeatMessageState and
/// NormalOperationState).**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM cannot send and receive NMMsg
///     3. SM requests to kFullCom(CN)(->RepeatMessageState)
///     4. NetworkTimeout expires
///     5. RepeatMessageTime expires(->NormalOperationState)
///     6. NetworkTimeout expires
///
/// **Expected Result:**
///     | Step3: Change to kFullCom(CN)
///     | Step3: Change to RepeatMessagaState(CN)
///     | Step4: Expire and restart NetworkTimeout
///     | Step5: Change to NormalOperationState
///     | Step6: Expire and restart NetworkTimeout
///
/// @endverbatim
TEST(BT_NmUnusual_MsgDisableCn, MsgDisableCn)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    nm::UdpClient udpClient("192.168.111.11", 4321);

    std::thread rx(udpServer.ReceivingThread, &udpServer);

    uint32_t noOfDataChecks = 0u;
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[3] = {nullptr, nullptr, nullptr};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // Step:2: NM cannot send and receive NMMsg
    /////////////////////////////////////////////////
    /////////////////////////////////////////////////
    // Step:3: SM requests to kFullCom(CN)(->RepeatMessageState)
    /////////////////////////////////////////////////
    // request kFullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Wait for new notifier(CN)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_CUR(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Check if NetworkCurrentState is kFullCom(CN)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step4: NetworkTimeout expires
    /////////////////////////////////////////////////
    /////////////////////////////////////////////////
    // Step5: RepeatMessageTime expires(->NormalOperationState)
    /////////////////////////////////////////////////
    /////////////////////////////////////////////////
    // Step6: NetworkTimeout expires
    /////////////////////////////////////////////////
    std::cout << "Wait for 17s" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(17000u));

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmUnusual_MsgDisableCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly receiving too long NMMsg.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: Change to RepeatMessageState(CN)
///     | Step1: Expire and restart NetworkTimeout
///     | Step1: Expire RepeatMessageTime
///     | Step1: Change to NormalOperationState(CN)
///     | Step1: Expire and restart NetworkTimeout
///
/// @endverbatim
TEST(BT_NmUnusual_MsgDisableCn, MsgDisableCnLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_NOT_FOUND,
            SENT_MESSAGE_SUCCESS,
            NM_NOT_FOUND,
            RECEIVED_MESSAGE_SUCCESS,
            ENTRY_REPEAT_MESSAGE,
            EXPIRE_NETWORK_TIMER,
            RESTART_NETWORK_TIMER,
            EXPIRE_REPEAT_TIMER,
            ENTRY_NORMAL_OPERATION,
            EXPIRE_NETWORK_TIMER,
            RESTART_NETWORK_TIMER,
            NM_NOT_FOUND,
            NM_ABORTED,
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

    sigInit();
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
    std::cout << "wait for finishing App2..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));
    return result;
}
