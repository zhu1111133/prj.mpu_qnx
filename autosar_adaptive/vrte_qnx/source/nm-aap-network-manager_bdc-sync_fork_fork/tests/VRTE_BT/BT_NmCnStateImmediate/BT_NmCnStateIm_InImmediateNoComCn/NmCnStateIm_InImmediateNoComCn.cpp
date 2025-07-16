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

/// @defgroup BT_NmCnStateIm_InImmediateNoComCn_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnStateIm_InImmediateNoComCn
///     :id: TS_BT_NmCnStateIm_InImmediateNoComCn
///     :status: accepted
///     :tests: SWS_ANM_00092, SWS_ANM_00094, PRS_NM_00334,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that CN Statemachine while sending immediate NMMsg is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnStateIm_InImmediateNoComCn_Test_Cases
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

/// @addtogroup BT_NmCnStateIm_InImmediateNoComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine while sending immediate NMMsg should work correctly in NoCom.**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM receives NMMsg(BusSleepMode->RepeatMessageState)(CN)
///     3. SM requests kNoCom to NM while sending immediate NMMsg(CN)
///     4. NM receives NMMsg
///     5. NM finishes sending immediate NMMsg(0.1s * 70times)
///     6. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///
/// **Expected Result:**
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: Start RepeatMessageTime
///     | Step2: Send immediate NMMsg(valid=none)
///     | Step3: Send immediate NMMsg(valid=none) continuously
///     | Step4: Send immediate NMMsg(valid=none) continuously
///     | Step4: Restart NetworkTimeout
///     | Step5: Send not immediate NMMsg(valid=none)
///     | step6: Change RepeatMessageState to ReadySleepState
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateNoComCn, InImmediateNoComCn)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 2, 1});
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
    // Step2: NM receives NMMsg(BusSleepMode->RepeatMessageState)(CN)
    /////////////////////////////////////////////////
    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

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

    std::this_thread::sleep_for(std::chrono::milliseconds(1500));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 5);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    /////////////////////////////////////////////////
    // Step3: SM requests kNoCom to NM while sending immediate NMMsg(CN)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 5);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    /////////////////////////////////////////////////
    // Step4: NM receives NMMsg
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 5);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step5: NM finishes sending immediate NMMsg(0.1s * 70times)
    // Step6: RepeatMessageTime expires(RepeatMessageState->ReadySleepState) 
    /////////////////////////////////////////////////
    std::cout << "Wait for finish sending immediate NMMsg and expire RepeatMessageTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(3500));

    // Stop send NMMsg
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(3000);

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));
    EXPECT_EQ(udpServer.getCheckSendNmMsgCount(), 0);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmCnStateIm_InImmediateNoComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine while sending immediate NMMsg should work correctly in NoCom.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines while sending immediate NMMsg works correctly in FullCom
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateNoComCn, InImmediateNoComCnLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: NM receives NMMsg(BusSleepMode->RepeatMessageState)(CN)
            // 2: Change BusSleepMode to RepeatMessageState
            // 2: Start RepeatMessageTime
            RECEIVED_MESSAGE_SUCCESS,
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            // Step3: SM requests kNoCom to NM while sending immediate NMMsg(CN)
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step4: NM receives NMMsg
            // 4: Restart NetworkTimeout
            RECEIVED_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step5: NM finishes sending immediate NMMsg(0.1s * 70times)
            START_CYCLIC_TIMER,
            // Step6: RepeatMessageTime expires(RepeatMessageState->ReadySleepState) 
            // 6: Change RepeatMessageState to ReadySleepState
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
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

/// @addtogroup BT_NmCnStateIm_InImmediateNoComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RepeatMessageTime timer with immediate NNMsg and additional CNState should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: RepeatMessageTime is from 9s to 11s
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateNoComCn, RepeatMessageTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;

    getStartStopTime(NM_LOG_PATH_M1, 0, START_REPEAT_TIMER, EXPIRE_REPEAT_TIMER, start_time, end_time, true);
    EXPECT_LE(8800, end_time - start_time);
    EXPECT_LE(end_time - start_time, 11000);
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
