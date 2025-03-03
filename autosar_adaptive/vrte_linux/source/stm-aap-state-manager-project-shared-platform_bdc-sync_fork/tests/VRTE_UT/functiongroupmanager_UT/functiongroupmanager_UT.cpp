//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/functiongroupmanager_UT/functiongroupmanager_UT.cpp
/// @brief     Unit test for CFunctionGroupManagerProject
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#undef protected
#undef public

#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"

#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.h"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroupplugin.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

#include <ara/core/future.h>
#include <ara/core/promise.h>

#include "mocks/ara/exec/mock_istateclient.h"

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

//=============================================================================
//
// FREE STANDING FUNCTIONS TO BE CALLED VIA PATTERN => Invoke(f)
//
//=============================================================================
bool getFGRecoveryAction(std::string& functionGroupState, const uint32_t executionError, const std::string&)
{
    functionGroupState = "Failure";
    if (0U == executionError)
    {
        functionGroupState = "Test";
        return true;
    }
    else
    {
        return false;
    }
}

// FunctionGroupProject test class
class FunctionGroupManagerProjectTest : public ::testing::Test
{
public:
    void SetUp() override
    {
        m_plugin = std::make_shared<fgm::testing::CMockIFunctionGroupPlugin>();
        EXPECT_CALL(*m_plugin, create(_, _)).Times(::testing::AnyNumber());

        EXPECT_CALL(m_pluginManager, get(pluginmanager::EServerPlugin::fgm, m_pluginName))
            .WillRepeatedly(::testing::Return(m_plugin));
        EXPECT_CALL(m_pluginManager, unload(pluginmanager::EServerPlugin::fgm, m_pluginName))
            .Times(::testing::AnyNumber());
        EXPECT_CALL(m_configManager, getFGDataInfoList()).WillRepeatedly(::testing::Return(m_config));

        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(m_eh, m_pluginManager, m_configManager, "FGM");
        m_fgm->run();

        ara::exec::mockStateClient = new ara::exec::MockIStateClient();

        m_client = std::make_shared<ara::exec::StateClient>(
            std::bind(&FunctionGroupManagerProjectTest::stateClientCallback, this, std::placeholders::_1));
    }

    void stateClientCallback(const ara::exec::ExecutionErrorEvent& /*f_executionError*/) {}

    void TearDown() override
    {
        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }
    }

protected:
    pluginmanager::testing::CMockIPluginManager              m_pluginManager;
    eh::testing::CMockEventHandler                           m_eh;
    ecucfg::testing::CMockConfigManager                      m_configManager;
    std::shared_ptr<fgm::testing::CMockIFunctionGroupPlugin> m_plugin;
    std::string                                              m_pluginName = "librb-sm-plugin-fgm-machinefg.so";
    std::vector<ecucfg::FunctionGroupInfo>                   m_config     = {
        {"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true}};
    std::shared_ptr<fgm::CFunctionGroupManagerProject> m_fgm;
    std::shared_ptr<ara::exec::StateClient>            m_client;
};

// tests handleEvent() by passing SOTA set FG events to it
class FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState
    : public FunctionGroupManagerProjectTest,
      public ::testing::WithParamInterface<std::tuple<uint64_t, uint64_t>>
{
};

/// <dt>Description</dt><dd>Check handleEvent() when one of SOTA set FG state event with a proper data attached is
/// passed</dd> <dt>Expected result</dt><dd>Parse and forward event to respective FSM successfully</dd>
TEST_P(FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState, forwardToFSM)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");
}

/// <dt>Description</dt><dd>Check handleEvent() when an update step is active and one of SOTA set FG event with a proper
/// data attached is passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState, inAnUpdateState_rejectRequest)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // send into Off state

    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Shutdown");  // already in another update state

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn, "Cannot enter"));
}

/// <dt>Description</dt><dd>Check handleEvent() when one of SOTA set FG state event with invalid data attached is
/// passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState, wrongDataFormat_rejectRequest)
{
    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(std::get<0>(GetParam()), "InvalidFormat");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not parse \"InvalidFormat\""));
}

/// <dt>Description</dt><dd>Check handleEvent() when one of SOTA set FG state event with unknown FG information is
/// passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState, unknownFG_rejectRequest)
{
    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(std::get<0>(GetParam()), "UnknowFG;Set");

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "Some provided function group names are not known to the FGM."));
}

INSTANTIATE_TEST_CASE_P(
    Parameterized,
    FunctionGroupManagerProjectTest_HandleEvent_SOTASetFGState,
    ::testing::Values(std::make_tuple(EV_EH_PREPARE_UPDATE_SET_FG_STATE, EV_EH_PREPARE_UPDATE_FAILURE),
                      std::make_tuple(EV_EH_VERIFY_UPDATE_SET_FG_STATE, EV_EH_VERIFY_UPDATE_FAILURE),
                      std::make_tuple(EV_EH_PREPARE_ROLLBACK_SET_FG_STATE, EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE),
                      std::make_tuple(EV_EH_STOP_UPDATE_SET_FG_STATE, EV_EH_STOP_UPDATE_FAILURE)));

// tests handleEvent() by passing verify update reload FGs event to it
class FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleEvent() when an update step is active and verify update reload FGs event is
/// passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs, inAnUpdateState_rejectRequest)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // send into Off state

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "MachineFG");  // already in another update state

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn,
                                "Cannot enter VERIFY_UPDATE as we are still in <EV_EH_PREPARE_UPDATE_SET_FG_STATE>"));
}

/// <dt>Description</dt><dd>Check handleEvent() when verify update reload FGs event for an unknown FG is passed</dd>
/// <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs, unknownFG_rejectRequest)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "UnknownFG");

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "Could not find configuration for function group \"UnknownFG\""));
}

/// <dt>Description</dt><dd>Check handleEvent() when verify update reload FGs event for an unknown FG having empty
/// initial state is passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs,
       emptyInitialStateConfiguredForFG_rejectRequest)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);  // emit failure event

    m_config = {{"SomeNewFG",
                 "" /*empty initial state*/,
                 {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"},
                 {},
                 true}};
    EXPECT_CALL(m_configManager, getFGDataInfoList()).WillRepeatedly(::testing::Return(m_config));

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "SomeNewFG");  // already in another update state

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Error, "Could not find configuration for function group \"SomeNewFG\""));
}

/// <dt>Description</dt><dd>Check handleEvent() when verify update reload FGs event with proper data is passed</dd>
/// <dt>Expected result</dt><dd>Event is accepted and an event requesting verify state from FG is send to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs,
       reloadFGSuccessfully_sendEventRequestingVerifyState)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).WillOnce(::testing::Invoke([&]() {
        m_fgm->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Off");
    }));
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(0);
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_SET_FG_STATE, "MachineFG;Verify")).Times(1);

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "MachineFG");  // already in another update state
}

TEST_F(FunctionGroupManagerProjectTest_HandleEvent_VerifyUpdateReloadFGs,
       FGalreadyExists_sendEventRequestingVerifyState)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);
    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_RELOAD_FGS, "MachineFG");  // already in another update state
}

// tests handleEvent() by passing stop update event to it
class FunctionGroupManagerProjectTest_HandleEvent_StopUpdate : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleEvent() when stop update FGs event for an FG is passed</dd>
/// <dt>Expected result</dt><dd>Event is accepted and respective FG is sent to AfterUpdate state</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_StopUpdate, requestAfterUpdateStateSuccessfully)
{
    m_fgm->run();

    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "AfterUpdate")).Times(1);

    m_fgm->handleEvent(EV_EH_STOP_UPDATE, "MachineFG");

    std::this_thread::sleep_for(std::chrono::milliseconds(100));  // wait event loop to process internally fired event
}

/// <dt>Description</dt><dd>Check handleEvent() when an update step is active and stop update FGs event for an FG is
/// passed</dd> <dt>Expected result</dt><dd>Request is rejected and a failure event is sent to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_StopUpdate, inAnUpdateState_rejectRequest)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // send into Off state

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_STOP_UPDATE_FAILURE, _)).Times(1);  // emit failure event

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_STOP_UPDATE, "MachineFG");  // already in another update state

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Warn,
                                "Cannot enter STOP_UPDATE as we are still in <EV_EH_PREPARE_UPDATE_SET_FG_STATE>"));
}

// tests handleEvent() by passing reset machine event to it
class FunctionGroupManagerProjectTest_HandleEvent_ResetMachineSetFGState : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleEvent() when reset machine state event is passed</dd>
/// <dt>Expected result</dt><dd>Request is accepted and Restart state is requested from MachineFG</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_ResetMachineSetFGState, sendMachineFGToRestartSuccessfully)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Restart")).Times(1);

    m_fgm->handleEvent(EV_EH_RESET_MACHINE_SET_FG_STATE);
}

/// <dt>Description</dt><dd>Check handleEvent() when no MachineFG is configured and reset machine state event is
/// passed</dd> <dt>Expected result</dt><dd>Request is rejected and an error trace is observed</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_ResetMachineSetFGState, machineFGNotConfigured_noRestartRequested)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Restart")).Times(0);

    m_fgm->m_functionGroups.clear();

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_RESET_MACHINE_SET_FG_STATE);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not find function group \"MachineFG\""));
}

// tests handleEvent() by passing verify update reload FGs event to it
class FunctionGroupManagerProjectTest_HandleEvent_GetInitialMachineStateTransitionResult
    : public FunctionGroupManagerProjectTest
{
};

TEST_F(FunctionGroupManagerProjectTest_HandleEvent_GetInitialMachineStateTransitionResult,
       getInitialMachineStateTransitionResultSuccessfully)
{
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(::testing::Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, ::testing::_)).Times(1);
    m_fgm->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, "");
}

TEST_F(FunctionGroupManagerProjectTest_HandleEvent_GetInitialMachineStateTransitionResult,
       getInitialMachineStateTransitionResultFailed)
{
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(::testing::Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.SetError(ara::exec::ExecErrc::kFailed);
            return future;
        }));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL, ::testing::_)).Times(1);
    m_fgm->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, "");
}

class FunctionGroupManagerProjectTest_HandleResponseEvent : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleEvent() when receiving event EV_FGM_SET_FG_STATE_SUCCESS</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to configured FG</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleResponseEvent, handleEventSetFGStateSuccess)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, ::testing::_)).Times(1);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "FG1;On");
}

/// <dt>Description</dt><dd>Check handleEvent() when receiving event EV_FGM_SET_FG_STATE_FAIL</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to configured FG</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleResponseEvent, handleEventSetFGStateFail)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, ::testing::_)).Times(1);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "FG1;On");
}

/// <dt>Description</dt><dd>Check handleEvent() when receiving event EV_FGM_SET_FG_STATE_INVALID</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to configured FG</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleResponseEvent, handleEventSetFGStateInvalid)
{
    CCaptureTraces traces;
    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_INVALID, ::testing::_)).Times(0);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "On;FG1;On");
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Invalid data:"));
}

// tests handleEvent() by passing unhandled event to it
class FunctionGroupManagerProjectTest_HandleEvent_UnhandledEvent : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleEvent() when an unhandled event is passed</dd>
/// <dt>Expected result</dt><dd>Event is forwarded to configured FG</dd>
TEST_F(FunctionGroupManagerProjectTest_HandleEvent_UnhandledEvent, forwardToFSM)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_INVALID, "")).Times(1);

    m_fgm->handleEvent(EV_INVALID);
}

// tests handleSotaStateChange() for error cases
class FunctionGroupManagerProjectTest_handleSotaStateChange : public FunctionGroupManagerProjectTest
{
};

/// <dt>Description</dt><dd>Check handleSotaStateChange() when no update step is active</dd>
/// <dt>Expected result</dt><dd>State change result is discarded silently</dd>
TEST_F(FunctionGroupManagerProjectTest_handleSotaStateChange, notInAnyUpdateStep_discardCallSilently)
{
    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);  // no action

    m_fgm->handleSotaStateChange("MachineFG", "Off", true);
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for an FG that is not involved in active SOTA procedure</dd>
/// <dt>Expected result</dt><dd>State change result is discarded silently</dd>
TEST_F(FunctionGroupManagerProjectTest_handleSotaStateChange, irrelevantFGUpdate_discardCallSilently)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);  // no action

    m_fgm->handleSotaStateChange("IrrelevantFG", "Off", true);
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for a failure of state change which has not been
/// requested</dd> <dt>Expected result</dt><dd>State change result is discarded silently</dd>
TEST_F(FunctionGroupManagerProjectTest_handleSotaStateChange, incorrectState_stateChangeFailed_discardCallSilently)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);  // no action

    m_fgm->handleSotaStateChange("MachineFG", "IncorrectState", false /*state change failed*/);
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for a successful state change which has not been
/// requested</dd> <dt>Expected result</dt><dd>Update is aborted and a trace is observed</dd>
TEST_F(FunctionGroupManagerProjectTest_handleSotaStateChange, incorrectState_stateChangeSuccess_abortUpdate)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(EV_EH_PREPARE_UPDATE_SET_FG_STATE, "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(_, _)).Times(0);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "IncorrectState", true /*state change success*/);

    EXPECT_TRUE(
        traces.contains(CLogger::LogLevel::Warn,
                        "Function group \"MachineFG\" changed to \"IncorrectState\" but \"Off\" was requested"));
}

// tests handleSotaStateChange() when prepare update or prepare rollback update steps are active
class FunctionGroupManagerProjectTest_handleSotaStateChange_PrepareUpdate_Rollback
    : public FunctionGroupManagerProjectTest,
      public ::testing::WithParamInterface<std::tuple<uint64_t, uint64_t, uint64_t>>
{
};

/// <dt>Description</dt><dd>Check handleSotaStateChange() for requested state change is failed</dd>
/// <dt>Expected result</dt><dd>An update failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_handleSotaStateChange_PrepareUpdate_Rollback, stateChangeFailed_emitFailureEvent)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(std::get<2>(GetParam()), _)).Times(1);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", false /*state change failed*/);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "FG \"MachineFG\" could not changed to \"Off\""));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state failed"));
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for a FG that a state change has been requested but then has
/// been unloaded</dd> <dt>Expected result</dt><dd>An update failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_handleSotaStateChange_PrepareUpdate_Rollback, FGNotFound_emitFailureEvent)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(std::get<2>(GetParam()), _)).Times(1);

    m_fgm->m_functionGroups.clear();  // remove function group plugin

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", true /*state change success*/);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "Cannot unload \"MachineFG\". This function group is not present in the ecucfg."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state failed"));
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for an FG which is the last to change its state
/// successfully</dd> <dt>Expected result</dt><dd>Update step is finised successfully and a success event is sent to
/// EH</dd>
TEST_P(FunctionGroupManagerProjectTest_handleSotaStateChange_PrepareUpdate_Rollback,
       lastFgIsRemoved_emitUpdateSuccessEvent)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(1);

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 1U);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", true /*state change success*/);

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 0U);  // FG is removed

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state finished"));
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        FunctionGroupManagerProjectTest_handleSotaStateChange_PrepareUpdate_Rollback,
                        ::testing::Values(std::make_tuple(EV_EH_PREPARE_UPDATE_SET_FG_STATE,
                                                          EV_EH_PREPARE_UPDATE_SUCCESS,
                                                          EV_EH_PREPARE_UPDATE_FAILURE),
                                          std::make_tuple(EV_EH_PREPARE_ROLLBACK_SET_FG_STATE,
                                                          EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS,
                                                          EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE)));

// tests handleSotaStateChange() when verify update or stop update steps are active
class FunctionGroupManagerProjectTest_handleSotaStateChange_Verify_StopUpdate
    : public FunctionGroupManagerProjectTest,
      public ::testing::WithParamInterface<std::tuple<uint64_t, uint64_t, uint64_t>>
{
};

/// <dt>Description</dt><dd>Check handleSotaStateChange() when the requested state change is reported as failure</dd>
/// <dt>Expected result</dt><dd>An update failure event is sent to EH</dd>
TEST_P(FunctionGroupManagerProjectTest_handleSotaStateChange_Verify_StopUpdate, stateChangeFailed_emitFailureEvent)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(std::get<2>(GetParam()), _)).Times(1);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", false /*state change failed*/);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "FG \"MachineFG\" could not change to \"Off\""));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state failed"));
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() for an FG which is the last to change its state
/// successfully</dd> <dt>Expected result</dt><dd>Update step is finised successfully and a success event is sent to
/// EH</dd>
TEST_P(FunctionGroupManagerProjectTest_handleSotaStateChange_Verify_StopUpdate,
       stateChangeSuccess_noFGLeft_emitUpdateSuccessEvent)
{
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "MachineFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(std::get<1>(GetParam()), _)).Times(1);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", true /*state change success*/);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "FG \"MachineFG\" successfully changed to \"Off\"."));
    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state finished"));
}

INSTANTIATE_TEST_CASE_P(
    Parameterized,
    FunctionGroupManagerProjectTest_handleSotaStateChange_Verify_StopUpdate,
    ::testing::Values(
        std::make_tuple(EV_EH_VERIFY_UPDATE_SET_FG_STATE, EV_EH_VERIFY_UPDATE_SUCCESS, EV_EH_VERIFY_UPDATE_FAILURE),
        std::make_tuple(EV_EH_STOP_UPDATE_SET_FG_STATE, EV_EH_STOP_UPDATE_SUCCESS, EV_EH_STOP_UPDATE_FAILURE)));

// tests the cases two FG is configured
class FunctionGroupManagerProjectTest_TwoFG : public FunctionGroupManagerProjectTest
{
public:
    void SetUp() override
    {
        m_config = {{"MachineFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true},
                    {"DefaultFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, {}, true}};

        m_pluginDefaultFG = std::make_shared<fgm::testing::CMockIFunctionGroupPlugin>();
        EXPECT_CALL(*m_pluginDefaultFG, create(_, _)).Times(::testing::AnyNumber());

        EXPECT_CALL(m_pluginManager, get(pluginmanager::EServerPlugin::fgm, m_pluginName2))
            .WillOnce(::testing::Return(m_pluginDefaultFG));
        EXPECT_CALL(m_pluginManager, unload(pluginmanager::EServerPlugin::fgm, m_pluginName2)).Times(1);

        FunctionGroupManagerProjectTest::SetUp();
    }

protected:
    std::shared_ptr<fgm::testing::CMockIFunctionGroupPlugin> m_pluginDefaultFG;
    std::string                                              m_pluginName2 = "librb-sm-plugin-fgm-defaultfg.so";
};

/// <dt>Description</dt><dd>Check handleSotaStateChange() for an FG which is not the last to change its state
/// successfully</dd> <dt>Expected result</dt><dd>Update step is not finised yet and no success event to EH is
/// observed</dd>
TEST_F(FunctionGroupManagerProjectTest_TwoFG,
       handleSotaStateChange_stateChangeSuccessForOneFG_oneFGLeft_noUpdateSuccessEvent)
{
    // expect set request for both FGs
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_SET_FG_STATE, "MachineFG,DefaultFG;Off");  // activate an update state

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_SUCCESS, _)).Times(0);

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleSotaStateChange("MachineFG", "Off", true /*state change success*/);  // success report from first FG

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "FG \"MachineFG\" successfully changed to \"Off\"."));
    EXPECT_FALSE(
        traces.contains(CLogger::LogLevel::Info, "Update state finished."));  // still one more FG response is pending
}

/// <dt>Description</dt><dd>Check handleSotaStateChange() when all FGs changes their requested state successfully</dd>
/// <dt>Expected result</dt><dd>Update step is finised successfully and a success event is sent to EH</dd>
TEST_F(FunctionGroupManagerProjectTest_TwoFG, handleSotaStateChange_successForAllFGs_emitUpdateSuccessEvent)
{
    // expect set request for both FGs
    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);

    m_fgm->handleEvent(EV_EH_VERIFY_UPDATE_SET_FG_STATE,
                       "MachineFG,DefaultFG;Off");  // activate an update state for both FGs

    {
        bosch::vrte::stm::testing::CCaptureTraces traces;

        m_fgm->handleSotaStateChange("MachineFG", "Off",
                                     true /*state change success*/);  // success report from first FG

        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "FG \"MachineFG\" successfully changed to \"Off\"."));
        EXPECT_FALSE(traces.contains(CLogger::LogLevel::Info,
                                     "Update state finished"));  // still one more FG response is pending
    }

    {
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_VERIFY_UPDATE_SUCCESS, _)).Times(1);

        bosch::vrte::stm::testing::CCaptureTraces traces;

        m_fgm->handleSotaStateChange("DefaultFG", "Off",
                                     true /*state change success*/);  // success report from second FG

        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "FG \"DefaultFG\" successfully changed to \"Off\"."));
        EXPECT_TRUE(traces.contains(CLogger::LogLevel::Info, "Update state finished"));  // all responses received
    }
}

/// <dt>Description</dt><dd>Check stateClientCallback() with calling with a valid argument</dd>
/// <dt>Expected result</dt><dd>acceptEvent with correct will be called</dd>
TEST_F(FunctionGroupManagerProjectTest, stateClientCallbackDummyFG)
{
    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("DummyFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));
    EXPECT_CALL(m_eh, acceptEvent(_, "DummyFG;Off"));
    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, _, _));
    EXPECT_NO_THROW(m_fgm->stateClientCallback(executionErrorEvent));
}

/// <dt>Description</dt><dd>Check stateClientCallback() with calling with invalid argument "MachineFG"</dd>
/// <dt>Expected result</dt><dd>nothing will be called</dd>
TEST_F(FunctionGroupManagerProjectTest, RecoveryHandlerFailedBecauseMachineFG)
{
    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("MachineFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));
    EXPECT_NO_THROW(m_fgm->stateClientCallback(executionErrorEvent));
}

TEST_F(FunctionGroupManagerProjectTest,
       handleEvent__EV_FGM_EXECUTION_ERROR_withTwoValidParameters__SetFgStateEventIsSent)
{
    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, 0U, "DefaultFG")).WillOnce(Invoke(getFGRecoveryAction));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Test"));

    m_fgm->handleEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;0");
}

TEST_F(FunctionGroupManagerProjectTest,
       handleEvent__EV_FGM_EXECUTION_ERROR_withThreeParameters__SetFgStateEventIsNotSentAndDLTErrorLogIsPrinted)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, _)).Times(0);

    m_fgm->handleEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;0;3rdInvalidParameter");

    EXPECT_TRUE(traces.contains(
        CLogger::LogLevel::Error,
        "Handling of EV_FGM_EXECUTION_ERROR failed due invalid number of data parameters = 3 but should be 2"));
}

TEST_F(
    FunctionGroupManagerProjectTest,
    handleEvent__EV_FGM_EXECUTION_ERROR_withNonNumericSecondParameter__SetFgStateEventIsNotSentAndDLTErrorLogIsPrinted)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, _)).Times(0);

    m_fgm->handleEvent(EV_FGM_EXECUTION_ERROR, "DefaultFG;2ndParameterNotNumeric");

    EXPECT_TRUE(traces.contains(
        CLogger::LogLevel::Error,
        "Handling of EV_FGM_EXECUTION_ERROR failed due conversion error of \"2ndParameterNotNumeric\" to UInt32"));
}

TEST_F(FunctionGroupManagerProjectTest,
       handleExecutionError__withExecutionErrorIs0ForMachineFG__DLTLogForExecutionErrorIsPrinted)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("MachineFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Execution error for \"MachineFG\" is not handled"));
}

TEST_F(
    FunctionGroupManagerProjectTest,
    handleExecutionError__withExecutionErrorIs0ForDefaultFGAndConfigIsAvailable__NoDLTLogForMissingConfigIsPrinted_SetFgStateEventWithFGTestIsSentToFGM)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    std::string functionGroup = std::string(executionErrorEvent.functionGroup.short_name.data());

    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, _, _)).WillOnce(Invoke(getFGRecoveryAction));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, functionGroup + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Test"));

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);

    EXPECT_FALSE(
        traces.contains(CLogger::LogLevel::Error,
                        "No recovery actions configured for execution error 0 and function group \"DefaultFG\""));
}

TEST_F(
    FunctionGroupManagerProjectTest,
    handleExecutionError__withExecutionErrorIs0ForDefaultFGAndConfigIsNotAvailable__DLTLogForMissingConfigIsPrinted_SetFgStateEventWithFGOffIsSentToFGM)
{
    bosch::vrte::stm::testing::CCaptureTraces traces;

    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    std::string functionGroup = std::string(executionErrorEvent.functionGroup.short_name.data());

    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, _, _)).WillOnce(Return(false));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, functionGroup + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Off"));

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error,
                                "No recovery actions configured for execution error 0 and function "
                                "group \"DefaultFG\" use default function group state \"Off\""));
}

TEST_F(
    FunctionGroupManagerProjectTest,
    handleExecutionError__calledTwiceWithSameExecutionErrorAndFG__SetFgStateEventIsSentToFGMOnlyOnceAndSendAliveTokenResponseIsSetToFalse)
{
    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    std::string functionGroup = std::string(executionErrorEvent.functionGroup.short_name.data());

    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, _, _)).WillRepeatedly(Invoke(getFGRecoveryAction));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, functionGroup + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Test"));

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);
    EXPECT_TRUE(m_fgm->isSendAliveTokenResponse());

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);
    EXPECT_FALSE(m_fgm->isSendAliveTokenResponse());
}

TEST_F(
    FunctionGroupManagerProjectTest,
    handleExecutionError__withExecutionErrorIs0ForDefaultFGAndSendAliveTokenResponseIsFalse__SetFgStateEventIsNotSentToFGM)
{
    ara::exec::ExecutionError      executionError(0U);
    ara::exec::FunctionGroup       fg(ara::core::String("DefaultFG"));
    ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, std::move(fg));

    std::string functionGroup = std::string(executionErrorEvent.functionGroup.short_name.data());

    m_fgm->stopSendingAliveTokenResponse();

    EXPECT_CALL(m_configManager, getFGRecoveryAction(_, _, _)).WillRepeatedly(Invoke(getFGRecoveryAction));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_SET_FG_STATE, _)).Times(0);

    m_fgm->handleExecutionError(m_eh, m_configManager, executionErrorEvent);
}

// FunctionGroupManagerProjectTest Filtering Request test class
class FunctionGroupManagerProjectTest_FilterRequests : public FunctionGroupManagerProjectTest_TwoFG
{
public:
    void expectInitialMachineTransitionSuccessful(bool f_success = true)
    {
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
            .WillRepeatedly(::testing::Invoke([f_success]() {
                ara::core::Promise<void> p;
                ara::core::Future<void>  future = p.get_future();
                f_success ? p.set_value() : p.SetError(ara::exec::ExecErrc::kFailed);
                return future;
            }));

        EXPECT_CALL(m_eh, acceptEvent(f_success ? EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS
                                                : EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL,
                                      ::testing::_))
            .Times(1);
        m_fgm->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, "");
    }
};

// <dt>Description</dt><dd>Verify that Fg state change request is rejected when initial machine state transition status
// has not been received</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_InitialMachineStateNotReached_RequestRejected)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is rejected when initial machine state transition is
// failed</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_InitialMachineStateTransitionError_RequestRejected)
{
    expectInitialMachineTransitionSuccessful(false);

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Machine Fg  state change request is forwarded to plugin when initial machine
// state transition is failed</dd> <dt>Expected result</dt><dd>Fg state change request is forwarded to plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceivedForMachineFg_InitialMachineStateTransitionError_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful(false);

    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Restart")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "MachineFG;Restart");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when initial machine state
// transition status is received as successful</dd> <dt>Expected result</dt><dd>Fg state change request is forwarded to
// plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_InitialMachineStateReached_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is rejected when it contains unparsable data section</dd>
// <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests, fgStateChangeRequestReceived_InvalidData_RequestRejected)
{
    expectInitialMachineTransitionSuccessful();

    bosch::vrte::stm::testing::CCaptureTraces traces;

    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG");

    EXPECT_TRUE(traces.contains(CLogger::LogLevel::Error, "Could not parse data"));
}

// <dt>Description</dt><dd>Verify that Fg state change request is rejected when the FG is among the persisted verify
// update FGs</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_FgIsAmongPersistedVerifyUpdateFgs_RequestRejected)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->handleEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "DefaultFG,DummyFG");

    EXPECT_EQ(m_fgm->m_sota.fgNamesInSession.size(), 2U);
    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.count("DefaultFG"));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when the FG is not among the
// persisted verify update FGs</dd> <dt>Expected result</dt><dd>Fg state change request is forwarded to plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_FgIsNotAmongPersistedVerifyUpdateFgs_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->handleEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "DummyFG,DummyFG2");

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when update session finishes
// although the FG is among the persisted verify update FGs</dd> <dt>Expected result</dt><dd>Fg state change request is
// forwarded to plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_FgIsAmongPersistedVerifyUpdateFgs_ExitUpdate_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->handleEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "DefaultFG,DummyFG");
    m_fgm->handleEvent(EV_OSM_UPDATE_EXIT);

    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.empty());

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when new update session starts
// although the FG is among the persisted verify update FGs of previous update session</dd> <dt>Expected
// result</dt><dd>Fg state change request is forwarded to plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceived_FgIsAmongPersistedVerifyUpdateFgs_StartNewUpdate_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->handleEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "DefaultFG,DummyFG");
    m_fgm->handleEvent(EV_OSM_START_UPDATE_OK);

    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.empty());

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Machine Fg state change request is forwarded to plugin when it is under
// update</dd> <dt>Expected result</dt><dd>Fg state change request is forwarded to plugin</dd>
TEST_F(FunctionGroupManagerProjectTest_FilterRequests,
       fgStateChangeRequestReceivedForMachineFG_FgIsUnderUpdate_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->m_sota.fgNamesInSession.insert("MachineFG");

    EXPECT_CALL(*m_plugin, acceptEvent(EV_EH_SET_FG_STATE, "Restart")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "MachineFG;Restart");
}

// FunctionGroupManagerProjectTest Filtering Request with parameterised Update Steps test class
class FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps
    : public FunctionGroupManagerProjectTest_FilterRequests,
      public ::testing::WithParamInterface<std::tuple<uint64_t, uint64_t>>
{
};

// <dt>Description</dt><dd>Verify that Fg state change request is rejected when an update state is activated with the
// given FG</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_P(FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps,
       fgStateChangeRequestReceived_FgIsUnderUpdate_RequestRejected)
{
    expectInitialMachineTransitionSuccessful();

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "DefaultFG;Off");

    EXPECT_EQ(m_fgm->m_sota.fgNamesInSession.size(), 1U);
    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.count("DefaultFG"));

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(0);
    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when update session finishes
// although an update state has been activated with the given FG</dd> <dt>Expected result</dt><dd>Fg state change
// request is forwarded to plugin</dd>
TEST_P(FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps,
       fgStateChangeRequestReceived_FgIsUnderUpdate_ExitUpdate_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "DefaultFG;Off");
    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.count("DefaultFG"));
    m_fgm->handleEvent(EV_OSM_UPDATE_EXIT);

    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.empty());

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify that Fg state change request is forwarded to plugin when a new session started
// although an update state has been activated with the given FG in last session</dd> <dt>Expected result</dt><dd>Fg
// state change request is forwarded to plugin</dd>
TEST_P(FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps,
       fgStateChangeRequestReceived_FgIsUnderUpdate_StartNewUpdate_RequestForwarded)
{
    expectInitialMachineTransitionSuccessful();

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "DefaultFG;Off");
    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.count("DefaultFG"));
    m_fgm->handleEvent(EV_OSM_START_UPDATE_OK);

    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.empty());

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "On")).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
}

// <dt>Description</dt><dd>Verify internal FGs under update list is updated when an update state fg change state request
// is received</dd> <dt>Expected result</dt><dd>New FGs are added to internal FGs under update list</dd>
TEST_P(FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps, updateStateFgRequestReceived_SotaFgListIncremented)
{
    expectInitialMachineTransitionSuccessful();

    m_fgm->m_sota.fgNamesInSession.insert("DummyFG");

    EXPECT_CALL(*m_pluginDefaultFG, acceptEvent(EV_EH_SET_FG_STATE, "Off")).Times(1);
    m_fgm->handleEvent(std::get<0>(GetParam()), "DefaultFG;Off");

    EXPECT_EQ(m_fgm->m_sota.fgNamesInSession.size(), 2U);
    EXPECT_TRUE(m_fgm->m_sota.fgNamesInSession.count("DefaultFG"));
}

INSTANTIATE_TEST_CASE_P(Parameterized,
                        FunctionGroupManagerProjectTest_FilterRequests_UpdateSteps,
                        ::testing::Values(std::make_tuple(EV_EH_PREPARE_UPDATE_SET_FG_STATE, 0),
                                          std::make_tuple(EV_EH_VERIFY_UPDATE_SET_FG_STATE, 0),
                                          std::make_tuple(EV_EH_PREPARE_ROLLBACK_SET_FG_STATE, 0),
                                          std::make_tuple(EV_EH_STOP_UPDATE_SET_FG_STATE, 0)));

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
