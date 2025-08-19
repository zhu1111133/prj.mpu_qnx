#include "CommonFuncs.h"
#include "SMClient.h"
#include "UdpClient.h"
#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "ara/nm/networkstate_proxy.h"

#include <chrono>
#include <cstring>
#include <fstream>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>
#include <signal.h>
#include <thread>

int subscription_state = 0;
int not_first_start    = 0;
int g_rx_killswitch    = 0;

/// @defgroup BT_NmSm_RequestCn_Tests NetworkRequestedState tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmSm_RequestCn
///     :id: TS_BT_NmSm_RequestCn
///     :status: accepted
///     :tests: SWS_ANM_00004, SWS_ANM_00063, SWS_ANM_00084,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_STATES,
///             PUB_NM_NETWORK_REQUESTED_STATE,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that NetworkRequestedtate Set, Get, Notification is working correctly.
///
///         .. doxygengroup:: BT_NmSm_RequestCn_Test_Cases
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

/// @addtogroup BT_NmSm_RequestCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NetworkRequestedState should change to kFullCom or kNoCom with FullCom request or NoCom request**
///
/// **Test Steps**
///     1. SM requests kNoCom to NM
///     2. SM requests kFullCom to NM
///     3. SM requests kFullCom to NM
///     4. SM requests kNoCom to NM
///
/// **Expected Result:**
///     | Step1:Keep kNoCom
///     | Step2:Change to kFullCom and Notify kFullCom
///     | Step3:Keep kFullCom
///     | Step4:Change to kNoCom and Notify kNoCom
///
/// @endverbatim
TEST(BT_NmSm_RequestCn, NoComFullComNoCom)
{
    uint32_t noOfDataChecks                       = 0u;
    ara::nm::proxy::NetworkStateProxy* l_proxy[1] = {nullptr};
    StateMgmtClient stateMgmt;

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    // repeat:10s
    // nmTimeout:7s
    // wait-bus:3.5s
    // msgcycle:1s

    /////////////////////////////////////////////////
    // : Power on nm.
    /////////////////////////////////////////////////
    auto requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(requestedState, NetworkStateType::kNoCom);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    /////////////////////////////////////////////////
    // : NoCom request.
    // CN:Keep NoCom
    /////////////////////////////////////////////////
    // Request NoCom(CN)
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Check for notifications (CN)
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

    /////////////////////////////////////////////////
    // : FullCom request.
    // CN->FullCom
    /////////////////////////////////////////////////
    // request kFullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Wait for new notifier(-> FullCom)(CN)
    std::cout << "Waiting for Notification(CN)" << std::endl;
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

    /////////////////////////////////////////////////
    // : FullCom request again.
    // CN->Keep FullCom
    /////////////////////////////////////////////////
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Request FullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check for notifications (CN)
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

    /////////////////////////////////////////////////
    // : NoCom request.
    // CN->NoCom
    /////////////////////////////////////////////////
    // Request NoCom(CN)
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");
    std::cout << "Waiting for Notification(CN)" << std::endl;
    // Wait for new notifier(->NoCom)(CN)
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
