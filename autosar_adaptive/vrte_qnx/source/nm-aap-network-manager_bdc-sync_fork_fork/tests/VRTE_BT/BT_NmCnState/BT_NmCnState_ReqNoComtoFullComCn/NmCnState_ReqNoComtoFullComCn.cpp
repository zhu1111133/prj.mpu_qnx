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

/// @defgroup BT_NmCnState_ReqNoComtoFullComCn_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnState_ReqNoComtoFullComCn
///     :id: TS_BT_NmCnState_ReqNoComtoFullComCn
///     :status: accepted
///     :tests: SWS_ANM_00005, SWS_ANM_00006, SWS_ANM_00007, SWS_ANM_00008, SWS_ANM_00009,
///             SWS_ANM_00011, SWS_ANM_00013, SWS_ANM_00014, SWS_ANM_00018, SWS_ANM_00020,
///             SWS_ANM_00021, SWS_ANM_00024, SWS_ANM_00028, SWS_ANM_00046, SWS_ANM_00047,
///             SWS_ANM_00062, SWS_ANM_00070,
///             PRS_NM_00102, PRS_NM_00103, PRS_NM_00115, PRS_NM_00237,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP, SC_NM_LOGGING,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that Statemachine in CN is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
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

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine should work correctly by request(Cn Only).**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
///     3. SM requests kFullCom to NM again
///     4. NM sends and receives NMMsg continually
///     5. RepeatMessageTime expires(RepeatMessageState->NormalOperationState)
///     6. NM sends and receives NMMsg continually
///     7. SM requests kNoCom to NM(NormalOperationState->ReadySleepState)
///     8. NM receives NMMsg(PNInfo=All0)
///     9. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
///     10. WaitBusSleepTime expired(PrepareBusSleepMode->BusSleepMode)
///
/// **Expected Result:**
///     | Step2: Change to kFullCom and Notify kFullCom
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: RepeatMessageTime,MsgCyclicTime,NMTimeoutTime start timer
///     | Step2: Start send NMMsg and restart NMTimeoutTime
///     | Step3: Keep kFullCom
///     | Step4: Keep kFullCom
///     | Step4: Expire and restart MsgCyclicTime and send NMMsg and restart NMTimeoutTime
///     | Step4: Receive NMMsg and restart NMTimeoutTime
///     | Step5: Keep kFullCom
///     | Step5: Expire RepeatMessageTime
///     | Step5: Change RepeatMessageState to NormalOperationState
///     | Step6: Keep kFullCom
///     | Step6: Send and receive NMMsg and restart NMTimeoutTime
///     | Step6: Expire and restart MsgCyclicTime and send NMMsg
///     | Step7: Keep kFullCom
///     | Step7: Change NormalOperationState to ReadySleepState
///     | Step7: Stop MsgCyclicTime and stop send NMMsg
///     | Step8: Keep kFullCom
///     | Step8: Restart NMTimeoutTime
///     | Step9: Keep kFullCom
///     | Step9: Expire and stop NetworkTimeout and start WaitBusSleepTime
///     | Step9: Change ReadySleepState to PrepareBusSleepMode
///     | Step10: Change to kNoCom and Notify kNoCom
///     | Step10: Expire WaitBusSleepTime
///     | Step10: Change PrepareBusSleepMode to BusSleepMode
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullComCn, ChangeNoComToFullCom)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 2, 1});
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
    // Step3: SM requests kFullCom to NM again
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step4: NM sends and receives NMMsg continually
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

    // Send a NM message to test the NMTimeoutTime timer restart by receiving a NM message
    nmMsg.setCnOnly();
    nmMsg.setForward();
    std::this_thread::sleep_for(std::chrono::milliseconds(1500u));
    udpClient.sendUdpMessage(nmMsg);

    /////////////////////////////////////////////////
    // Step5: RepeatMessageTime expires(RepeatMessageState->NormalOperationState)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(8500u));
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step6: NM sends and receives NMMsg continually
    /////////////////////////////////////////////////

    std::this_thread::sleep_for(std::chrono::milliseconds(2000u));
    // Send a NM message to test the NMTimeoutTime timer restart by receiving a NM message
    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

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
    // Step7: SM requests kNoCom to NM(NormalOperationState->ReadySleepState)
    /////////////////////////////////////////////////
    // Request NoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Stop send NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 10; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_EQ(recvCnt, 10);

    /////////////////////////////////////////////////
    // Step8: NM receives NMMsg(PNInfo=All0)
    /////////////////////////////////////////////////
    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step9: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "wait for changing to PrepareBusSleepMode" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(7000u));
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step10: WaitBusSleepTime expired(PrepareBusSleepMode->BusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "wait for changing to BusSleepMode" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(3500u));
    // Change to kNoCom and Notify kNoCom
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

    // Check if NetworkCurrentState is kNoCom(CN)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine should work correctly by request(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines in CN works correctly by request(Cn Only)
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullCom, ChangeNoComToFullComLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
            // Change BusSleepMode to RepeatMessageState
            ENTRY_REPEAT_MESSAGE,
            // MsgCyclicTime,RepeatMessageTime,NMTimeoutTime start timer
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Start send NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step4. NM sends and receives NMMsg continually
            // Receive NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            RECEIVED_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Expire and restart MsgCyclicTime and send NMMsg
            EXPIRE_CYCLIC_TIMER,
            RESTART_CYCLIC_TIMER,
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step5. RepeatMessageTime expires(RepeatMessageState->NormalOperationState)
            // Expire RepeatMessageTime
            EXPIRE_REPEAT_TIMER,
            // Change RepeatMessageState to NormalOperationState
            ENTRY_NORMAL_OPERATION,
            // Step6. NM sends and receives NMMsg continually
            // Send and receive NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            RECEIVED_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Expire and restart MsgCyclicTime and send NMMsg
            EXPIRE_CYCLIC_TIMER,
            RESTART_CYCLIC_TIMER,
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step7. SM requests kNoCom to NM(NormalOperationState->ReadySleepState)
            // Change NormalOperationState to ReadySleepState
            ENTRY_READY_SLEEP,
            // Stop MsgCyclicTime
            STOP_CYCLIC_TIMER,
            // Step8. NM receives NMMsg(PNInfo=All0)
            // Restart NMTimeoutTime
            RECEIVED_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step9. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
            // Expire and stop NetworkTimeout and start WaitBusSleepTime
            // Change ReadySleepState to PrepareBusSleepMode
            EXPIRE_NETWORK_TIMER,
            STOP_NETWORK_TIMER,
            ENTRY_PREPARE_BUS_SLEEP,
            START_WAITBUSSLEEP_TIMER,
            // Step10. WaitBusSleepTime expired(PrepareBusSleepMode->BusSleepMode)
            // Expire WaitBusSleepTime
            // Change PrepareBusSleepMode to BusSleepMode
            EXPIRE_WAITBUSSLEEP_TIMER,
            ENTRY_BUS_SLEEP,
        };
        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        for (const auto& stateLog : stateList)
        {
            std::cout << "find " << stateLog << std::endl;
            pos = str.find(stateLog, pos + 1);
            EXPECT_NE(pos, std::string::npos);
        }
    }
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RepeatMessageTime timer should work correctly(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: RepeatMessage time is from 9s to 11s
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullCom, ChangeNoComToFullComRepeatMessageTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, 0, START_REPEAT_TIMER, EXPIRE_REPEAT_TIMER, start_time, end_time);
    EXPECT_LE(8800, end_time - start_time);
    EXPECT_LE(end_time - start_time, 11000);
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MsgCyclicTime timer should work correctly in RepeatMessageState(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: MsgCyclicTime time is from 0.9s to 1.1s
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullCom, ChangeNoComToFullComMsgCyclicTimeInRepeatMessageState)
{
    std::size_t pos = 0;
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        pos = str.find(ENTRY_REPEAT_MESSAGE);
        EXPECT_NE(pos, std::string::npos);
    }

    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, pos + 1, RESTART_CYCLIC_TIMER, EXPIRE_CYCLIC_TIMER, start_time, end_time);
    EXPECT_LE(700, end_time - start_time);
    EXPECT_LE(end_time - start_time, 1100);
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MsgCyclicTime timer should work correctly in NormalOperationState(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: MsgCyclicTime time is from 0.9s to 1.1s
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullCom, ChangeNoComToFullComMsgCyclicTimeInNormalOperationState)
{
    std::size_t pos = 0;
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        pos = str.find(ENTRY_NORMAL_OPERATION);
        EXPECT_NE(pos, std::string::npos);
    }

    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, pos + 1, RESTART_CYCLIC_TIMER, EXPIRE_CYCLIC_TIMER, start_time, end_time);
    EXPECT_LE(700, end_time - start_time);
    EXPECT_LE(end_time - start_time, 1100);
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NMTimeoutTime timer should work correctly(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: NMTimeoutTime time is from 6.3s to 7.7s
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullCom, ChangeNoComToFullComNMTimeoutTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, 0, START_NETWORK_TIMER, EXPIRE_NETWORK_TIMER, start_time, end_time, true);
    EXPECT_LE(6100, end_time - start_time);
    EXPECT_LE(end_time - start_time, 7700);
}

/// @addtogroup BT_NmCnState_ReqNoComtoFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: WaitBusSleepTime timer should work correctly(Cn Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: WaitBusSleepTime time is from 3.15s to 3.85s
///
/// @endverbatim
TEST(BT_NmCnState_ReqNoComtoFullComCn, ChangeNoComToFullComWaitBusSleepTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, 0, START_WAITBUSSLEEP_TIMER, EXPIRE_WAITBUSSLEEP_TIMER, start_time, end_time);
    EXPECT_LE(2950, end_time - start_time);
    EXPECT_LE(end_time - start_time, 3850);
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
