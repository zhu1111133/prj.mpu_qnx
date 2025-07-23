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

/// @defgroup BT_NmSet_UnmatchIPv4Cn_Tests Setting tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSet_UnmatchIPv4Cn
///     :id: TS_BT_NmSet_UnmatchIPv4Cn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that unmatch NmInstantiation(serviceInstanceId=1).vlan.ipv4Address and other ipv4Address setting
///             is working correctly.
///
///         .. doxygengroup:: BT_NmSet_UnmatchIPv4Cn_Test_Cases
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

/// @addtogroup BT_NmSet_UnmatchIPv4Cn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: unmatch NmInstantiation(serviceInstanceId=1).vlan.ipv4Address and other ipv4Address setting should work
/// correctly.**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(CN)
///
/// **Expected Result:**
///     | Step1: InstanceId=1 doesnot exist
///     | Step1: InstanceId=2 exist
///     | Step2: CN change to RepeatMessageState
///     | Step2: NM send NMMsg(PNI=0)
///
/// @endverbatim
TEST(BT_NmSet_UnmatchIPv4Cn, UnmatchIPv4Cn)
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
    std::vector<std::string> instanceIdList = {"1", "2", "3", "4"};
    StateMgmtClient stateMgmt(instanceIdList);
    ara::nm::proxy::NetworkStateProxy* l_proxy[4] = {nullptr, nullptr, nullptr, nullptr};

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    testing::internal::CaptureStdout();
    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_EQ(l_proxy[0], nullptr);
    std::string capStr = testing::internal::GetCapturedStdout();
    std::cout << "find " SUBSCRIBE_ERR_HANDLE "1" << std::endl;
    EXPECT_NE(capStr.find(SUBSCRIBE_ERR_HANDLE "1"), std::string::npos);

    l_proxy[1] = stateMgmt.subscribe((char*)"2");
    EXPECT_NE(l_proxy[1], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    auto currentState = stateMgmt.getState((char*)"2");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // Step2: SM requests kFullCom to NM(CN)
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"2");

    // Wait for new notifier(CurrentState ->FullCom)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[1]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_CUR(2)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(10u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Check if NetworkCurrentState is kFullCom(CN)
    currentState = stateMgmt.getState((char*)"2");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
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

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmSet_UnmatchIPv4Cn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: unmatch NmInstantiation(serviceInstanceId=1).vlan.ipv4Address and other ipv4Address setting should work
/// correctly.**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: "NmInstantiation.serviceInstanceId(1).vlan.ipv4Address"(192.168.1.11) doesnot set to nmNetworkAddress
///     | Step1: "NmInstantiation.serviceInstanceId(2).vlan.ipv4Address"(192.168.111.10) set to nmNetworkAddress
///     | Step1: CN change to RepeatMessageState
///
/// @endverbatim
TEST(BT_NmSet_UnmatchIPv4Cn, UnmatchIPv4CnLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            NM_NOT_FOUND,
            NM_SET_NW_ADDRESS "192.168.1.11",
            NM_SET_NW_ADDRESS "192.168.111.10",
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
