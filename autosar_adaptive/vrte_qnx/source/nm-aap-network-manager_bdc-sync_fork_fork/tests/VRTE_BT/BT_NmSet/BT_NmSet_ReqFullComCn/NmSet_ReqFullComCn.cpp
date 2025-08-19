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

/// @defgroup BT_NmSet_ReqFullComCn_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_ReqFullComCn
///     :id: TS_BT_NmSet_ReqFullComCn
///     :status: accepted
///     :tests: SWS_ANM_00033, SWS_ANM_00034, SWS_ANM_00035,
///             PRS_NM_00013, PRS_NM_00074, PRS_NM_00075,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_MESSAGE,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that various setting values(except for timers) are working correctly.
///
///         .. doxygengroup:: BT_NmSet_ReqFullComCn_Test_Cases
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

/// @addtogroup BT_NmSet_ReqFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(except for timers) should work correctly.**
///
/// **Test Steps**
///     1. SM requests kFullCom to NM(CN)
///     2. NM sends and receives NMMsg
///
/// **Expected Result:**
///     | Step1:CN change to kFullCom
///     | Step2:Sent NMMsg's destination port number is 7700
///     | Step2:Sent NMMsg's destination IP is "224.244.224.245"
///     | Step2:Sent NMMsg's position of CBV(0x00) is 0
///     | Step2:Sent NMMsg's position of NodeId is 1
///     | Step2:Sent NMMsg's data length is 2
///     | Step2:Sent NMMsg's value of NodeId is 204(0xCC)
///     | Step2:Sent NMMsg's source IP is "192.168.111.10"
///
/// @endverbatim
TEST(BT_NmSet_ReqFullComCn, Settings)
{
    // receive NMMsg from TestApp(192.168.111.11:1234)
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 10, 1});
    // send order or NMMsg to TestApp(192.168.111.11:4321)
    nm::UdpClient udpClient("192.168.111.11", 4321);
    uint8_t buffer[10] = {0};
    uint8_t recvCnt    = 0;
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    uint32_t noOfDataChecks                       = 0u;
    ara::nm::proxy::NetworkStateProxy* l_proxy[3] = {nullptr, nullptr, nullptr};
    StateMgmtClient stateMgmt;

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    /////////////////////////////////////////////////
    // Step2: FullCom request.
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

    // Check if a NM message that source IP is "192.168.111.10" has been received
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
    EXPECT_EQ(buffer[0], 0x00);
    EXPECT_EQ(buffer[1], 0xCC);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmSet_ReqFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: various setting values(except for timers) should work correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1:Setting values are output correctly to the log
///     |     ChannelConfig[nmNodeId]:204
///     |     nmNetworkAddress:192.168.111.10
///     |     ipv4MulticastIpAddress:224.244.224.245
///     |     udpPort:7700
///     |     nmMsgCycleOffset:0
///     |     nmUserDataLength:0
///     |     nmUserDataOffset:0
///     |     nmNidPosition:1
///     |     nmCbvPosition:0
///     |     allNmMessagesKeepAwake:0
///     |     nmPncParticipation:0
///     | Step1:Sent NMMsg's destination IP is "224.244.224.245"
///     | Step1:Sent NMMsg's destination port number is 7700
///     | Step1:Sent NMMsg's data length is 2
///
/// @endverbatim
TEST(BT_NmSet_ReqFullComCn, SettingsLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_SET_NODEID "204",
            NM_SET_NW_ADDRESS "192.168.111.10",
            NM_SET_MULTI_ADDRESS "224.244.224.245",
            NM_SET_UDPPORT "7700",
            NM_SET_MSGCYCLEOFFSET "0",
            NM_SET_USER_DATALENGTH "0",
            NM_SET_USER_DATAOFFSET "0",
            NM_SET_NID_POS "1",
            NM_SET_CBV_POS "0",
            NM_SET_KEEPAWAKE "0",
            NM_SET_PNCPARTICIPATION "0",

            ENTRY_REPEAT_MESSAGE,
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

        std::regex reg1(NM_CHECK_SENT_MESSAGE "dst_addr: 224.244.224.245 , dst_port: 7700 , length: 2");
        std::cout << "find " << NM_CHECK_SENT_MESSAGE "dst_addr: 224.244.224.245 , dst_port: 7700 , length: 2"
                  << std::endl;
        EXPECT_EQ(std::regex_search(str, reg1), true);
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
