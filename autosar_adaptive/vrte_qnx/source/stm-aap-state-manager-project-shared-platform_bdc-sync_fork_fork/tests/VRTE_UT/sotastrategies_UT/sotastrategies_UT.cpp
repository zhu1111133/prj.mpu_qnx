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
/// @file      tests/VRTE_UT/sotastrategies_UT/sotastrategies_UT.cpp
/// @brief     Unit test of CUpdateRequestSkeletonImpl class
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/mock_abort.hpp"
#include "ara/exec/mock_istateclient.hpp"
// #include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ceventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/smm/mock_statemachine.h"
#include "bosch/vrte/stm/smm/mock_statemachinemanager.h"
#include "bosch/vrte/stm/smm/mock_transitiontable.h"
#include "bosch/vrte/stm/mock_stringutils.hpp"

#define private public
#define protected public
#include "bosch/vrte/stm/smm/mock_statemachinemanagerproject.h"
#include "bosch/vrte/stm/smm/sotastrategies.cpp"
#undef private
#undef protected

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

namespace bosch
{
namespace vrte
{
namespace stm
{

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::StrEq;

class CSotaStrategyPrepareBaseTest : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
        m_eh         = std::make_shared<eh::CEventHandler>(m_eventNames);
        m_smmp       = std::make_shared<smm::CStateMachineManagerProject>(*m_eh, m_ecucfg, m_persistancyHander, "");
        m_cnn_config = std::make_shared<ecucfg::CNMConfig>();
        ecucfg::StateMachineInfo stateMachineInfo{};
        m_state_machine = std::make_shared<smm::CStateMachine>(*m_eh, stateMachineInfo, m_cnn_config);

        m_transitionTable = std::make_shared<smm::CTransitionTable>(*m_eh, "stateMachineName", m_lookUpTable);
        m_state_machines  = std::make_shared<Vector<String>>();
        m_state_machines->push_back("machine1");
        m_state_machines->push_back("machine2");
        m_controllername = std::make_shared<String>("constrollername");
    }
    static void TearDownTestCase()
    {
        StateManagementTest::TearDownTestCase();
        m_controllername.reset();
        m_state_machines.reset();
        m_transitionTable.reset();
        m_cnn_config.reset();
        m_smmp.reset();
        m_eh.reset();
    }
    static std::shared_ptr<smm::CStateMachine>               m_state_machine;
    static std::shared_ptr<String>                           m_controllername;
    static std::shared_ptr<Vector<String>>                   m_state_machines;
    static std::map<uint64_t, const std::string>             m_eventMap;
    static bosch::vrte::stm::eh::CEventNames                 m_eventNames;
    static std::shared_ptr<eh::CEventHandler>                m_eh;
    static ecucfg::CIConfigManagerMockDelegate               m_ecucfg;
    static persistency::CIPersistencyHandlerMockDelegate     m_persistancyHander;
    static std::shared_ptr<smm::CStateMachineManagerProject> m_smmp;
    static std::shared_ptr<ecucfg::CNMConfig>                m_cnn_config;
    static Vector<ecucfg::TransitionRequestTableItems>       m_lookUpTable;
    static std::shared_ptr<smm::CTransitionTable>            m_transitionTable;
};

std::map<uint64_t, const std::string> CSotaStrategyPrepareBaseTest::m_eventMap;
eh::CEventNames                       CSotaStrategyPrepareBaseTest::m_eventNames(m_eventMap);

std::shared_ptr<eh::CEventHandler>                CSotaStrategyPrepareBaseTest::m_eh{};
ecucfg::CIConfigManagerMockDelegate               CSotaStrategyPrepareBaseTest::m_ecucfg{};
persistency::CIPersistencyHandlerMockDelegate     CSotaStrategyPrepareBaseTest::m_persistancyHander{};
std::shared_ptr<smm::CStateMachineManagerProject> CSotaStrategyPrepareBaseTest::m_smmp{nullptr};
std::shared_ptr<Vector<String>>                   CSotaStrategyPrepareBaseTest::m_state_machines;
std::shared_ptr<String>                           CSotaStrategyPrepareBaseTest::m_controllername;
std::shared_ptr<smm::CStateMachine>               CSotaStrategyPrepareBaseTest::m_state_machine{nullptr};
std::shared_ptr<ecucfg::CNMConfig>                CSotaStrategyPrepareBaseTest::m_cnn_config{nullptr};
std::shared_ptr<smm::CTransitionTable>            CSotaStrategyPrepareBaseTest::m_transitionTable{nullptr};
Vector<ecucfg::TransitionRequestTableItems>       CSotaStrategyPrepareBaseTest::m_lookUpTable{};

class CSotaStrategyPrepareUpdateTest : public CSotaStrategyPrepareBaseTest
{
public:
    void sotaPrepare(bool f_stateOfMachines)
    {
        Vector<String> arg;
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
            .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
                machines = *m_state_machines;
                return true;
            }));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
        EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
        EXPECT_NO_THROW(m_sota->start(arg));
        ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
        m_sota->m_stateMachineStageDone[0] = f_stateOfMachines;
        m_sota->m_stateMachineStageDone[1] = f_stateOfMachines;
        if (f_stateOfMachines)
        {
            EXPECT_TRUE(m_sota->areAllStateMachinesDone());
        }
    }
    void SetUp() override
    {
        m_sota = std::make_unique<smm::CSotaStrategyPrepareUpdate>(*m_eh, m_ecucfg, *m_smmp);
    }
    void TearDown() override
    {
        m_sota.reset();
        StateManagementTest::TearDown();
    }
    std::unique_ptr<smm::CSotaStrategyPrepareUpdate> m_sota;
};

TEST_F(CSotaStrategyPrepareUpdateTest, ConstructorDestructor_Success)
{
    EXPECT_NO_THROW(smm::CSotaStrategyPrepareUpdate(*m_eh, m_ecucfg, *m_smmp));
}

TEST_F(CSotaStrategyPrepareUpdateTest, start_getStateMachines_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE, _)).Times(1);
    EXPECT_FALSE(m_sota->start(arg));
}

TEST_F(CSotaStrategyPrepareUpdateTest, start_getStateMachines_empty)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>& arg) {
            machines = arg;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    EXPECT_EQ(0U, m_sota->m_stateMachineStageDone.size());
}

TEST_F(CSotaStrategyPrepareUpdateTest, start_getStateMachines_populated)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
            machines = *m_state_machines;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[0]);
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[1]);

    // set first state machines to done
    EXPECT_TRUE(m_sota->setStateMachineDone((*m_state_machines)[0]));
    EXPECT_FALSE(m_sota->areAllStateMachinesDone());

    // set second state machines to done
    EXPECT_TRUE(m_sota->setStateMachineDone((*m_state_machines)[1]));
    EXPECT_TRUE(m_sota->areAllStateMachinesDone());

    // set first state machines second time to done
    EXPECT_FALSE(m_sota->setStateMachineDone((*m_state_machines)[0]));

    // clear all state machines done
    EXPECT_NO_THROW(m_sota->clearAllStateMachinesDone());
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[0]);
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[1]);
}

TEST_F(CSotaStrategyPrepareUpdateTest, blockAgentInterfaces)
{
    sotaPrepare(true);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[0])).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[1])).Times(1);
    EXPECT_NO_THROW(m_sota->blockAgentInterfaces());
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[0]);
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[1]);
}

TEST_F(CSotaStrategyPrepareUpdateTest, startAgentInterfaces)
{
    sotaPrepare(true);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                            (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START_AND_BLOCK))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                            (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START_AND_BLOCK))
        .Times(1);
    EXPECT_NO_THROW(m_sota->startAgentInterfaces());
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[0]);
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[1]);
}

TEST_F(CSotaStrategyPrepareUpdateTest, requestFinalState)
{
    sotaPrepare(true);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[0]))
        .WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[1]))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });
    String finalString{"FinalizeTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getFinalState()).WillRepeatedly(ReturnRef(finalString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(finalString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(finalString)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, finalString)).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*smm::g_mockStateMachine, enqueueActionItems(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_sota->requestFinalState());
}

TEST_F(CSotaStrategyPrepareUpdateTest, stopAgentInterfaces)
{
    sotaPrepare(true);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, (*m_state_machines)[0] + ';' + ecucfg::STOP))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE, (*m_state_machines)[1] + ';' + ecucfg::STOP))
        .Times(1);
    EXPECT_NO_THROW(m_sota->stopAgentInterfaces());
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[0]);
    EXPECT_FALSE(m_sota->m_stateMachineStageDone[1]);
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventUpdateSessionActiveOk)
{
    sotaPrepare(false);
    EXPECT_FALSE(m_sota->handleEventUpdateSessionActiveOk((*m_state_machines)[0]));
    EXPECT_TRUE(m_sota->handleEventUpdateSessionActiveOk((*m_state_machines)[1]));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Warn,
                                      ::testing::HasSubstr("State machine did not intend to block its interface")))
        .Times(1);
    EXPECT_TRUE(m_sota->handleEventUpdateSessionActiveOk((*m_state_machines)[1]));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventSetAgentStateSuccess)
{
    sotaPrepare(false);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Invalid data: "))).Times(1);
    EXPECT_FALSE(m_sota->handleEventSetAgentStateSuccess("wrong"));
    EXPECT_FALSE(m_sota->handleEventSetAgentStateSuccess((*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                                         "untested"));
    EXPECT_TRUE(m_sota->handleEventSetAgentStateSuccess((*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                                        "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventSetAgentStateFailed)
{
    sotaPrepare(false);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Invalid data: "))).Times(1);
    EXPECT_FALSE(m_sota->handleEventSetAgentStateFailed("wrong"));
    EXPECT_TRUE(m_sota->handleEventSetAgentStateFailed((*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                                       "untested"));
    EXPECT_FALSE(
        m_sota->handleEventSetAgentStateFailed(String("wrong") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventSetSmServiceInstanceSuccess)
{
    sotaPrepare(false);
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Invalid data: "))).Times(1);
    EXPECT_FALSE(m_sota->handleEventSetSmServiceInstanceSuccess("wrong"));
    EXPECT_FALSE(m_sota->handleEventSetSmServiceInstanceSuccess((*m_state_machines)[0] +
                                                                FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_TRUE(m_sota->handleEventSetSmServiceInstanceSuccess((*m_state_machines)[1] +
                                                               FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventInvalidState)
{
    sotaPrepare(false);
    m_sota->m_stage = static_cast<smm::CSotaStrategyBase::Stages>(0xff);
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventStateBlockControllerInterface)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::BlockControllerInterface;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // wrong controller name
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName())
        .WillRepeatedly(ReturnRef(*m_controllername));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, "wrong"));
    // correct values
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername))
        .WillOnce(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug, ::testing::HasSubstr("debugString"))).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[0])).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[1])).Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventStateBlockAgentInterfaces)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::BlockAgentInterfaces;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // correct values
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername))
        .WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug, ::testing::HasSubstr("debugString"))).Times(2);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername));
    // correct values and all state machines done
    m_sota->m_stateMachineStageDone[0] = true;
    m_sota->m_stateMachineStageDone[1] = true;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, _)).WillRepeatedly(Return(false));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventStateRequestPrepareUpdate)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestPrepareUpdate;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    // EV_EH_SET_SM_STATE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, _)).WillRepeatedly(Return(false));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_EQ(m_sota->m_stage, smm::CSotaStrategyBase::Stages::RequestFinalState);

    // EV_EH_SET_SM_STATE_TRANSITION_FAILED
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestPrepareUpdate;
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(_, _)).Times(AnyNumber());
    // wrong call
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventStateRequestFinalState)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestFinalState;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    // EV_EH_SET_SM_STATE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(_, _)).Times(AnyNumber());
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, removeStateMachines(_)).Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));

    // EV_EH_SET_SM_STATE_TRANSITION_FAILED
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestFinalState;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_UPDATE_FAILURE, _)).Times(2);
    // wrong call
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, handleEventStateStopAgentInterfaces)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::StopAgentInterfaces;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    // EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_UPDATE_SUCCESS, _)).Times(1);
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareUpdateTest, requestPrepareUpdate)
{
    sotaPrepare(true);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[0]))
        .WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[1]))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });
    String prepareString{"PrepareUpdateTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getPrepareUpdateState()).WillRepeatedly(ReturnRef(prepareString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(prepareString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(prepareString)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, prepareString)).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*smm::g_mockStateMachine, enqueueActionItems(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_sota->requestPrepareUpdate());
}

class CSotaStrategyPrepareRollbackTest : public CSotaStrategyPrepareBaseTest
{
public:
    void sotaPrepare(bool f_stateOfMachines)
    {
        Vector<String> arg;
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
            .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
                machines = *m_state_machines;
                return true;
            }));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
        EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
        EXPECT_NO_THROW(m_sota->start(arg));
        ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
        m_sota->m_stateMachineStageDone[0] = f_stateOfMachines;
        m_sota->m_stateMachineStageDone[1] = f_stateOfMachines;
        if (f_stateOfMachines)
        {
            EXPECT_TRUE(m_sota->areAllStateMachinesDone());
        }
    }
    void SetUp() override
    {
        m_sota = std::make_unique<smm::CSotaStrategyPrepareRollback>(*m_eh, m_ecucfg, *m_smmp);
    }
    void TearDown() override
    {
        m_sota.reset();
        StateManagementTest::TearDown();
    }
    std::unique_ptr<smm::CSotaStrategyPrepareRollback> m_sota;
};

TEST_F(CSotaStrategyPrepareRollbackTest, ConstructorDestructor_Success)
{
    EXPECT_NO_THROW(smm::CSotaStrategyPrepareRollback(*m_eh, m_ecucfg, *m_smmp));
}

TEST_F(CSotaStrategyPrepareRollbackTest, start_getStateMachines_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE, _)).Times(1);
    EXPECT_NO_THROW(m_sota->start(arg));
}

TEST_F(CSotaStrategyPrepareRollbackTest, start_getStateMachines_success)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>& arg) {
            machines = arg;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    EXPECT_EQ(0U, m_sota->m_stateMachineStageDone.size());
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventInvalidState)
{
    sotaPrepare(false);
    m_sota->m_stage = static_cast<smm::CSotaStrategyBase::Stages>(0xff);
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventStateBlockControllerInterface)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::BlockControllerInterface;
    // invalid event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // wrong f_data
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, "wrong"));

    // correct f_data
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillOnce(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(1U);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[0])).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, (*m_state_machines)[1])).Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername));
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventStateBlockAgentInterfaces)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::BlockAgentInterfaces;
    // invalid event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // first call not enough for "areAllStateMachinesDone" true
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _))
        .WillOnce(Return("debugString"))
        .WillOnce(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(2U);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, (*m_state_machines)[0]));
    // second fullfills "areAllStateMachinesDone" true
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, _))
        .WillOnce(Return(false))
        .WillOnce(Return(false));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, (*m_state_machines)[1]));
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventStateRequestPrepareRollback)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestPrepareRollback;
    // invalid event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // first call not enough for "areAllStateMachinesDone" true
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(2U);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    // second fullfills "areAllStateMachinesDone" true
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, _))
        .WillOnce(Return(false))
        .WillOnce(Return(false));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_EQ(m_sota->m_stage, smm::CSotaStrategyBase::Stages::RequestFinalState);

    // EV_EH_SET_SM_STATE_TRANSITION_FAILED
    m_sota->m_stage                    = smm::CSotaStrategyBase::Stages::RequestPrepareRollback;
    m_sota->m_stateMachineStageDone[0] = false;
    m_sota->m_stateMachineStageDone[1] = false;
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data"))).Times(1U);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE, _)).Times(2U);
    // wrong call
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(3U);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    // first call
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestPrepareRollback;
    // second call
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventStateRequestFinalState)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestFinalState;
    // invalid event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(_, _)).Times(AnyNumber());
    // first call not enough for "areAllStateMachinesDone" true
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(2U);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "stop"));
    // second fullfills "areAllStateMachinesDone" true
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, removeStateMachines(_)).Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "stop"));

    // EV_EH_SET_SM_STATE_TRANSITION_FAILED
    m_sota->m_stage                    = smm::CSotaStrategyBase::Stages::RequestFinalState;
    m_sota->m_stateMachineStageDone[0] = false;
    m_sota->m_stateMachineStageDone[1] = false;

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("debugString"))).Times(3U);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE, _)).Times(2U);
    // wrong call
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Error, ::testing::HasSubstr("Invalid data: "))).Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    // first call
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestPrepareRollback;
    // second call
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareRollbackTest, handleEventStateStopAgentInterfaces)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::StopAgentInterfaces;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    // EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(_, _)).WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_ROLLBACK_SUCCESS, _)).Times(1);
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "untested"));
}

TEST_F(CSotaStrategyPrepareRollbackTest, requestPrepareRollback)
{
    sotaPrepare(true);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[0]))
        .WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[1]))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });
    String rollbackString{"PrepareRollbackTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getPrepareRollbackState()).WillRepeatedly(ReturnRef(rollbackString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(rollbackString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(rollbackString)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, rollbackString)).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*smm::g_mockStateMachine, enqueueActionItems(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_sota->requestPrepareRollback());
}

class CSotaStrategyVerifyUpdateTest : public CSotaStrategyPrepareBaseTest
{
public:
    void sotaPrepare(bool f_stateOfMachines)
    {
        Vector<String> arg;
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, reloadConfiguration()).WillOnce(Return(true));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
            .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
                machines = *m_state_machines;
                return true;
            }));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
        EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
        EXPECT_NO_THROW(m_sota->start(arg));
        ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
        m_sota->m_stateMachineStageDone[0] = f_stateOfMachines;
        m_sota->m_stateMachineStageDone[1] = f_stateOfMachines;
        if (f_stateOfMachines)
        {
            EXPECT_TRUE(m_sota->areAllStateMachinesDone());
        }
    }
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        m_sota = std::make_unique<smm::CSotaStrategyVerifyUpdate>(*m_eh, m_ecucfg, *m_smmp);
    }
    void TearDown() override
    {
        m_sota.reset();
        StateManagementTest::TearDown();
    }
    std::unique_ptr<smm::CSotaStrategyVerifyUpdate> m_sota;
};

TEST_F(CSotaStrategyVerifyUpdateTest, ConstructorDestructor_Success)
{
    EXPECT_NO_THROW(smm::CSotaStrategyVerifyUpdate(*m_eh, m_ecucfg, *m_smmp));
}

TEST_F(CSotaStrategyVerifyUpdateTest, start_reloadConfiguration_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, reloadConfiguration()).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);
    EXPECT_NO_THROW(m_sota->start(arg));
}

TEST_F(CSotaStrategyVerifyUpdateTest, start_getStateMachines_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, reloadConfiguration()).WillOnce(Return(true));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);
    EXPECT_NO_THROW(m_sota->start(arg));
}

TEST_F(CSotaStrategyVerifyUpdateTest, start_getStateMachines_success)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, reloadConfiguration()).WillOnce(Return(true));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>& arg) {
            machines = arg;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_ACTIVE, *m_controllername)).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    EXPECT_EQ(0U, m_sota->m_stateMachineStageDone.size());
}

TEST_F(CSotaStrategyVerifyUpdateTest, handleEventInvalidState)
{
    sotaPrepare(false);
    m_sota->m_stage = static_cast<smm::CSotaStrategyBase::Stages>(0xff);
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
}

TEST_F(CSotaStrategyVerifyUpdateTest, handleEventStateBlockControllerInterface)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::BlockControllerInterface;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // wrong controller name
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName())
        .WillRepeatedly(ReturnRef(*m_controllername));
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, "wrong"));
    // correct values
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[0]))
        .WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, (*m_state_machines)[1]))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });

    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername))
        .WillOnce(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug, ::testing::HasSubstr("debugString"))).Times(1);

    String nextstateString{"VerifyUpdateTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getVerifyUpdateState()).WillRepeatedly(ReturnRef(nextstateString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(nextstateString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(nextstateString)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, nextstateString)).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*smm::g_mockStateMachine, enqueueActionItems(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);

    EXPECT_FALSE(m_sota->handleEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, *m_controllername));
}

TEST_F(CSotaStrategyVerifyUpdateTest, handleEventStateRequestVerifyUpdate)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestVerifyUpdate;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));
    // EV_EH_SET_SM_STATE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_STATE_SUCCESS, _))
        .WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug, ::testing::HasSubstr("debugString"))).Times(2);
    // first
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));
    // second
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestVerifyUpdate;
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                            (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START_AND_BLOCK))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE,
                            (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + ecucfg::START_AND_BLOCK))
        .Times(1);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_SUCCESS,
                                     (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));

    m_sota->m_stage = smm::CSotaStrategyBase::Stages::RequestVerifyUpdate;
    // EV_EH_SET_SM_STATE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_STATE_TRANSITION_FAILED, _))
        .WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*g_mockCLogger, trace(_, CLogger::LogLevel::Debug, ::testing::HasSubstr("debugString"))).Times(3);

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data"))).Times(1U);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "wrong"));
    // first
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(2);
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));
    // second
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));
}

TEST_F(CSotaStrategyVerifyUpdateTest, handleEventStateStartAgentInterfaces)
{
    sotaPrepare(false);
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::StartAgentInterfaces;
    // wrong event
    EXPECT_FALSE(m_sota->handleEvent(0U, "unchecked"));

    // EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, _))
        .WillRepeatedly(Return("debugString"));
    // first
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                     (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));
    // second
    m_sota->m_stage = smm::CSotaStrategyBase::Stages::StartAgentInterfaces;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_SUCCESS, _)).Times(1);
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS,
                                    (*m_state_machines)[1] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));

    m_sota->m_stage                    = smm::CSotaStrategyBase::Stages::StartAgentInterfaces;
    m_sota->m_stateMachineStageDone[0] = false;
    m_sota->m_stateMachineStageDone[1] = false;
    // EV_EH_SET_SM_SERVICE_INSTANCE_FAILED
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, _))
        .WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(1);
    EXPECT_TRUE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED,
                                    (*m_state_machines)[0] + FUNCTION_GROUP_STATE_ADD_DELIMITER + "unchecked"));

    // with invalid string
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, _))
        .WillRepeatedly(Return("debugString"));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_VERIFY_UPDATE_FAILURE, _)).Times(0);
    EXPECT_FALSE(m_sota->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, "invalid string"));
}

class CSotaStrategyStopUpdateSessionTest : public CSotaStrategyPrepareBaseTest
{
public:
    void sotaPrepare(bool f_stateOfMachines)
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        Vector<String> arg;
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
            .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
                machines = *m_state_machines;
                return true;
            }));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
        EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_INACTIVE, _)).Times(1);
        EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_STOP_UPDATE_SUCCESS, _)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
            .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                          std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
                stateMachine    = m_state_machine;
                transitionTable = m_transitionTable;
                return true;
            });
        EXPECT_CALL(*smm::g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
        String afterString{"AfterUpdateTrigger"};
        EXPECT_CALL(*smm::g_mockStateMachine, getAfterUpdateState()).WillRepeatedly(ReturnRef(afterString));
        EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, setNextState(afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, processControllerActionItems(_, _, afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, addRequest(_)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
        EXPECT_NO_THROW(m_sota->start(arg));
        ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
        m_sota->m_stateMachineStageDone[0] = f_stateOfMachines;
        m_sota->m_stateMachineStageDone[1] = f_stateOfMachines;
        if (f_stateOfMachines)
        {
            EXPECT_TRUE(m_sota->areAllStateMachinesDone());
        }
    }
    void SetUp() override
    {
        m_sota = std::make_unique<smm::CSotaStrategyStopUpdateSession>(*m_eh, m_ecucfg, *m_smmp);
    }
    void TearDown() override
    {
        m_sota.reset();
        StateManagementTest::TearDown();
    }
    std::unique_ptr<smm::CSotaStrategyStopUpdateSession> m_sota;
};

TEST_F(CSotaStrategyStopUpdateSessionTest, ConstructorDestructor_Success)
{
    EXPECT_NO_THROW(smm::CSotaStrategyStopUpdateSession(*m_eh, m_ecucfg, *m_smmp));
}

TEST_F(CSotaStrategyStopUpdateSessionTest, start_getStateMachines_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _)).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_PREPARE_ROLLBACK_FAILURE, _)).Times(1);
    EXPECT_NO_THROW(m_sota->start(arg));
}

TEST_F(CSotaStrategyStopUpdateSessionTest, start_getStateMachines_success)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>& arg) {
            machines = arg;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_UPDATE_SESSION_INACTIVE, _)).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_STOP_UPDATE_SUCCESS, _)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });
    EXPECT_CALL(*smm::g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachine, stopCurrentRequest()).Times(1);
    String afterString{"AfterUpdateTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getAfterUpdateState()).WillRepeatedly(ReturnRef(afterString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, processControllerActionItems(_, _, afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, addRequest(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    EXPECT_EQ(0U, m_sota->m_stateMachineStageDone.size());
}

TEST_F(CSotaStrategyStopUpdateSessionTest, handleEvent)
{
    sotaPrepare(false);
    EXPECT_TRUE(m_sota->handleEvent(0U, ""));
}

TEST_F(CSotaStrategyStopUpdateSessionTest, requestAfterUpdateFails)
{
    sotaPrepare(true);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
        .WillOnce(Return(false));
    EXPECT_NO_THROW(m_sota->requestAfterUpdate());
}

TEST_F(CSotaStrategyStopUpdateSessionTest, isStateMachineInAffectedListTrueFalse)
{
    m_sota->m_stateMachines.push_back("Agent_01");
    m_sota->m_stateMachines.push_back("Agent_02");

    EXPECT_TRUE(m_sota->isStateMachineInAffectedList("Agent_01"));
    EXPECT_FALSE(m_sota->isStateMachineInAffectedList("Agent_invalid"));
}



// -----------------------------------------------

class CSotaStrategyResetMachineTest : public CSotaStrategyPrepareBaseTest
{
public:
    void sotaPrepare(bool f_stateOfMachines)
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        Vector<String> arg;
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
            .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>&) {
                machines = *m_state_machines;
                return true;
            }));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillRepeatedly(ReturnRef(*m_controllername));
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
            .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                          std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
                stateMachine    = m_state_machine;
                transitionTable = m_transitionTable;
                return true;
            });
        EXPECT_CALL(*smm::g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
        String afterString{"ResetMachineTrigger"};
        EXPECT_CALL(*smm::g_mockStateMachine, getRestartState()).WillRepeatedly(ReturnRef(afterString));
        EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, setNextState(afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachineManagerProject, processControllerActionItems(_, _, afterString)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, addRequest(_)).Times(1);
        EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
        EXPECT_NO_THROW(m_sota->start(arg));
        ASSERT_EQ(2U, m_sota->m_stateMachineStageDone.size());
        m_sota->m_stateMachineStageDone[0] = f_stateOfMachines;
        m_sota->m_stateMachineStageDone[1] = f_stateOfMachines;
        if (f_stateOfMachines)
        {
            EXPECT_TRUE(m_sota->areAllStateMachinesDone());
        }
    }
    void SetUp() override
    {
        m_sota = std::make_unique<smm::CSotaStrategyResetMachine>(*m_eh, m_ecucfg, *m_smmp);
    }
    void TearDown() override
    {
        m_sota.reset();
        StateManagementTest::TearDown();
    }
    std::unique_ptr<smm::CSotaStrategyResetMachine> m_sota;
};

TEST_F(CSotaStrategyResetMachineTest, ConstructorDestructor_Success)
{
    EXPECT_NO_THROW(smm::CSotaStrategyResetMachine(*m_eh, m_ecucfg, *m_smmp));
}

TEST_F(CSotaStrategyResetMachineTest, start_getStateMachines_fails)
{
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _)).WillOnce(Return(false));
    // no event is sent in case of failed, as per AUTOSAR 21-11 specifications
    EXPECT_NO_THROW(m_sota->start(arg));
}

TEST_F(CSotaStrategyResetMachineTest, start_getStateMachines_success)
{
    EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    Vector<String> arg;
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachines(_, _))
        .WillOnce(Invoke([](Vector<String>& machines, const Vector<String>& arg) {
            machines = arg;
            return true;
        }));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillRepeatedly(ReturnRef(*m_controllername));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
        .WillOnce([&](std::shared_ptr<smm::CStateMachine>&    stateMachine,
                      std::shared_ptr<smm::CTransitionTable>& transitionTable, const String&) {
            stateMachine    = m_state_machine;
            transitionTable = m_transitionTable;
            return true;
        });
    EXPECT_CALL(*smm::g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(false));
    EXPECT_CALL(*smm::g_mockStateMachine, stopCurrentRequest()).Times(1);
    String afterString{"ResetMachineTrigger"};
    EXPECT_CALL(*smm::g_mockStateMachine, getRestartState()).WillRepeatedly(ReturnRef(afterString));
    EXPECT_CALL(*smm::g_mockStateMachine, setCurrentTrigger(afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, setNextState(afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, processControllerActionItems(_, _, afterString)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, addRequest(_)).Times(1);
    EXPECT_CALL(*smm::g_mockStateMachine, processRequests()).Times(1);
    EXPECT_TRUE(m_sota->start(arg));
    EXPECT_EQ(0U, m_sota->m_stateMachineStageDone.size());
}

TEST_F(CSotaStrategyResetMachineTest, handleEvent)
{
    sotaPrepare(false);
    EXPECT_TRUE(m_sota->handleEvent(0U, ""));
}

TEST_F(CSotaStrategyResetMachineTest, requestRestartStateFails)
{
    sotaPrepare(true);
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getControllerName()).WillOnce(ReturnRef(*m_controllername));
    EXPECT_CALL(*smm::g_mockStateMachineManagerProject, getStateMachine(_, _, *m_controllername))
        .WillOnce(Return(false));
    EXPECT_NO_THROW(m_sota->requestRestartState());
}

TEST_F(CSotaStrategyResetMachineTest, isStateMachineInAffectedListTrueFalse)
{
    m_sota->m_stateMachines.push_back("Controller");

    EXPECT_TRUE(m_sota->isStateMachineInAffectedList("Controller"));
    EXPECT_FALSE(m_sota->isStateMachineInAffectedList("Agent_01"));
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
