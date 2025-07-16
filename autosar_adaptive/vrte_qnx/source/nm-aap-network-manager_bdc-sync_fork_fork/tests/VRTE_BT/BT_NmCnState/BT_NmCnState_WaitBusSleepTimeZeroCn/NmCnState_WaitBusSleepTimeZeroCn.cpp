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

/// @defgroup BT_NmCnState_WaitBusSleepTimeZeroCn_Tests CN Statemachine tests(CN Only)
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_NmCnState_WaitBusSleepTimeZeroCn
///     :id: TS_BT_NmCnState_WaitBusSleepTimeZeroCn
///     :status: accepted
///     :tests: SB_EXE_RB_NM
///     :tags: test_interface
///
///         **Test Design**
///             Testing that PrepareBusSleepMode is working correctly when nmWaitBusSleepTime is set to zero(CN Only).
///
///         .. doxygengroup:: BT_NmCnState_WaitBusSleepTimeZeroCn_Test_Cases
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

/// @addtogroup BT_NmCnState_WaitBusSleepTimeZeroCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: CN statemachine(PrepareBusSleepMode) should work correctly when nmWaitBusSleepTime is set to zero(CN Only).**
///
/// **Test Steps**
///     1. Power on NM
///     2. SM requests kFullCom to NM(BusSleepMode->RepeatMessageState)
///     3. SM requests kNoCom to NM
///     4. RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
///     5. NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
///     6. WaitBusSleepTime expires immediately(PrepareBusSleepMode->BusSleepMode)
///
/// **Expected Result:**
///     | Step6: Change PrepareBusSleepMode to BusSleepMode immediately
///
/// @endverbatim
TEST(BT_NmCnState_WaitBusSleepTimeZeroCn, WaitBusSleepTimeZeroCn)
{
    uint32_t noOfDataChecks = 0u;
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

    /////////////////////////////////////////////////
    // Step3: SM requests kNoCom to NM(Keep RepeatMessageState)
    /////////////////////////////////////////////////
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    stateMgmt.requestState(NetworkStateType::kNoCom, (char*)"1");

    // Check if NetworkCurrentState is kFullCom(CN)
    std::this_thread::sleep_for(std::chrono::milliseconds(100u));
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kFullCom);

    /////////////////////////////////////////////////
    // Step4: RepeatMessageTime expires(RepeatMessageState->ReadySleepState)
    // Step5: NetworkTimeout expires(ReadySleepState->PrepareBusSleepMode)
    /////////////////////////////////////////////////
    std::cout << "Wait for expire RepeatMessageTime(10s) and NetworkTimeout(7s)" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(17000));

    /////////////////////////////////////////////////
    // Step6: WaitBusSleepTime expires immediately(PrepareBusSleepMode->BusSleepMode)
    /////////////////////////////////////////////////

    // Wait for new notifier(CurrentState -> NoCom)(CN)
    for (noOfDataChecks = 0; noOfDataChecks < 10; ++noOfDataChecks)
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
        std::this_thread::sleep_for(std::chrono::milliseconds(20u));
    }
    EXPECT_LT(noOfDataChecks, 10);

    // Change state to kNoCom
    currentState = stateMgmt.getState((char*)"1");
    EXPECT_EQ(currentState, NetworkStateType::kNoCom);

    std::this_thread::sleep_for(std::chrono::milliseconds(3000u));

    KILL_NM();
    SYNC_LOG();
}

/// @addtogroup BT_NmCnState_WaitBusSleepTimeZeroCn_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: PrepareBusSleepMode should work correctly when nmWaitBusSleepTime is set to zero(CN Only).**
///
/// **Test Steps**
///     1. Analyze the log
///
/// **Expected Result:**
///     | Step1: StateMachines(PrepareBusSleepMode) works correctly when nmWaitBusSleepTime is set to zero
///
/// @endverbatim
TEST(BT_NmCnState_WaitBusSleepTimeZeroCn, WaitBusSleepTimeZeroCnLog)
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
            // Step6: WaitBusSleepTime expires immediately(PrepareBusSleepMode->BusSleepMode)
            ENTRY_BUS_SLEEP,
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
