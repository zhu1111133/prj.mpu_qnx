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

/// @defgroup BT_NmMsg_Rcv0_1_8_Tests receiveing NMMsg to filter tests(PNCID=1,8)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmMsg_Rcv0_1_8
///     :id: TS_BT_NmMsg_Rcv0_1_8
///     :status: accepted
///     :tests: PRS_NM_00329, PRS_NM_00337, PRS_NM_00407,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that StateMachine and NM receiving NMMsg to filter is working correctly(PNCID=1,8).
///
///         .. doxygengroup:: BT_NmMsg_Rcv0_1_8_Test_Cases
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

/// @addtogroup BT_NmMsg_Rcv0_1_8_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should not send NMMsg with receiving NMMsg to filter**
///
/// **Test Steps**
///     1. NM receives NMMsg(PNI=1,PNCInfo[0]=01111110)
///     2. NM receives NMMsg(PNI=1,PNCInfo[0]=00000000)
///     3. NM receives NMMsg(PNI=0,PNCInfo[0]=00000001)
///     4. NM receives NMMsg(PNI=0,PNCInfo[0]=10000000)
///     5. NM receives NMMsg(PNI=0,PNCInfo[0]=10000001)
///     6. NM receives NMMsg(PNI=0,PNCInfo[0]=00000000)
///     7. NM receives NMMsg(PNI=0,PNCInfo[0]=11111111)
///
/// **Expected Result:**
///     | Step1-7: NM does not send NMMsg
///
/// @endverbatim
TEST(BT_NmMsg_Rcv0_1_8, ReceiveNMMsgsToFilter)
{
    // receive NMMsg from TestApp(192.168.111.11:1234)
    nm::UdpServer udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1});
    // send order or NMMsg to TestApp(192.168.111.11:4321)
    nm::UdpClient udpClient("192.168.111.11", 4321);
    uint8_t buffer[8] = {0};
    uint8_t recvCnt   = 0;
    std::thread rx(udpServer.ReceivingThread, &udpServer);

    nm::NmMessage nmMsg(0x55, true);
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[3] = {nullptr, nullptr, nullptr};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    l_proxy[1] = stateMgmt.subscribe((char*)"2");
    l_proxy[2] = stateMgmt.subscribe((char*)"3");
    EXPECT_NE(l_proxy[0], nullptr);
    EXPECT_NE(l_proxy[1], nullptr);
    EXPECT_NE(l_proxy[2], nullptr);

    std::this_thread::sleep_for(std::chrono::milliseconds(5000u));

    /////////////////////////////////////////////////
    // : Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);
    currentState = stateMgmt.getState((char*)"2");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);
    currentState = stateMgmt.getState((char*)"3");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // : Receive NMMsg(PNI=1,PNCInfo[0]=01111110)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.addPncId(17); // PNCID=2-7
    nmMsg.addPncId(18);
    nmMsg.addPncId(19);
    nmMsg.addPncId(20);
    nmMsg.addPncId(21);
    nmMsg.addPncId(22);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s not to send NMMsg with receiving NMMsg(PNI=1,PNCInfo[0]=01111110)" << std::endl;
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
    // : Receive NMMsg(PNI=1,PNCInfo[0]=00000000)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s not to send NMMsg with receiving NMMsg(PNI=1,PNCInfo[0]=00000000)" << std::endl;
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
    // : Receive NMMsg(PNI=0,PNCInfo[0]=00000001)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.addPncId(16); // PNCID=1
    nmMsg.setPNI(0);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s not to send NMMsg with receiving NMMsg(PNI=0,PNCInfo[0]=00000001)" << std::endl;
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
    // : Receive NMMsg(PNI=0,PNCInfo[0]=10000000)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.addPncId(23); // PNCID=8
    nmMsg.setPNI(0);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s not to send NMMsg with receiving NMMsg(PNI=0,PNCInfo[0]=10000000)" << std::endl;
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
    // : Receive NMMsg(PNI=0,PNCInfo[0]=10000001)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.addPncId(16); // PNCID=1
    nmMsg.addPncId(23); // PNCID=8
    nmMsg.setPNI(0);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s for receiving NMMsg(PNI=0,PNCInfo[0]=10000001) but not sending" << std::endl;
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
    // : Receive NMMsg(PNI=0,PNCInfo[0]=00000000)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.setPNI(0);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s for receiving NMMsg(PNI=0,PNCInfo[0]=00000000) but not sending" << std::endl;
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
    // : Receive NMMsg(PNI=0,PNCInfo[0]=11111111)
    /////////////////////////////////////////////////
    nmMsg.clearPncId();
    nmMsg.addPncId(16); // PNCID=1-8
    nmMsg.addPncId(17);
    nmMsg.addPncId(18);
    nmMsg.addPncId(19);
    nmMsg.addPncId(20);
    nmMsg.addPncId(21);
    nmMsg.addPncId(22);
    nmMsg.addPncId(23);
    nmMsg.setPNI(0);
    nmMsg.setForward();
    udpClient.sendUdpMessage(nmMsg);

    std::cout << "Wait 5s for receiving NMMsg(PNI=0,PNCInfo[0]=11111111) but not sending" << std::endl;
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

    udpServer.stopReceivingThread();
    rx.join();

    KILL_NM();
    SYNC_LOG();

    // send end notification to TestApp.
    uint8_t fin = 0xFF;
    udpClient.sendUdpMessage(&fin, 1);
}

/// @addtogroup BT_NmMsg_Rcv0_1_8_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: StateMachine's state should not change with receiving NMMsg to filter**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines in CN donot change state
///
/// @endverbatim
TEST(BT_NmMsg_Rcv0_1_8, ReceiveNMMsgsToFilterLog)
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
        };
        std::string str((std::istreambuf_iterator<char>(ifs)), std::istreambuf_iterator<char>());
        ifs.close();
        std::size_t pos = 0;
        for (const auto& stateLog : stateList)
        {
            std::cout << "find " << stateLog << std::endl;
            pos = str.find(stateLog);
            EXPECT_EQ(pos, std::string::npos);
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
