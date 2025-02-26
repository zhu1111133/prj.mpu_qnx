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

/// @defgroup BT_NmCnState_ImmediateOnlyCn_Tests CN Statemachine tests(CN)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnState_ImmediateOnlyCn
///     :id: TS_BT_NmCnState_ImmediateOnlyCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that Statemachine in CN (only Immediate is valid) is working correctly(CN).
///
///         .. doxygengroup:: BT_NmCnState_ImmediateOnlyCn_Test_Cases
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

/// @addtogroup BT_NmCnState_ImmediateOnlyCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine (only Immediate is valid) should work correctly by request.**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM receives NMMsg(CN)(BusSleepMode->RepeatMessageState)
///     3. SM requests kFullCom to NM(CN)
///     4. SM requests kNoCom to NM(CN)
///     5. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///     6. SM requests kFullCom to NM(CN)(ReadySleepState->NormalOperationState)
///     7. SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState)
///     8. NMTimeoutTime and WaitBusSleepTime expires(ReadySleepState->PrepareBusSleepMode->BusSleepMode)
///     9. SM requests kFullCom to NM(CN)(BusSleepMode->RepeatMessageState)
///     10. SM requests kNoCom to NM(CN)
///     11. RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
///     12. NM receives NMMsg(CN)(PrepareBusSleepMode->RepeatMessageState)
///     13. RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
///     14. SM requests kFullCom to NM(CN)(PrepareBusSleepMode->RepeatMessageState)
///     15. SM requests kFullCom to NM again(CN)
///
/// **Expected Result:**
///     | Step2: Change to kFullCom and Notify kFullCom(CN)
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: RepeatMessageTime,NMTimeoutTime start timer
///     | Step2: Send immediate NMMsg
///     | Step6: Change ReadySleepState to NormalOperationState
///     | Step6: MsgCyclicTime start timer
///     | Step7: Change NormalOperationState to ReadySleepState
///     | Step9: Change to kFullCom and Notify kFullCom(CN)
///     | Step9: Change BusSleepMode to RepeatMessageState
///     | Step9: Send immediate NMMsg
///     | Step9: RepeatMessageTime,NMTimeoutTime start timer
///     | Step12: Change PrepareBusSleepMode to RepeatMessageState
///     | Step12: RepeatMessageTime,NMTimeoutTime start timer
///     | Step12: Send immediate NMMsg
///     | Step14: Change PrepareBusSleepMode to RepeatMessageState
///     | Step14: RepeatMessageTime,NMTimeoutTime start timer
///     | Step14: Send immediate NMMsg
///     | Step15: Stay RepeatMessageState
///
/// @endverbatim
TEST(BT_NmCnState_ImmediateOnlyCn, ChangeNoComToFullCom)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    nm::UdpClient udpClient("192.168.111.11", 4321);

    uint8_t buffer[2] = {0};
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    uint32_t noOfDataChecks = 0u;
    nm::NmMessage nmMsg(0x55, true);
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[1] = {nullptr};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // Step2: NM receives NMMsg(CN)(BusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);

    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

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

    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step3: SM requests kFullCom to NM(CN)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    
    /////////////////////////////////////////////////
    // Step4: SM requests kNoCom to NM(CN)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    /////////////////////////////////////////////////
    // Step5: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(6000));

    /////////////////////////////////////////////////
    // Step6: SM requests kFullCom to NM(CN)(ReadySleepState->NormalOperationState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step7: SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    /////////////////////////////////////////////////
    // Step8: NMTimeoutTime and WaitBusSleepTime expires(ReadySleepState->PrepareBusSleepMode->BusSleepMode)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(12000));

    // Wait for new notifier(CurrentState ->NoCom)(CN)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kNoCom);
                NM_RCV_SAMPLEPTR_CUR(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    /////////////////////////////////////////////////
    // Step9: SM requests kFullCom to NM(CN)(BusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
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

    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step10: SM requests kNoCom to NM(CN)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    /////////////////////////////////////////////////
    // Step11: RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(16000));

    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step12: NM receives NMMsg(CN)(PrepareBusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step13: RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(16000));

    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step14: SM requests kFullCom to NM(CN)(PrepareBusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step15: SM requests kFullCom to NM again(CN)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");
 
    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmCnState_ImmediateOnlyCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine (only Immediate is valid) should work correctly by request.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines in CN works correctly by request
///
/// @endverbatim
TEST(BT_NmCnState_ImmediateOnlyCn, ChangeNoComToFullComLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: NM receives NMMsg(CN)(BusSleepMode->RepeatMessageState)
            // 2: Change BusSleepMode to RepeatMessageState
            // 2: RepeatMessageTime,NMTimeoutTime start timer
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Step3: SM requests kFullCom to NM(CN)
            // Step4: SM requests kNoCom to NM(CN)
            // Step5: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
            // Step6: SM requests kFullCom to NM(CN)(ReadySleepState->NormalOperationState)
            // 6: Change ReadySleepState to NormalOperationState
            // 6: MsgCyclicTime start timer
            ENTRY_NORMAL_OPERATION,
            EXPIRE_CYCLIC_TIMER,
            RESTART_CYCLIC_TIMER,
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step7: SM requests kNoCom to NM(CN)(NormalOperationState->ReadySleepState)
            // 7: Change NormalOperationState to ReadySleepState
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
            // Step8: NMTimeoutTime and WaitBusSleepTime expires(ReadySleepState->PrepareBusSleepMode->BusSleepMode)
            ENTRY_PREPARE_BUS_SLEEP,
            ENTRY_BUS_SLEEP,
            // Step9: SM requests kFullCom to NM(CN)(BusSleepMode->RepeatMessageState)
            // 9: Change BusSleepMode to RepeatMessageState
            // 9: RepeatMessageTime,NMTimeoutTime start timer
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Step10: SM requests kNoCom to NM(CN)
            // Step11: RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
            ENTRY_PREPARE_BUS_SLEEP,
            // Step12: NM receives NMMsg(CN)(PrepareBusSleepMode->RepeatMessageState)
            // 12: Change PrepareBusSleepMode to RepeatMessageState
            // 12: RepeatMessageTime,NMTimeoutTime start timer
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Step13: RepeatMessageTime and NMTimeoutTime expires(RepeatMessageState->ReadySleepState->PrepareBusSleepMode)
            ENTRY_READY_SLEEP,
            STOP_CYCLIC_TIMER,
            ENTRY_PREPARE_BUS_SLEEP,
            // Step14: SM requests kFullCom to NM(CN)(PrepareBusSleepMode->RepeatMessageState)
            // 14: Change PrepareBusSleepMode to RepeatMessageState
            // 14: RepeatMessageTime,NMTimeoutTime start timer
            ENTRY_REPEAT_MESSAGE,
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Step15: SM requests kFullCom to NM again(CN)
            // 15: Stay RepeatMessageState
            NM_NOT_FOUND,
            ENTRY_REPEAT_MESSAGE,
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
