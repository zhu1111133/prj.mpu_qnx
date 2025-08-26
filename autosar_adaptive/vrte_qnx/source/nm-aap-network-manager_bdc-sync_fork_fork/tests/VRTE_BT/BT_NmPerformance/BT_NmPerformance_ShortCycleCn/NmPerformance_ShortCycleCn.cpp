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
int g_sending       = 0;

/// @defgroup BT_NmPerformance_ShortCycleCn_Tests Performance tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmPerformance_ShortCycleCn
///     :id: TS_BT_NmPerformance_ShortCycleCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that NM receiving NMMsg once at 10ms is working correctly.
///
///         .. doxygengroup:: BT_NmPerformance_ShortCycleCn_Test_Cases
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

static void sendMessages(uint32_t sendtimes, uint32_t interval)
{
    g_sending = 1;
    nm::UdpClient udpClient("192.168.111.11", 4321);
    nm::NmMessage nmMsg(0x55, true);
    uint32_t count = 0;

    nmMsg.setCnOnly();
    nmMsg.setForward();
    while (g_sending)
    {
        if (++count > sendtimes)
        {
            break;
        }
        udpClient.sendUdpMessage(nmMsg);
        std::this_thread::sleep_for(std::chrono::milliseconds(interval));
    }
}

/// @addtogroup BT_NmPerformance_ShortCycleCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly receiving NMMsg once a ms from outside.**
///
/// **Test Steps**
///     1. Power on NM
///     2. NM receives NMMsg once a ms from outside continuously
///     3. NM doesnot receive NMMsg
///
/// **Expected Result:**
///     | Step2: Change CN to kFullCom and notify
///     | Step2: Keep CN kFullCom
///     | Step3: Change CN to kNoCom
///
/// @endverbatim
TEST(BT_NmPerformance_ShortCycleCn, NmPerformance_ShortCycleCn)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    nm::NmMessage nmMsg(0x55, true);
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[3] = {nullptr, nullptr, nullptr};
    bool rcvNofityFlg[2][3] = {{false,false,false},{false,false,false}};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    //  Step2: NM receives NMMsg from outside continuously
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(1000u));

    l_proxy[0]->NetworkCurrentState.SetReceiveHandler([&]() {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_CUR(1);
                rcvNofityFlg[0][0] = true;
            },
            1);
    });

    std::cout << "Receiving NMMsg from outside" << std::endl;
    // send NMMsg to NM from outside 1200 times(interval 10ms)
    std::thread sendMes(sendMessages, 1200, 10);

    std::this_thread::sleep_for(std::chrono::milliseconds(12000u));
    g_sending = 0;
    sendMes.join();

    EXPECT_TRUE(rcvNofityFlg[0][0]);
    EXPECT_EQ(NetworkStateType::kFullCom, stateMgmt.getState((char*)"1"));

    l_proxy[0]->NetworkCurrentState.UnsetReceiveHandler();
    l_proxy[0]->NetworkCurrentState.SetReceiveHandler([&]() {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kNoCom);
                NM_RCV_SAMPLEPTR_CUR(1);
                rcvNofityFlg[1][0] = true;
            },
            1);
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(6000u));

    EXPECT_FALSE(rcvNofityFlg[1][0]);
    EXPECT_EQ(NetworkStateType::kFullCom, stateMgmt.getState((char*)"1"));

    std::cout << "Waiting for changing CN to kNoCom" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    EXPECT_TRUE(rcvNofityFlg[1][0]);
    EXPECT_EQ(NetworkStateType::kNoCom, stateMgmt.getState((char*)"1"));

    std::this_thread::sleep_for(std::chrono::milliseconds(1000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    nm::UdpClient udpClient("192.168.111.11", 4321);
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmPerformance_ShortCycleCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly receiving NMMsg once a ms from outside.**
///
/// **Test Steps**
///     1. Analyze the log(state change)
///
/// **Expected Result:**
///     | Step1: StateMachines in CN work correctly
///
/// @endverbatim
TEST(BT_NmPerformance_ShortCycleCn, NmPerformance_ShortCycleCnLog)
{
    std::ifstream ifs(NM_LOG_PATH_M1, std::ios::in);
    if (ifs.fail())
    {
        EXPECT_EQ(ifs.fail(), false);
    }
    else
    {
        std::vector<std::string> stateList = {
            // CN
            NM_NOT_FOUND,
            ENTRY_NORMAL_OPERATION,
            RECEIVED_MESSAGE_SUCCESS,
            ENTRY_REPEAT_MESSAGE,
            SENT_MESSAGE_SUCCESS,
            ENTRY_READY_SLEEP,
            ENTRY_PREPARE_BUS_SLEEP,
            ENTRY_BUS_SLEEP,
            NM_SEPARATOR,
        };

        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        bool bNotFound  = false;
        for (const auto& stateLog : stateList)
        {
            if (stateLog.find(NM_SEPARATOR) != std::string::npos)
            {
                pos = 0;
                continue;
            }
            else if (bNotFound == false)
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
