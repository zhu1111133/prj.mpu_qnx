#include "CommonFuncs.h"
#include "SMClient.h"
#include "UdpServerClient.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "ara/nm/networkstate_proxy.h"

#include <chrono>
#include <cstring>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <regex>
#include <signal.h>
#include <thread>

int g_rx_killswitch = 0;

/// @defgroup BT_NmSet_ImmediateAddCn_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_ImmediateAddCn
///     :id: TS_BT_NmSet_ImmediateAddCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that various setting values(Immediate NMMsg and Additional CN State) are working correctly.
///
///         .. doxygengroup:: BT_NmSet_ImmediateAddCn_Test_Cases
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

/// @addtogroup BT_NmSet_ImmediateAddCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(Immediate NMMsg and Additional CN State) should work correctly.**
///
/// **Test Steps**
///     1. Power on nm.
///     2. SM requests kFullCom to NM(CN)
///     3. SM requests kNoCom to NM after 2s(CN)
///     4. SM requests kFullCom to NM after 2s(CN)
///
/// **Expected Result:**
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: Start RepeatMessageTime
///     | Step2: Send immediate NMMsg(valid=none)
///     | Step4: Not change RepeatMessageState to RepeatMessageState
///     | Step4: Not restart RepeatMessageTime
///     | Step4: Not send immediate NMMsg(valid=none)
///
/// @endverbatim
TEST(BT_NmSet_ImmediateAddCn, Settings)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    nm::UdpClient udpClient("192.168.111.11", 4321);

    uint8_t buffer[8] = {0};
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
    // Step2: SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)(CN)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // Change to kFullCom and Notify kFullCom
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Wait for new notifier(RequestedState ->FullCom)(CN)
    std::cout << "Waiting for Notification(CN)" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkRequestedState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_REQ(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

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

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 3);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step3: SM requests kNoCom to NM after 2s(keep RepeatMessageState)(CN)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // Change to kNoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Wait for new notifier(RequestedState ->NoCom)(CN)
    std::cout << "Waiting for Notification(CN)" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkRequestedState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kNoCom);
                NM_RCV_SAMPLEPTR_REQ(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step4: SM requests kFullCom to NM after 2s(keep RepeatMessageState)(CN)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // Change to kFullCom
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Wait for new notifier(RequestedState ->FullCom)(CN)
    std::cout << "Waiting for Notification(CN)" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkRequestedState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_REQ(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Check if NetworkCurrentState is kFullCom(CN)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmSet_ImmediateAddCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(except for timers) should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1:Setting values are output correctly to the log
///     |     nmImmediateNmCycleTime:0.02
///     |     nmImmediateNmTransmissions:2
///     |     nmPnHandleMultipleNetworkRequests:0
///     | Step2:Change BusSleepMode to RepeatMessageState
///     | Step2:Start RepeatMessageTime
///     | Step4:Not change RepeatMessageState to RepeatMessageState
///     | Step4:Not restart RepeatMessageTime
///
/// @endverbatim
TEST(BT_NmSet_ImmediateAddCn, SettingsLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_SET_IMMEDIATE_CYCLETIME "0.02",
            NM_SET_IMMEDIATE_TRANSMISSIONS "2",
            NM_SET_PNHANDLE_MULTI_REQUEST "0",
            ENTRY_REPEAT_MESSAGE,
            START_REPEAT_TIMER,
            NM_NOT_FOUND,
            ENTRY_REPEAT_MESSAGE,
            NM_NOT_FOUND,
            START_REPEAT_TIMER,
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
