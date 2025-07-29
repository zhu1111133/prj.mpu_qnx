
// Includes from the project
#include "bosch/vrte/exm/StateClient.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/Channel.hpp"
#include "ExpectationsWrapper.hpp"

//Testing includes
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "FileSync.hpp"
#include "mocks/Mock_IStateClientNotificator.hpp"
#include "test_support.hpp"
#include "AraExecMacros.hpp"
#include "ucm_trigger.hpp"

// Standard includes
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <fstream>

#include <csignal>

// Required for TestMacros to find StdReturnType macros
using namespace exm;

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

///@brief Test fixture for StateClient Integration tests.
///
/// Works well with google test, but care must be taken as single tests are not independent.
/// exmd is running for the entire lifetime of this test case.
class Instance_SM
{
public:

    void ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult result,
            const char* funcGroupState, uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        if (::bosch::vrte::exm::StateClientResult::OK == result)
        {
            EXPECT_CALL(notified, GetStateFinished(result, ::testing::StrEq(funcGroupState), ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &exm::testing::ExpectationsWrapper::SignalOneCall));
        }
        else
        {
            EXPECT_CALL(notified, GetStateFinished(result, ::testing::_, ::testing::_)).Times(
                    amount).WillRepeatedly(
                    ::testing::InvokeWithoutArgs(&notificationWaiter,
                            &exm::testing::ExpectationsWrapper::SignalOneCall));
        }

    }

    void ExpectSetStateFinishedNotification(::bosch::vrte::exm::StateClientResult result,
            uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        EXPECT_CALL(notified, SetStateFinished(result, ::testing::_)).Times(amount).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&notificationWaiter,
                        &exm::testing::ExpectationsWrapper::SignalOneCall));
    }

    void ExpectSetStatePartFinishedNotification(::bosch::vrte::exm::StateClientResult result, uint32_t amount)
    {
        notificationWaiter.IncrementExpectationsBy(amount);
        EXPECT_CALL(notified, SetStatePartFinished(result, ::testing::_, ::testing::_)).Times(amount).WillRepeatedly(
                ::testing::InvokeWithoutArgs(&notificationWaiter,
                        &exm::testing::ExpectationsWrapper::SignalOneCall));
    }

    void StartWaiting()
    {
        notificationWaiter.StartWaiting(60000);
    }

    void CheckStartupStateReached()
    {
        ExpectGetStateNotification(::bosch::vrte::exm::StateClientResult::OK,
                                FuncGroupState::STARTUP, 1);
        bosch::vrte::exm::StateClientResult result = stateClient.GetState(
                "MachineFG", getStateBuffer,
                sizeof(getStateBuffer), notified, 30000);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
        StartWaiting();

        ::testing::Mock::VerifyAndClearExpectations(&notified);
    }

    void SetStateCheck(const char* const funcGroup, const char* const funcGroupState,
                ::bosch::vrte::exm::StateClientResult SetStateFinishResult,
                uint32_t amount1,
                ::bosch::vrte::exm::StateClientResult SetStatePartFinishResult,
                uint32_t amount2)
    {
        ExpectSetStateFinishedNotification(SetStateFinishResult, amount1);
        ExpectSetStatePartFinishedNotification(SetStatePartFinishResult, amount2);
        bosch::vrte::exm::StateClientResult result = stateClient.SetState(
                                                        funcGroup, funcGroupState, notified);
        ASSERT_EQ(result, bosch::vrte::exm::StateClientResult::OK);
        StartWaiting();

        ::testing::Mock::VerifyAndClearExpectations(&notified);
    }


protected:
    bosch::vrte::exm::StateClient stateClient;
    ::testing::NiceMock<exm::testing::Mock_IStateClientNotificator> notified;
    exm::testing::ExpectationsWrapper notificationWaiter;
    char getStateBuffer[100];

};


int main(int argc, char* argv[])
{
    Instance_SM StateManager;
    ::testing::InitGoogleTest(&argc, argv);
    TEST_START("Instance_SM");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

    //wait for MachineFG to reach Startup state
    StateManager.CheckStartupStateReached();

    //Set MyFunctionGroup to State1 when ProcessBEnterTimeout exists
    StateManager.SetStateCheck("MachineFG", "Restart", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    sleep(1);
    StateManager.SetStateCheck("MachineFG", "Startup", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    system("cp -f /_test_bin_qnx_x86_64/VRTE_QT/ExM_ucm_trigger_QT/gen_B/config/ar-21-11/EXM__prp_class1_swcl_nodeData.ecucfg /_test_bin_qnx_x86_64/VRTE_QT/ExM_ucm_trigger_QT/opt/vrte/exm-aap-execution-manager/etc/ecu-cfg/ar-21-11/");

    exm_client();

    StateManager.SetStateCheck("MachineFG", "Restart", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);

    sleep(2);
    StateManager.SetStateCheck("MachineFG", "Startup", ::bosch::vrte::exm::StateClientResult::OK,1,
                        ::bosch::vrte::exm::StateClientResult::OK,1);


    TEST_PASSED();

    FileSync::LockIfPossible("test_finished.log");

    while(gSignalStatus != SIGTERM)
    {
        // sleep 200ms
        usleep(200000);
    }

    // Reporting Terminating State, ignore result.
    #if (EXM_AR_VERSION_R1911)
    TEST_REPORT_STATE_OK(kTerminating);
    #endif
    return 0;
}