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

/// @defgroup BT_NmMsg_CnOnly_Tests Receiving various NMMsg tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmMsg_CnOnly
///     :id: TS_BT_NmMsg_CnOnly
///     :status: accepted
///     :tests: SWS_ANM_00037, SWS_ANM_00038, SWS_ANM_00051, SWS_ANM_00071, SWS_ANM_00091,
///             PRS_NM_00328, PRS_NM_00333, PRS_NM_00405,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that NMMsg is working correctly(CN only).
///
///         .. doxygengroup:: BT_NmMsg_CnOnly_Test_Cases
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

/// @addtogroup BT_NmMsg_CnOnly_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should send a correct NMMsg when receive various NMMsg in CN only valid**
///
/// **Test Steps**
///     1. Power on NM
///     2. Receive NMMsg(PNI=1,PncInfo=All 0)
///     3. Change to kNoCom(CN)
///     4. Receive NMMsg(PNI=0,PncInfo=All 0)
///     5. Change to kNoCom(CN)
///     6. Receive NMMsg(PNI=1,PncInfo=All 1)
///     7. Change to kNoCom(CN)
///     8. Receive NMMsg(PNI=0,PncInfo=All 1)
///
/// **Expected Result:**
///     | Step1: NM does not send NMMsg
///     | Step2,4,6,8: NM sends correct NMMsg
///
/// @endverbatim
TEST(BT_NmMsg_CnOnly, ReceiveValidNMMsg)
{
    // receive NMMsg from TestApp(192.168.111.11:1234)
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    // send order or NMMsg to TestApp(192.168.111.11:4321)
    nm::UdpClient udpClient("192.168.111.11", 4321);
    uint8_t buffer[8] = {0};
    uint8_t recvCnt   = 0;
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    uint32_t noOfDataChecks = 0u;
    nm::NmMessage nmMsg(0x55, true);
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[1] = {nullptr};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    /////////////////////////////////////////////////
    // : Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    std::cout << "Wait 5s (not send NMMsg)(CN=kNoCom)" << std::endl;
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 50; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_EQ(recvCnt, 50);

    /////////////////////////////////////////////////
    // : Check sending NMMsg with receiving NMMsg(PNI=1,PncInfo=all 0)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setForward();
    nmMsg.setPNI(1);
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

    std::cout << "Wait 5s for sending NMMsg" << std::endl;
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 50; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 50);

    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Wait for new notifier(CurrentState -> NoCom)(CN)
    // nmWaitBusSleepTime 3.5s nmNetworkTimeout 7s nmRepeatMessageTime 10s
    std::cout << "Wait 22s for CN to change to kNoCom" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 22; ++noOfDataChecks)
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
        std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    }
    EXPECT_LT(noOfDataChecks, 22);
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // : Check sending NMMsg with receiving NMMsg(PNI=0,PncInfo=all 0)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setForward();
    nmMsg.setPNI(0);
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

    std::cout << "Wait 5s for sending NMMsg" << std::endl;
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 50; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 50);

    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Wait for new notifier(CurrentState -> NoCom)(CN)
    // nmWaitBusSleepTime 3.5s nmNetworkTimeout 7s nmRepeatMessageTime 10s
    std::cout << "Wait 22s for CN to change to kNoCom" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 22; ++noOfDataChecks)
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
        std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    }
    EXPECT_LT(noOfDataChecks, 22);
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // : Check sending NMMsg with receiving NMMsg(PNI=1,PncInfo=all 1)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setForward();
    nmMsg.setPNI(1);
    for (uint8_t pncid = 16; pncid <= 63; ++pncid)
    {
        nmMsg.addPncId(pncid);
    }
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

    std::cout << "Wait 5s for sending NMMsg" << std::endl;
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 50; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 50);

    // Check NMMsg
    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0x00);

    // Wait for new notifier(CurrentState -> NoCom)(CN)
    // nmWaitBusSleepTime 3.5s nmNetworkTimeout 7s nmRepeatMessageTime 10s
    std::cout << "Wait 22s for CN to change to kNoCom" << std::endl;
    for (noOfDataChecks = 0; noOfDataChecks < 22; ++noOfDataChecks)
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
        std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    }
    EXPECT_LT(noOfDataChecks, 22);
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // : Check sending NMMsg with receiving NMMsg(PNI=0,PncInfo=all 1)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setForward();
    nmMsg.setPNI(0);
    for (uint8_t pncid = 16; pncid <= 63; ++pncid)
    {
        nmMsg.addPncId(pncid);
    }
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

    std::cout << "Wait 5s for sending NMMsg" << std::endl;
    udpServer.clearBuffer();
    for (recvCnt = 0; recvCnt < 50; ++recvCnt)
    {
        if (udpServer.getBuffer(buffer, sizeof(buffer)))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    EXPECT_LT(recvCnt, 50);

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

/// @addtogroup BT_NmMsg_CnOnly_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN's state should change with receiving all NMMsg**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines in CN changes state to RepeatMessageState
///
/// @endverbatim
TEST(BT_NmMsg_CnOnly, ReceiveValidNMMsgLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            ENTRY_REPEAT_MESSAGE,
            ENTRY_BUS_SLEEP,
            ENTRY_REPEAT_MESSAGE,
            ENTRY_BUS_SLEEP,
            ENTRY_REPEAT_MESSAGE,
            ENTRY_BUS_SLEEP,
            ENTRY_REPEAT_MESSAGE,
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
