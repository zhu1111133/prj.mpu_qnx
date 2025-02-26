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

/// @defgroup BT_NmSet_CnTimerCn_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_CnTimerCn
///     :id: TS_BT_NmSet_CnTimerCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that NmRepeatMessageTime, NmMsgCycleTime, NmTimeoutTime and NmWaitBusSleepTime are working
///             correctly.
///
///         .. doxygengroup:: BT_NmSet_CnTimerCn_Test_Cases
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

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmRepeatMessageTime, NmMsgCycleTime, NmTimeoutTime and NmWaitBusSleepTime should work correctly.**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
///     3. NmMsgCycleTime expires(NM sends NMMsg)
///     4. RepeatMessageTime expires(RepeatMessageState->NormalOperationState)
///     5. SM requests kNoCom to NM(NormalOperationState->ReadySleepState)
///     6. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
///     7. WaitBusSleepTime expired(PrepareBusSleepMode->BusSleepMode)
///
/// **Expected Result:**
///     | Step3: NmMsgCycleTime expires in 1.9 to 2.1s
///     | Step4: RepeatMessageTime expires in 7 to 9s
///     | Step6: NetworkTimeout expires in 7.3 to 8.7s
///     | Step7: WaitBusSleepTime expires in 4.15 to 4.85s
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, CnTimerCn)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    nm::UdpClient udpClient("192.168.111.11", 4321);

    uint8_t buffer[8] = {0};
    uint8_t recvCnt   = 0;
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    uint32_t noOfDataChecks = 0u;
    nm::NmMessage nmMsg(0x55, true);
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
    // Step2: SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Change to kFullCom and Notify kFullCom
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Wait for new notifier(CurrentState ->FullCom)(CN)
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

    // Start send NMMsg
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 30; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 30);

    /////////////////////////////////////////////////
    // Step3: NmMsgCycleTime expires(NM sends NMMsg)
    /////////////////////////////////////////////////
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 30; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 30);

    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step4: RepeatMessageTime expires(RepeatMessageState->NormalOperationState)
    /////////////////////////////////////////////////
    std::cout << "Waiting for expiring RepeateMessageTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(8000u));

    /////////////////////////////////////////////////
    // Step5: SM requests kNoCom to NM(NormalOperationState->ReadySleepState)
    /////////////////////////////////////////////////
    // Request NoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    std::this_thread::sleep_for(std::chrono::milliseconds(50u));

    /////////////////////////////////////////////////
    // Step6: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "Waiting for expiring NetworkTimeout" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(8000u));

    /////////////////////////////////////////////////
    // Step7: WaitBusSleepTime expired(PrepareBusSleepMode->BusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "Waiting for expiring NmWaitBusSleepTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(4500u));

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmRepeatMessageTime, NmMsgCycleTime, NmTimeoutTime and NmWaitBusSleepTime should set correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NmRepeatMessageTime, NmMsgCycleTime, NmTimeoutTime and NmWaitBusSleepTime set correctly
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, CnTimerCnSetting)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_SET_MSGCYCLETIME "2",
            NM_SET_NWTIMEOUT "8",
            NM_SET_REPEATMESSAGETIME "8",
            NM_SET_WAITBUSSLEEPTIME "4.5",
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

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmMsgCycleTime should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NmMsgCycleTime works correctly
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, NmMsgCycleTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1,
                     0,
                     std::string(START_CYCLIC_TIMER),
                     std::string(EXPIRE_CYCLIC_TIMER),
                     start_time,
                     end_time,
                     true);
    EXPECT_LE(1700, end_time - start_time);
    EXPECT_LE(end_time - start_time, 2100);
}

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmTimeoutTime should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NmTimeoutTime works correctly
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, NmTimeoutTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1,
                     0,
                     std::string(START_NETWORK_TIMER),
                     std::string(EXPIRE_NETWORK_TIMER),
                     start_time,
                     end_time,
                     true);
    EXPECT_LE(7100, end_time - start_time);
    EXPECT_LE(end_time - start_time, 8700);
}

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmRepeatMessageTime should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NmRepeatMessageTime works correctly
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, NmRepeatMessageTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1,
                     0,
                     std::string(START_REPEAT_TIMER),
                     std::string(EXPIRE_REPEAT_TIMER),
                     start_time,
                     end_time,
                     true);
    EXPECT_LE(6800, end_time - start_time);
    EXPECT_LE(end_time - start_time, 9000);
}

/// @addtogroup BT_NmSet_CnTimerCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NmWaitBusSleepTime should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NmWaitBusSleepTime works correctly
///
/// @endverbatim
TEST(BT_NmSet_CnTimerCn, NmWaitBusSleepTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1,
                     0,
                     std::string(START_WAITBUSSLEEP_TIMER),
                     std::string(EXPIRE_WAITBUSSLEEP_TIMER),
                     start_time,
                     end_time,
                     true);
    EXPECT_LE(3950, end_time - start_time);
    EXPECT_LE(end_time - start_time, 4850);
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
