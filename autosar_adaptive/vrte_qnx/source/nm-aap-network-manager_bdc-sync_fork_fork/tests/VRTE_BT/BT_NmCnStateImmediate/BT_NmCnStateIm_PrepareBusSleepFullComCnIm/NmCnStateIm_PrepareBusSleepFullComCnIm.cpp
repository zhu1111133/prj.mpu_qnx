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

/// @defgroup BT_NmCnStateIm_PrepareBusSleepFullComCnIm_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnStateIm_PrepareBusSleepFullComCnIm
///     :id: TS_BT_NmCnStateIm_PrepareBusSleepFullComCnIm
///     :status: accepted
///     :tests: SWS_ANM_00094, PRS_NM_00334,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that request in PrepareBusSleepMode and Immediately NMMsg is working correctly(CN Only).
///
///         .. doxygengroup:: BT_NmCnStateIm_PrepareBusSleepFullComCnIm_Test_Cases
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

/// @addtogroup BT_NmCnStateIm_PrepareBusSleepFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(PrepareBusSleepMode) and Immediately NMMsg should work correctly by request(CN Only).**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
///     3. SM requests kNoCom to NM
///     4. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///     5. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
///     6. SM requests kFullCom to NM(PrepareBusSleepMode->RepeatMessageState)
///
/// **Expected Result:**
///     | Step3: Keep kFullCom
///     | Step3: Send not immediate NMMsg
///     | Step6: Change PrepareBusSleepMode to RepeatMessageState
///     | Step6: RepeatMessageTime,NMTimeoutTime start timer
///     | Step6: Start send immediate NMMsg
///
/// @endverbatim
TEST(BT_NmCnStateIm_PrepareBusSleepFullComCnIm, PrepareBusSleepFullComCnIm)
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
    // Step2: SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);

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
    // Step3: SM requests kNoCom to NM(Keep RepeatMessageState)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1100);
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Check count the number of NMMsg sent
    std::this_thread::sleep_for(std::chrono::milliseconds(1500u));
    EXPECT_GE(udpServer.getCheckSendNmMsgCount(), 1);
    EXPECT_LE(udpServer.getCheckSendNmMsgCount(), 2);
    // Check NMMsg(valid=none)
    udpServer.getLastSendNmMsg(buffer, 2);
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Check if NetworkCurrentState is kFullCom(CN)
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step4: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    // Step5: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime(10s) and NetworkTimeout(7s)" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(13500));

    /////////////////////////////////////////////////
    // Step6: SM requests kFullCom to NM(PrepareBusSleepMode->RepeatMessageState)
    /////////////////////////////////////////////////
    // Start count the number of NMMsg sent
    udpServer.startCheckSendNmMsgCount(1000);
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Keep kFullCom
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

    // Send a NM message to test the NMTimeoutTime timer restart by receiving a NM message
    nmMsg.clearPncId();
    nmMsg.addPncId(16); // PNCID=1
    nmMsg.addPncId(17); // PNCID=2
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmCnStateIm_PrepareBusSleepFullComCnIm_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Request in PrepareBusSleepMode and Immediately NMMsg should work correctly(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines(PrepareBusSleepMode) works correctly by request
///
/// @endverbatim
TEST(BT_NmCnStateIm_PrepareBusSleepFullComCnIm, PrepareBusSleepFullComCnImLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // Step2: SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
            ENTRY_REPEAT_MESSAGE,
            // Step4: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
            ENTRY_READY_SLEEP,
            // Step5: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
            ENTRY_PREPARE_BUS_SLEEP,
            // Step6: SM requests kFullCom to NM(PrepareBusSleepMode->RepeatMessageState)
            ENTRY_REPEAT_MESSAGE,
            // Step6: RepeatMessageTime,MsgCyclicTime,NMTimeoutTime start timer
            // Step6: Start send NMMsg and restart NMTimeoutTime
            // MsgCyclicTime,RepeatMessageTime,NMTimeoutTime start timer
            START_NETWORK_TIMER,
            START_REPEAT_TIMER,
            START_CYCLIC_TIMER,
            // Start send NMMsg and restart NMTimeoutTime
            SENT_MESSAGE_SUCCESS,
            RESTART_NETWORK_TIMER,
            // Receive NMMsg and restart NMTimeoutTime
            RECEIVED_MESSAGE_SUCCESS,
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
