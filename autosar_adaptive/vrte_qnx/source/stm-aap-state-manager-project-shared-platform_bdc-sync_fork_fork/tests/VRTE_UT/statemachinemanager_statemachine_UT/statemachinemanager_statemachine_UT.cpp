//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/statemachinemanager_statemachine_UT/statemachinemanager_statemachine_UT.cpp
/// @brief     Unit test for StateMachineManagerProject
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the StateMachine class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#define protected public
#define private public
#include "bosch/vrte/stm/smm/statemachine.hpp"
#undef protected
#undef private

#include <ara/core/vector.h>

#include "thread"
#include <gtest/gtest.h>

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;
using ::testing::ReturnRef;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{
namespace testing
{

/// @defgroup StateMachine_Test StateMachine unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: StateMachineTest
///     :id: TS_UNIT_StateMachineTest
///     :tags: test_equi_class, test_boundary
///
///     Tests enqueueActionItems, processRequests, addRequest, handleRequestResponse and stopCurrentRequest functions of State Machines under different scenarios.
///
///     .. doxygengroup:: StateMachine_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class StateMachineTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillRepeatedly(Return(m_testConfigStorage));
        EXPECT_CALL(*ecucfg::g_mockCNMConfig, getInstanceIdByNetworkHandle(_)).WillRepeatedly(Return(m_instanceId));
        m_testConfigStorage = std::make_shared<ecucfg::CNMConfig>();

        ecucfg::TransitionRequestTableItems lookupTableItem1{"101", "S_On", "S_Full"};
        ecucfg::TransitionRequestTableItems lookupTableItem2{"ANY", "", "S_Recovery"};

        ecucfg::StateMachineInfo stateMachineInfo{"stateMachine1",
                                                  "",
                                                  {lookupTableItem1, lookupTableItem2},
                                                  {

                                                  },
                                                  "initState",
                                                  "finalState",
                                                  "",
                                                  "prepareUpdate",
                                                  "prepareRollback",
                                                  "verifyUpdate",
                                                  "afterUpdate"};
        stateMachinePtr = std::make_shared<CStateMachine>(eh, stateMachineInfo, m_testConfigStorage);
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
    eh::CIEventHandlerMockDelegate     eh;
    ecucfg::CConfigManagerProject      ecucfg;
    std::shared_ptr<ecucfg::CNMConfig> m_testConfigStorage;
    uint32_t                           m_instanceId = 60000U;
    std::shared_ptr<CStateMachine>     stateMachinePtr;
};

TEST_F(StateMachineTest, constructor_m_stmStateMachineFunctionality_Type_CONTROLLER)
{
    ecucfg::StateMachineInfo stateMachineInfo{};
    stateMachineInfo.m_stmStateMachineFunctionality_Type = ecucfg::CONTROLLER;
    stateMachinePtr = std::make_shared<CStateMachine>(eh, stateMachineInfo, m_testConfigStorage);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: enqueueActionItems**
///
/// Description:
///      Enqueue action items
/// Expected Result:
///       The requests are successfully stored inside the m_requests vector through the
/// enqueueActionItems method.
///
/// @endverbatim
TEST_F(StateMachineTest, enqueueActionItems)
{
    Vector<String> input = {"SYNC", "test1/test2", "SYNC", "invalid", "Sleep/3"};

    EXPECT_EQ(stateMachinePtr->m_requests.size(), 0U);
    stateMachinePtr->enqueueActionItems(input);
    EXPECT_EQ(stateMachinePtr->m_requests.size(), 3U);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: processRequests**
///
/// Description:
///      Process stored requests successfully
/// Expected Result:
///       The already stored requests inside the m_requests vector are being processed by
/// sending the corresponding events to event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, processRequests)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("SM_1;start"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("SM_1;stop"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_FG_STATE, _)).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;test", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;stop", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"MachineFG;Startup", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;test;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->setTimeoutValue(std::chrono::milliseconds(1000));
    stateMachinePtr->processRequests();

    EXPECT_EQ(stateMachinePtr->m_syncWaiting, false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: processRequests_network_handle**
///
/// Description:
///      Process stored requests successfully
/// Expected Result:
///       The already stored network handle requests inside the m_requests vector are being
/// processed by sending the corresponding events to event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, processRequests_network_handle)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_NM_SET_NMH_STATE, String("60000;kFullCom"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_NM_SET_NMH_STATE, String("60000;kNoCom"))).Times(1);

    stateMachinePtr->addRequest({"NM_NetworkHandle_PN1;fullCom", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"NM_NetworkHandle_PN1;noCom", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->processRequests();
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: processRequestsSync**
///
/// Description:
///      Process stored requests successfully
/// Expected Result:
///       The already stored requests inside the m_requests vector are being processed by
/// setting the m_syncWaiting flag to true (SYNC)
///
/// @endverbatim
TEST_F(StateMachineTest, processRequestsSync)
{
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->processRequests();

    EXPECT_EQ(stateMachinePtr->m_syncWaiting, true);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: stopCurrentSleepRequestAndDontStartInvalidSleepTimerConversion**
///
/// Description:
///      Stop the current request for sleep action item
/// Expected Result:
///       The ongoing process is removed from the m_requests vector, sleep thread is joined and an
/// EV_EH_SET_SM_STATE_CANCELED event is sent to the event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, stopCurrentSleepRequestAndDontStartInvalidSleepTimerConversion)
{
    EXPECT_CALL(*g_mockCTimeout, start(_, _)).WillRepeatedly(Return(false));
    EXPECT_CALL(*g_mockCTimeout, abort()).Times(3);
    stateMachinePtr->setCurrentTrigger("trigger");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_CANCELED, String("stateMachine1;trigger"))).Times(1);

    stateMachinePtr->addRequest({"Sleep;3", RequestType::kSleep});
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});

    stateMachinePtr->processRequests();
    stateMachinePtr->stopCurrentRequest();

    EXPECT_EQ(stateMachinePtr->isSleepWaiting(), false);
    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);

    stateMachinePtr->addRequest({"Sleep;abc", RequestType::kSleep});
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});

    stateMachinePtr->processRequests();
    uint32_t val;

    EXPECT_FALSE(bosch::vrte::stm::ToUint32("abc", val));
}

TEST_F(StateMachineTest, stopCurrentSleepRequestTimeout)
{
    EXPECT_CALL(*g_mockCTimeout, start(_, _)).WillRepeatedly(Return(true));
    EXPECT_CALL(*g_mockCTimeout, abort()).Times(3);
    stateMachinePtr->setCurrentTrigger("trigger");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_CANCELED, String("stateMachine1;trigger"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SLEEP_SUCCESS, _)).Times(1);

    stateMachinePtr->addRequest({"Sleep;3", RequestType::kSleep});
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});

    stateMachinePtr->processRequests();
    stateMachinePtr->stopCurrentRequest();

    EXPECT_EQ(stateMachinePtr->isSleepWaiting(), false);
    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);

    // simulate timeout
    g_mockCTimeout->m_callback();
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponse**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       The request for which the transition response has been received is first erased from the
/// m_requests vector. When SYNC is the only request left inside the vector, the m_syncWaiting flag is set to
/// false.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponse)
{
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;stop", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), false);

    stateMachinePtr->handleRequestResponse("SM_1;stop", true);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
    EXPECT_EQ(stateMachinePtr->isSyncWaiting(), false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseNotEmptyAfterSync**
///
/// Description:
///      Handle of request responses after SYNC
/// Expected Result:
///       The request for which the transition response has been received is first erased from the
/// m_requests vector. Then SYNC is erased from the vector, the request vector is not empty and the m_syncWaiting flag
/// is set to false.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseNotEmptyAfterSync)
{
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->addRequest({"SM_1;stop", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), false);

    stateMachinePtr->handleRequestResponse("SM_1;stop", true);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
    EXPECT_EQ(stateMachinePtr->isSyncWaiting(), false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseElseCase**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       The transiton response for the request is false, thus the m_requests vector is cleared
/// and the m_syncWaiting flag is set to false; an EV_EH_SET_SM_STATE_TRANSITION_FAILED event is further sent to the
/// event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseElseCase)
{
    stateMachinePtr->setCurrentTrigger("1000");
    stateMachinePtr->setErrorRecoveryOngoing(false);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, String("stateMachine1;1000"))).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->handleRequestResponse("SM_1;start", false);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
    EXPECT_EQ(stateMachinePtr->isSyncWaiting(), false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseElseCaseErrorRecoveryOngoing**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       The transiton response for the request is false, thus the m_requests vector is cleared
/// and the m_syncWaiting flag is set to false; an EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED event is further sent to the
/// event handler, since an error recovery action was ongoing, and the errorRecoveryOngoing flag is set back to
/// false.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseElseCaseErrorRecoveryOngoing)
{
    stateMachinePtr->setCurrentTrigger("1000");
    stateMachinePtr->setErrorRecoveryOngoing(true);
    stateMachinePtr->setAffectedFG("FG1");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, String("FG1;1000"))).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->handleRequestResponse("SM_1;start", false);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
    EXPECT_EQ(stateMachinePtr->isSyncWaiting(), false);
    EXPECT_EQ(stateMachinePtr->isErrorRecoveryOngoing(), false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseEmptyCase**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       The request for which the transition response has been received is first erased from the
/// m_requests vector. The m_requests vector is empty, thus current state can now get the value of next state; an
/// EV_EH_SET_SM_STATE_SUCCESS event is sent to the event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseEmptyCase)
{
    stateMachinePtr->setCurrentTrigger("1000");
    stateMachinePtr->setNextState("nextState");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_SUCCESS, String("stateMachine1;1000"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, String("stateMachine1;nextState"))).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);

    EXPECT_EQ(stateMachinePtr->m_currentState, stateMachinePtr->m_nextState);
}

TEST_F(StateMachineTest, handleRequestResponseTimeoutExceededCase)
{
    stateMachinePtr->setCurrentTrigger("1000");
    stateMachinePtr->setNextState("nextState");
    stateMachinePtr->m_timeoutExceeded = true;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_SUCCESS, String("stateMachine1;1000"))).Times(0);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);
}

TEST_F(StateMachineTest, processRequestsWithRequestsEmpty)
{
    stateMachinePtr->setCurrentTrigger("trigger");
    stateMachinePtr->setTimeoutValue(std::chrono::milliseconds(0U));
    EXPECT_EQ(stateMachinePtr->m_requests.size(), 0U);

    stateMachinePtr->processRequests();

    EXPECT_EQ(stateMachinePtr->m_timeoutExceeded, false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseEmptyCaseController**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       The request for which the transition response has been received is first erased from the
/// m_requests vector. The m_requests vector is empty, thus current state can now get the value of next state; an
/// EV_SMM_SM_STARTUP_FINISHED and an EV_EH_SET_SM_SERVICE_INSTANCE event are sent to the event handler, since the controller
/// has just been started.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseEmptyCaseController)
{
    stateMachinePtr->setCurrentTrigger("trigger");
    stateMachinePtr->m_currentState = stateMachinePtr->getInitState();

    stateMachinePtr->setType(EStateMachineType::controller);

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, String("stateMachine1;start"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SMM_SM_STARTUP_FINISHED, String(""))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: handleRequestResponseEmptyCaseErrorRecoveryOngoing**
///
/// Description:
///      Handle of request responses
/// Expected Result:
///       EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS event is sent to the event handler, since an error recovery action was
/// ongoing, and the errorRecoveryOngoing flag is set back to false.
///
/// @endverbatim
TEST_F(StateMachineTest, handleRequestResponseEmptyCaseErrorRecoveryOngoing)
{
    stateMachinePtr->setCurrentTrigger("1000");
    stateMachinePtr->setErrorRecoveryOngoing(true);
    stateMachinePtr->setNextState("nextState");
    stateMachinePtr->setAffectedFG("FG1");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS, String("FG1;1000"))).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->handleRequestResponse("SM_1;start", true);

    EXPECT_EQ(stateMachinePtr->m_currentState, stateMachinePtr->m_nextState);
    EXPECT_EQ(stateMachinePtr->isErrorRecoveryOngoing(), false);
}

/// @addtogroup StateMachine_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: stopCurrentRequest**
///
/// Description:
///      Stop the current request
/// Expected Result:
///       The ongoing process is removed from the m_requests vector and an
/// EV_EH_SET_SM_STATE_CANCELED event is sent to the event handler.
///
/// @endverbatim
TEST_F(StateMachineTest, stopCurrentRequest)
{
    EXPECT_CALL(*g_mockCTimeout, abort()).Times(2);
    stateMachinePtr->setSleep(true);
    stateMachinePtr->setCurrentTrigger("trigger");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_CANCELED, String("stateMachine1;trigger"))).Times(1);

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->stopCurrentRequest();

    EXPECT_EQ(stateMachinePtr->isRequestsEmpty(), true);
    EXPECT_EQ(stateMachinePtr->isSleepWaiting(), false);
}

TEST_F(StateMachineTest, actionListTimeoutExceededScenario)
{
    stateMachinePtr->setCurrentTrigger("trigger");
    stateMachinePtr->setTimeoutValue(std::chrono::milliseconds(0U));
    EXPECT_CALL(*g_mockCTimeout, start(std::chrono::milliseconds(0U), _)).WillOnce(Return(true));

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->addRequest({"SM_1;stop", RequestType::kFunctionGroupStateChange});

    stateMachinePtr->processRequests();

    g_mockCTimeout->expire();
}

TEST_F(StateMachineTest, actionListTimeoutIsAlreadyRunning)
{
    stateMachinePtr->setCurrentTrigger("trigger");
    stateMachinePtr->setTimeoutValue(std::chrono::milliseconds(0U));
    EXPECT_CALL(*g_mockCTimeout, isRunning()).WillOnce(Return(true));

    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});
    stateMachinePtr->addRequest({"SYNC", RequestType::kSyncPoint});
    stateMachinePtr->addRequest({"SM_1;stop", RequestType::kFunctionGroupStateChange});

    stateMachinePtr->processRequests();
    EXPECT_EQ(stateMachinePtr->m_timeoutExceeded, false);
}

TEST_F(StateMachineTest, setTimeoutExceededFlag)
{
    stateMachinePtr->setTimeoutExceeded(true);

    EXPECT_TRUE(stateMachinePtr->m_timeoutExceeded);
}

TEST_F(StateMachineTest, setInternalRecoveryStartedFlag)
{
    stateMachinePtr->setInternalRecoveryStarted(true);

    EXPECT_TRUE(stateMachinePtr->m_internalRecoveryStarted);
}

TEST_F(StateMachineTest, clearRequestsFromStateMachine)
{
    stateMachinePtr->addRequest({"SM_1;start", RequestType::kFunctionGroupStateChange});

    EXPECT_EQ(stateMachinePtr->m_requests.size(), 1U);

    stateMachinePtr->clearRequests();

    EXPECT_EQ(stateMachinePtr->m_requests.size(), 0U);
}

TEST_F(StateMachineTest, setStateMachineFGList)
{
    stateMachinePtr->setStateMachineFGList(Set<String>());
}

TEST_F(StateMachineTest, setCurrentState)
{
    stateMachinePtr->setCurrentState("S_On");
    EXPECT_EQ(stateMachinePtr->getCurrentState(), "S_On");
}

TEST_F(StateMachineTest, setRunning)
{
    EXPECT_NO_THROW(stateMachinePtr->setRunning(true));
    EXPECT_TRUE(stateMachinePtr->m_running);
    EXPECT_NO_THROW(stateMachinePtr->setRunning(false));
    EXPECT_FALSE(stateMachinePtr->m_running);
}

TEST_F(StateMachineTest, getters)
{
    // check that references are returned
    EXPECT_EQ(&(stateMachinePtr->getRequests()), &(stateMachinePtr->m_requests));
    EXPECT_EQ(&(stateMachinePtr->getName()), &(stateMachinePtr->m_stateMachineName));
    EXPECT_EQ(&(stateMachinePtr->getStateMachineFGList()), &(stateMachinePtr->m_stateMachineFGList));
    EXPECT_EQ(&(stateMachinePtr->getInitState()), &(stateMachinePtr->m_initState));
    EXPECT_EQ(&(stateMachinePtr->getFinalState()), &(stateMachinePtr->m_finalState));
    EXPECT_EQ(&(stateMachinePtr->getCurrentState()), &(stateMachinePtr->m_currentState));

    EXPECT_EQ(&(stateMachinePtr->getPrepareUpdateState()), &(stateMachinePtr->m_prepareUpdateState));
    EXPECT_EQ(&(stateMachinePtr->getPrepareRollbackState()), &(stateMachinePtr->m_prepareRollbackState));
    EXPECT_EQ(&(stateMachinePtr->getVerifyUpdateState()), &(stateMachinePtr->m_verifyUpdateState));
    EXPECT_EQ(&(stateMachinePtr->getRestartState()), &(stateMachinePtr->m_restartState));
    EXPECT_EQ(&(stateMachinePtr->getContinueUpdate()), &(stateMachinePtr->m_continueUpdateState));
    EXPECT_EQ(&(stateMachinePtr->getAfterUpdateState()), &(stateMachinePtr->m_afterUpdateState));

    // no reference returned here
    EXPECT_EQ(stateMachinePtr->getType(), stateMachinePtr->m_type);
}

TEST_F(StateMachineTest, isRunning)
{
    stateMachinePtr->m_running = true;
    EXPECT_TRUE(stateMachinePtr->isRunning());
    stateMachinePtr->m_running = false;
    EXPECT_FALSE(stateMachinePtr->isRunning());
}

TEST_F(StateMachineTest, isInternalRecoveryStarted)
{
    stateMachinePtr->m_internalRecoveryStarted = true;
    EXPECT_TRUE(stateMachinePtr->isInternalRecoveryStarted());
}

}  // namespace testing
}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
