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

/// @defgroup BT_NmCnStateIm_RcvNoComtoFullComCnIm_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnStateIm_RcvNoComtoFullComCnIm
///     :id: TS_BT_NmCnStateIm_RcvNoComtoFullComCnIm
///     :status: accepted
///     :tests: SWS_ANM_00092, SWS_ANM_00094, PRS_NM_00334,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that receiving NMMsg in RepeatMessageState and Immediately NMMsg is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnStateIm_RcvNoComtoFullComCnIm_Test_Cases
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

/// @addtogroup BT_NmCnStateIm_RcvNoComtoFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(RepeatMessageState) and Immediately NMMsg should work correctly by receiving NMMsg(CN Only).**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM receives NMMsg(BusSleepMode->RepeatMessageState)
///     3. SM requests kNoCom to NM after sending immediate NMMsg
///     4. NM sends NMMsg continually and receives 
///     5. SM requests kFullCom to NM
///     6. SM requests kNoCom to NM
///     7. SM requests kNoCom to NM
///     8. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///
/// **Expected Result:**
///     | Step2: Keep kFullCom
///     | Step2: Change BusSleepMode to RepeatMessageState
///     | Step2: RepeatMessageTime,NMTimeoutTime start timer
///     | Step2: Start send immediate NMMsg and restart NMTimeoutTime
///     | Step3: Send NMMsg(not immediate)
///     | Step4: Expire and restart MsgCyclicTime and send NMMsg and restart NMTimeoutTime
///     | Step4: Receive NMMsg and restart NMTimeoutTime
///     | Step4: Keep kFullCom
///     | Step5: Change RepeatMessageState to RepeatMessageState
///     | Step5: Stop MsgCyclicTime
///     | Step5: Keep kFullCom
///     | Step5: Start send immediate NMMsg and restart NMTimeoutTime
///     | Step8: Expire RepeatMessageTime
///     | Step8: Change RepeatMessageState to ReadySleepState
///     | Step8: Stop MsgCyclicTime and stop send NMMsg
///
/// @endverbatim
TEST(BT_NmCnStateIm_RcvNoComtoFullComCnIm, RcvNoComtoFullComCnIm)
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
    // Step2: NM receive NMMsg(BusSleepMode->RepeatMessageState)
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

    // Check if NetworkCurrentState is kFullCom(CN)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step3: SM requests kNoCom to NM
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    // set kNoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step4: NM sends NMMsg continually and receives 
    /////////////////////////////////////////////////
    std::cout << "Waiting for sending and receiving NMMsg." << std::endl;
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);

    nmMsg.setCnOnly();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(1500));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step5: SM requests kFullCom to NM
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);

    // set kFullCom
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");
    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step6: SM requests kNoCom to NM
    /////////////////////////////////////////////////
    // set kNoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    // Keep kFullCom
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step7: SM requests kNoCom to NM
    /////////////////////////////////////////////////
    // set kNoCom
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    // Keep kFullCom
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step8: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    /////////////////////////////////////////////////
    std::cout << "Waiting for expiring RepeatMessageTime" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(8000u));

    // Keep kFullCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Not send NMMsg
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

/// @addtogroup BT_NmCnStateIm_RcvNoComtoFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(RepeatMessageMode) and Immediately NMMsg should work correctly by receiving NMMsg(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines(RepeatMessageMode) and Immediately NMMsg works correctly by receiving NMMsg
///
/// @endverbatim
TEST(BT_NmCnStateIm_RcvNoComtoFullComCnIm, RcvNoComtoFullComCnImLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: Change BusSleepMode to RepeatMessageState
            RECEIVED_MESSAGE_SUCCESS,
            ENTRY_REPEAT_MESSAGE,
            // Step2: RepeatMessageTime,NMTimeoutTime start timer
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            // Step2: Start send NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step4: Expire and restart MsgCyclicTime and send NMMsg and restart NMTimeoutTime
            EXPIRE_CYCLIC_TIMER,
            RESTART_CYCLIC_TIMER,
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step4: Receive NMMsg and restart NMTimeoutTime
            RECEIVED_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step5: Change RepeatMessageState to RepeatMessageState
            ENTRY_REPEAT_MESSAGE,
            RESTART_REPEAT_TIMER,
            STOP_CYCLIC_TIMER,
            // Step8: Expire RepeatMessageTime
            EXPIRE_REPEAT_TIMER,
            // Step8: Change RepeatMessageState to ReadySleepState
            ENTRY_READY_SLEEP,
            // Step8: Stop NsgCyclicTime and stop send NMMsg
            STOP_CYCLIC_TIMER,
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

/// @addtogroup BT_NmCnStateIm_RcvNoComtoFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: RepeatMessageTime timer should work correctly(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: RepeatMessage time is from 9s to 11s
///
/// @endverbatim
TEST(BT_NmCnStateIm_RcvNoComtoFullComCnIm, RepeatMessageTime)
{
    // Check interval time
    uint32_t start_time = 0;
    uint32_t end_time   = 0;
    getStartStopTime(NM_LOG_PATH_M1, 0, START_REPEAT_TIMER, EXPIRE_REPEAT_TIMER, start_time, end_time, false, 1);
    EXPECT_LE(8800, end_time - start_time);
    EXPECT_LE(end_time - start_time, 11000);
}

/// @addtogroup BT_NmCnStateIm_RcvNoComtoFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: MsgCyclicTime timer should work correctly in RepeatMessageState(and requested kNoFullCom)(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: MsgCyclicTime time is from 0.9s to 1.1s
///
/// @endverbatim
TEST(BT_NmCnStateIm_RcvNoComtoFullComCnIm, MsgCyclicTimeInRepeatMessageState)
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
    getStartStopTime(NM_LOG_PATH_M1, pos + 1, RESTART_CYCLIC_TIMER, EXPIRE_CYCLIC_TIMER, start_time, end_time, false, 3);
    EXPECT_LE(700, end_time - start_time);
    EXPECT_LE(end_time - start_time, 1100);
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
