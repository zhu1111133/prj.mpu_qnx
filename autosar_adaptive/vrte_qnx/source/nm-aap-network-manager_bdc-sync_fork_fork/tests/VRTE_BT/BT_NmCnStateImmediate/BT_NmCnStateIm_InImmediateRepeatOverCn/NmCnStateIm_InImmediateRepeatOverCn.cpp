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

/// @defgroup BT_NmCnStateIm_InImmediateRepeatOverCn_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnStateIm_InImmediateRepeatOverCn
///     :id: TS_BT_NmCnStateIm_InImmediateRepeatOverCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that CN Statemachine(RepeatMessageState changes to another state while sending immediate NMMsg) is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnStateIm_InImmediateRepeatOverCn_Test_Cases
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

/// @addtogroup BT_NmCnStateIm_InImmediateRepeatOverCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine (RepeatMessageTime expires while sending immediate NMMsg) should work correctly.**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)(CN)
///     3. RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->NormalOperationState) 
///     4. SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState) 
///     5. SM requests kFullCom to NM(CN)(ReadySleepState->RepeatMessageState) 
///     6. SM requests kNoCom to NM(CN)(Stay in RepeatMessageState) 
///     7. RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->ReadySleepState) 
///
/// **Expected Result:**
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: Start RepeatMessageTime
///     | Step2: Send immediate NMMsg(valid=none)
///     | Step3: Expire RepeatMessageTime
///     | step3: Change RepeatMessageState to NormalOperationState
///     | Step3: Send not immediate NMMsg(valid=none)
///     | Step3: Start MsgCyclicTime
///     | Step4: Change NormalOperationState to ReadySleepState
///     | Step5: Change ReadySleepState to RepeatMessageState
///     | Step6: Keep kFullCom
///     | Step7: Keep kFullCom
///     | Step7: Send immediate NMMsg(valid=none)
///     | Step7: Expire RepeatMessageTime
///     | step7: Change RepeatMessageState to ReadySleepState
///     | Step7: Stop send NMMsg
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateRepeatOverCn, InImmediateRepeatOverCn)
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
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 5);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step3: RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->NormalOperationState) 
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(9000));

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);

    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step4: SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState) 
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(3000);
    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    // Check count the number of NMMsg sent
    EXPECT_EQ(udpServer.getCheckSendNmMsgCount(), 0);

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step5: SM requests kFullCom to NM(CN)(ReadySleepState->RepeatMessageState) 
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 5);

    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step6: SM requests kNoCom to NM(CN)(Stay in RepeatMessageState) 
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step7: RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->ReadySleepState) 
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(9000));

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

/// @addtogroup BT_NmCnStateIm_InImmediateRepeatOverCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine (RepeatMessageTime expires while sending immediate NMMsg) should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines (RepeatMessageTime expires while sending immediate NMMsg) works correctly
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateRepeatOverCn, InImmediateRepeatOverCnLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)(CN,PN1)
            // 2: Change BusSleepMode to RepeatMessageState
            // 2: Start RepeatMessageTime
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            // Step3: RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->NormalOperationState) 
            // 3: Expire RepeatMessageTime
            // 3: Change RepeatMessageState to NormalOperationState
            // 3: Start MsgCyclicTime
            EXPIRE_REPEAT_TIMER,
            ENTRY_NORMAL_OPERATION,
            START_CYCLIC_TIMER,
            EXPIRE_CYCLIC_TIMER,
            RESTART_CYCLIC_TIMER,
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step4: SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState) 
            // 4: Change NormalOperationState to ReadySleepState
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
            // Step5: SM requests kFullCom to NM(CN)(ReadySleepState->RepeatMessageState) 
            // 5: Change ReadySleepState to RepeatMessageState
            // 5: Start RepeatMessageTime
            // 5: Stop MsgCyclicTime
            ENTRY_REPEAT_MESSAGE,
            START_REPEAT_TIMER,
            // Step6: SM requests kNoCom to NM(CN)(RepeatMessageState->RepeatMessageState) 
            // Step7: RepeatMessageTime expires while sending immediate NMMsg(RepeatMessageState->ReadySleepState) 
            // 7: Expire RepeatMessageTime
            // 7: Change RepeatMessageState to ReadySleepState
            EXPIRE_REPEAT_TIMER,
            ENTRY_READY_SLEEP,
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

/// @addtogroup BT_NmCnStateIm_InImmediateRepeatOverCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RepeatMessageTime timer should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: RepeatMessageTime is from 9s to 11s
///
/// @endverbatim
TEST(BT_NmCnStateIm_InImmediateRepeatOverCn, RepeatMessageTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;

    getStartStopTime(NM_LOG_PATH_M1, 0, START_REPEAT_TIMER, EXPIRE_REPEAT_TIMER, start_time, end_time, true, 0);
    EXPECT_LE(8800, end_time - start_time);
    EXPECT_LE(end_time - start_time, 11000);

    start_time = 0;
    end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, 0, START_REPEAT_TIMER, EXPIRE_REPEAT_TIMER, start_time, end_time, true, 1);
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
