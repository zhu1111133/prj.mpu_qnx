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

/// @defgroup BT_NmPerformance_longRunCn_Tests Unusual Msg tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmPerformance_longRunCn
///     :id: TS_BT_NmPerformance_longRunCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that long time running(for an hour) is working correctly.
///
///         .. doxygengroup:: BT_NmPerformance_longRunCn_Test_Cases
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
bool bSendNMMsg = false;
void send5Mins()
{
    nm::UdpClient udpClient("192.168.111.11", 4321);
    nm::NmMessage nmMsg(0x55, true);

    nmMsg.setCnOnly();
    nmMsg.setForward();

    uint32_t count = 0;
    while((bSendNMMsg) && (++count <= 300))
    {
        udpClient.sendUdpMessage(nmMsg);

        std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    }
}

/// @addtogroup BT_NmPerformance_longRunCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly running long time(an hour).**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to CN and receives NMMsg from outside
///     3. NM working 5 mins and receiving continuously
///     4. SM requests kNoCom to CN and stop receiving NMMsg
///     5. Step 2-4 continue(12times)
///
/// **Expected Result:**
///     | Step2: Change CN to kFullCom
///     | Step3: NM sends NMMsg
///     | Step4: Change CN to kNoCom
///
/// @endverbatim
TEST(BT_NmPerformance_longRunCn, NmPerformance_longRunCn)
{
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});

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
    // Step5: Step 2-4 continue(12times)
    /////////////////////////////////////////////////
    for(uint32_t i = 0; i < 12; ++i)
    {
        /////////////////////////////////////////////////
        // Step2: SM requests kFullCom to CN and receives NMMsg from outside
        /////////////////////////////////////////////////
        stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

        bSendNMMsg = true;
        std::thread s5(send5Mins);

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
            std::this_thread::sleep_for(std::chrono::milliseconds(10u));
        }
        EXPECT_LT(noOfDataChecks, 30);
        EXPECT_EQ(NetworkStateType::kFullCom, stateMgmt.getState((char*)"1"));

        /////////////////////////////////////////////////
        // Step3: NM working 5 mins and receiving continuously
        /////////////////////////////////////////////////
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
        std::this_thread::sleep_for(std::chrono::milliseconds(300000u));

        /////////////////////////////////////////////////
        // Step4: SM requests kNoCom to CN and stop receiving NMMsg
        /////////////////////////////////////////////////
        stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
        bSendNMMsg = false;
        s5.join();

        std::this_thread::sleep_for(std::chrono::milliseconds(12000u));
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
            std::this_thread::sleep_for(std::chrono::milliseconds(10u));
        }
        EXPECT_LT(noOfDataChecks, 30);
        EXPECT_EQ(NetworkStateType::kNoCom, stateMgmt.getState((char*)"1"));
        std::this_thread::sleep_for(std::chrono::milliseconds(1000u));
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();

    // send end notification to TestApp.
    nm::UdpClient udpClient("192.168.111.11", 4321);
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);

    SYNC_LOG();
}

/// @addtogroup BT_NmPerformance_longRunCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly running long time(an hour).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: Not found core dump
///
/// @endverbatim
TEST(BT_NmPerformance_longRunCn, NmPerformance_longRunCnLog)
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
            NM_ABORTED,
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
