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

/// @defgroup BT_NmStartStop_StopFullComCn_Tests NM starts and stops in kFullCom tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmStartStop_StopFullComCn
///     :id: TS_BT_NmStartStop_StopFullComCn
///     :status: accepted
///     :tests: SWS_ANM_00090,
///             SC_NM_NETWORK_MANAGEMENT, SC_NM_UDP,
///             SB_EXE_RB_NM
///     :tags: test_req_based
///
///         **Test Design**
///             Testing that NM starting and stopping is working correctly.
///
///         .. doxygengroup:: BT_NmStartStop_StopFullComCn_Test_Cases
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

/// @addtogroup BT_NmStartStop_StopFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should start and stop successfully in kFullCom**
///
/// **Test Steps**
///     1. Start NM
///     2. CN change to kFullCom
///     3. Stop NM with receiving SIGTERM
///     4. SM requests kFullCom to NM(CN) immediately after receiving SIGTERM
///     5. SM requests kFullCom to NM(CN) after receiving SIGTERM and waiting a bit
///     6. SM unsubscribe and subscribe(CN)
///
/// **Expected Result:**
///     | Step3:Stop NM successfully and CN change to kNoCom
///     | Step4:Not change to kFullCom and Not notify
///     | Step5:Not change to kFullCom and Not notify
///     | Step6:Not found service
///
/// @endverbatim
TEST(BT_NmStartStop_StopFullComCn, FullCom)
{
    uint32_t noOfDataChecks                       = 0u;
    ara::nm::proxy::NetworkStateProxy* l_proxy[1] = {nullptr};
    StateMgmtClient stateMgmt;

    l_proxy[0] = stateMgmt.subscribe((char*)"1");
    EXPECT_NE(l_proxy[0], nullptr);

    /////////////////////////////////////////////////
    // : Power on nm.
    /////////////////////////////////////////////////
    auto requestedState = stateMgmt.getRequestedState((char*)"1");
    EXPECT_EQ(requestedState, NetworkStateType::kNoCom);
    std::this_thread::sleep_for(std::chrono::milliseconds(3000));

    /////////////////////////////////////////////////
    // : Change to kFullCom(CN)
    /////////////////////////////////////////////////
    // request kFullCom(CN)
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
    auto currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);


    /////////////////////////////////////////////////
    // : NM receive SIGTERM
    /////////////////////////////////////////////////
    std::cout << "Waiting for SIGTERM" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    l_proxy[0]->NetworkCurrentState.SetReceiveHandler([&]() {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_EQ(*sampleptr, NetworkStateType::kNoCom);
                NM_RCV_SAMPLEPTR_CUR(1)
            },
            1);
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));
    std::cout << "send SIGTERM to rb-nm" << std::endl;
    SEND_SIGTERM_TO_NM();

    /////////////////////////////////////////////////
    // : Keep kNoCom(CN)
    /////////////////////////////////////////////////
    // request kFullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check for no notifications (CN)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_TRUE(0);
                NM_RCV_SAMPLEPTR_CUR(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_EQ(noOfDataChecks, 30);

    // Check if NetworkCurrentState can not get(return kNoCom)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    /////////////////////////////////////////////////
    // : Keep kNoCom(CN)
    /////////////////////////////////////////////////
    // request kFullCom(CN)
    stateMgmt.requestState(NetworkStateType::kFullCom, (char*)"1");

    // Check for no notifications (CN)
    for (noOfDataChecks = 0; noOfDataChecks < 30; ++noOfDataChecks)
    {
        auto requested_result = l_proxy[0]->NetworkCurrentState.GetNewSamples(
            [&](ara::com::SamplePtr<NetworkStateType const> sampleptr) {
                EXPECT_TRUE(0);
                NM_RCV_SAMPLEPTR_CUR(1)
            });
        if (((int)requested_result.HasValue() > 0) && ((int)requested_result.Value() > 0))
        {
            break;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    }
    EXPECT_EQ(noOfDataChecks, 30);

    // Check if NetworkCurrentState can not get(return kNoCom)
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    /////////////////////////////////////////////////
    // : Not Found Service(CN)
    /////////////////////////////////////////////////
    // unsubscribe and subscribe(CN)
    stateMgmt.unSubscribe();
    EXPECT_EQ(nullptr, stateMgmt.subscribe((char*)"1"));
}

/// @addtogroup BT_NmStartStop_StopFullComCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: NM should start and stop successfully in kFullCom**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1:NM start and stop successfully
///     | Step1:NM not sending NM Message after receiving SIGTERM
///
/// @endverbatim
TEST(BT_NmStartStop_StopFullComCn, FullComLogInitAndFin)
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
            NM_INITIALIZE_COMPLETED,
            // CN state on terminate
            NM_TERMINATE_STATE,
            NM_TERMINATE_COMPLETED,
            NM_NOT_FOUND,
            SENT_MESSAGE_SUCCESS,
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
