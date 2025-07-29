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

/// @defgroup BT_NmSm_RcvMultiRequestCn_Tests NetworkCurrentState tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSm_RcvMultiRequestCn
///     :id: TS_BT_NmSm_RcvMultiRequestCn
///     :status: accepted
///     :tests: SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES, SC_NM_MESSAGE, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that NM working correctly after receiving many requests and NMMsg. 
///
///         .. doxygengroup:: BT_NmSm_RcvMultiRequestCn_Test_Cases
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

class BT_NmSm_RcvMultiRequestCn : public ::testing::Test
{
public:
    explicit BT_NmSm_RcvMultiRequestCn()
        // receive NMMsg from TestApp(192.168.111.11:1234)
        : // udpServer(nm::NmChannelConfig{"", "", 1234, "NMMsg", 8, 1}),
          //  send order or NMMsg to TestApp(192.168.111.11:4321)
          udpClient("192.168.111.11", 4321)
    {
    }
    ~BT_NmSm_RcvMultiRequestCn()
    {
        // send end notification to TestApp.
        uint8_t fin = 0xFF;
        udpClient.sendUdpMessage(&fin, 1);
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    // nm::UdpServer udpServer;
    nm::UdpClient udpClient;
};

/// @addtogroup BT_NmSm_RcvMultiRequestCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should work correctly receiving multiple internal and external requests.**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests many kFullCom to NM
///     3. SM requests many kNoCom to NM
///     4. NM receives many NMMsg
///     5. SM requests kNoCom to NM
///     6. SM requests kFullCom to NM
///     7. SM requests kNoCom to NM
///
/// **Expected Result:**
///     | Step2: Change to kFullCom
///     | Step3: Change to kNoCom
///     | Step4: Change to kFullCom
///     | Step5: Change to kNoCom
///     | Step6: Change to kFullCom
///     | Step7: Change to kNoCom
///
/// @endverbatim
TEST_F(BT_NmSm_RcvMultiRequestCn, ReceiveMultiRequests)
{
    uint32_t noOfDataChecks = 0u;
    uint32_t recvcnt = 0u;
    nm::NmMessage nmMsg(0x55, true);
    StateMgmtClient stateMgmt;
    ara::nm::proxy::NetworkStateProxy* l_proxy[1] = {nullptr};

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    // repeat:10s
    // nmTimeout:7s
    // wait-bus:3.5s
    // msgcycle:1

    /////////////////////////////////////////////////
    // Step1: Power on nm.
    /////////////////////////////////////////////////
    auto currentState = stateMgmt.getState((char*)"1");
    auto requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    /////////////////////////////////////////////////
    // Step2: SM requests many kFullCom to NM
    /////////////////////////////////////////////////
    // request kFullCom many times.
    for (recvcnt = 0; recvcnt < 100; ++recvcnt)
    {
        // request kFullCom(CN)
        stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

        requestedState = stateMgmt.getRequestedState((char*)"1");
        EXPECT_EQ(requestedState, NetworkStateType::kFullCom);
        std::this_thread::sleep_for(std::chrono::milliseconds(1u));
    }
    EXPECT_EQ(recvcnt, 100);

    // Check for notifications (RequestedState)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkRequestedState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kFullCom);
                NM_RCV_SAMPLEPTR_REQ(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Check if NetworkRequestedState is kFullCom(CN)
    requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(requestedState, NetworkStateType::kFullCom);

    // Check for notifications (CurrentState)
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

    // RepeatMessageTimer expired
    std::this_thread::sleep_for(std::chrono::milliseconds(10000u));

    /////////////////////////////////////////////////
    // Step3: SM requests many kNoCom to NM
    /////////////////////////////////////////////////
    // request kNoCom many times.
    for (recvcnt = 0; recvcnt < 100; ++recvcnt)
    {
        // request kNoCom(CN)
        stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

        requestedState = stateMgmt.getRequestedState((char*)"1");
        EXPECT_EQ(requestedState, NetworkStateType::kNoCom);
        std::this_thread::sleep_for(std::chrono::milliseconds(1u));
    }
    EXPECT_EQ(recvcnt, 100);

    // Check for notifications (RequestedState)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkRequestedState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kNoCom);
                NM_RCV_SAMPLEPTR_REQ(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_LT(noOfDataChecks, 30);

    // Check if NetworkRequestedState is kNoCom(CN)
    requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(requestedState, NetworkStateType::kNoCom);

    // ReadySleepState->PrepareBusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(7000u));
    // PrepareBusSleepMode->BusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(4000u));

    // Check for notifications (CurrentState)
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

    /////////////////////////////////////////////////
    // Step4: NM receives many NMMsg
    /////////////////////////////////////////////////
    nmMsg.setCnOnly();
    nmMsg.setForward();

    for (recvcnt = 0; recvcnt < 100; ++recvcnt)
    {
        udpClient.sendUdpMessage(nmMsg);
        std::this_thread::sleep_for(std::chrono::milliseconds(1u));
    }
    EXPECT_EQ(recvcnt, 100);

    // Check for notifications (CurrentState)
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

    // RepeatMessageTimer expired
    std::this_thread::sleep_for(std::chrono::milliseconds(10000u));

    /////////////////////////////////////////////////
    // Step5: SM requests kNoCom to NM
    /////////////////////////////////////////////////
    // request kNoCom(CN)
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // ReadySleepState->PrepareBusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(7000u));
    // PrepareBusSleepMode->BusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(4000u));

    // Check for notifications (CurrentState)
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

    /////////////////////////////////////////////////
    // Step6: SM requests kFullCom to NM
    /////////////////////////////////////////////////
    // request kFullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check for notifications (CurrentState)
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

    // RepeatMessageTimer expired
    std::this_thread::sleep_for(std::chrono::milliseconds(10000u));

    /////////////////////////////////////////////////
    // Step7: SM requests kNoCom to NM
    /////////////////////////////////////////////////
    // request kNoCom(CN)
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // ReadySleepState->PrepareBusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(7000u));
    // PrepareBusSleepMode->BusSleepMode
    std::this_thread::sleep_for(std::chrono::milliseconds(4000u));

    // Check for notifications (CurrentState)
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

    KILL_NM();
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
