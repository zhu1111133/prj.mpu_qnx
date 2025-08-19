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

/// @defgroup BT_NmCnStateIm_PrepareBusSleepRcvCnIm_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnStateIm_PrepareBusSleepRcvCnIm
///     :id: TS_BT_NmCnStateIm_PrepareBusSleepRcvCnIm
///     :status: accepted
///     :tests: SWS_ANM_00011, SWS_ANM_00092, SWS_ANM_00094, PRS_NM_00334,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that receiving NMMsg in PrepareBusSleepMode and Immediately NMMsg is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnStateIm_PrepareBusSleepRcvCnIm_Test_Cases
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

/// @addtogroup BT_NmCnStateIm_PrepareBusSleepRcvCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(PrepareBusSleepMode) and Immediately NMMsg should work correctly by receiving NMMsg(CN Only).**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM receive NMMsg(BusSleepMode->RepeatMessageState)
///     3. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///     4. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
///     5. NM receive NMMsg(PrepareBusSleepMode->RepeatMessageState)
///     6. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///     7. SM requests kFullCom to NM(ReadySleepState->RepeatMessageState)
///
/// **Expected Result:**
///     | Step5: Keep kFullCom
///     | Step5: Change PrepareBusSleepMode to RepeatMessageState
///     | Step5: RepeatMessageTime,NMTimeoutTime start timer
///     | Step5: Start send immediate NMMsg
///     | Step7: Keep kFullCom
///     | Step7: Change ReadySleepState to RepeatMessageState
///     | Step7: Start send immeidate NMMsg and restart NMTimeoutTime
///
/// @endverbatim
TEST(BT_NmCnStateIm_PrepareBusSleepRcvCnIm, PrepareBusSleepRcvCnIm)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 2, 1});
    nm::UdpClient udpClient("192.168.111.11", 4321);

    uint8_t buffer[8] = {0};
    std::thread rx(udpServer.ReceivingThread, &udpServer);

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

    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step3: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    // Step4: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime(10s) and NetworkTimeout(7s)" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(16000));

    /////////////////////////////////////////////////
    // Step5: NM receive NMMsg(PrepareBusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
    udpClient.sendUdpMessage(nmMsg);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    /////////////////////////////////////////////////
    // Step6: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime(10s)" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(11000));

    /////////////////////////////////////////////////
    // Step7: SM requests kFullCom to NM(ReadySleepState->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check if current satte is kFullCom
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    // Wait for finishing immediate NMMsg
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // Check count the number of NMMsg sent
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 4);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmCnStateIm_PrepareBusSleepRcvCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(PrepareBusSleepMode) and Immediately NMMsg should work correctly by receiving NMMsg(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines(PrepareBusSleepMode) works correctly by receiving NMMsg(CN Only)
///
/// @endverbatim
TEST(BT_NmCnStateIm_PrepareBusSleepRcvCnIm, PrepareBusSleepRcvCnImLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: NM receive NMMsg(BusSleepMode->RepeatMessageState)
            ENTRY_REPEAT_MESSAGE,
            // Step3: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
            ENTRY_READY_SLEEP,
            // Step4: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
            ENTRY_PREPARE_BUS_SLEEP,
            // Step5: NM receive NMMsg(PrepareBusSleepMode->RepeatMessageState)
            RECEIVED_MESSAGE_SUCCESS,
            ENTRY_REPEAT_MESSAGE,
            // Step5: RepeatMessageTime,NMTimeoutTime start timer
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            // Step5: Start send NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Step6: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
            ENTRY_READY_SLEEP,
            // Step7: SM requests kFullCom to NM(ReadySleepState->RepeatMessageState)
            ENTRY_REPEAT_MESSAGE,
            START_REPEAT_TIMER,
            // Step7: Start send immediate NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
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
