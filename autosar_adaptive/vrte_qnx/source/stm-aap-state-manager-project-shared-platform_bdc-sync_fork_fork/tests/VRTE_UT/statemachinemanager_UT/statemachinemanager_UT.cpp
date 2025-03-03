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
/// @file      tests/VRTE_UT/statemachinemanager_UT/statemachinemanager_UT.cpp
/// @brief     Unit test for StateMachineManagerProject
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================
/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the StateMachineManagerProject class.</ts_dd>

#include "ara/core/mock_abort.hpp"
#include "ara/exec/mock_istateclient.hpp"
#include "bosch/vrte/stm/ecucfg/mock_configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/mock_nmconfig.hpp"
#include "bosch/vrte/stm/eh/mock_ceventhandler.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/smm/mock_sotastrategies.hpp"
#include "bosch/vrte/stm/smm/mock_statemachine.h"
#include "bosch/vrte/stm/smm/mock_statemachinemanager.h"
#include "bosch/vrte/stm/smm/mock_transitiontable.h"

#define protected public
#define private public
#include "bosch/vrte/stm/smm/statemachinemanagerproject.cpp"
#undef protected
#undef private

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

#include <ara/core/vector.h>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;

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

class StateMachineManagerProjectTest : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
        m_eh = std::make_shared<eh::CEventHandler>(m_eventNames);
        ecucfg::StateMachineInfo stateMachineInfo{};
        m_cnn_config   = std::make_shared<ecucfg::CNMConfig>();
        m_stateMachine = std::make_shared<CStateMachine>(*m_eh, stateMachineInfo, m_cnn_config);
        Vector<bosch::vrte::stm::ecucfg::TransitionRequestTableItems> transitionTableItems{};
        m_transitionTable = std::make_shared<CTransitionTable>(*m_eh, "transitions", transitionTableItems);
    }
    static void TearDownTestCase()
    {
        m_stateMachine.reset();
        m_transitionTable.reset();
        m_eh.reset();
        m_cnn_config.reset();
        StateManagementTest::TearDownTestCase();
    }
    void SetUp() override
    {
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(AnyNumber());
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStmConfigParameter(_, _, _, _))
            .WillRepeatedly(Return(true));
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillRepeatedly(Return(nullptr));
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStateMachineActionItemList()).Times(AnyNumber());
        EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _)).Times(AnyNumber());
    }
    void TearDown() override
    {
        m_stateMachineManagerInstance.reset();
        StateManagementTest::TearDown();
    }

    ecucfg::TransitionRequestTableItems
    CreateTransitionRequest(const String f_trigger, const String f_currentState, const String f_nextState)
    {
        ecucfg::TransitionRequestTableItems resultObj;
        resultObj.m_stmTriggerEventName = f_trigger;
        resultObj.m_assumedCurrentState = f_currentState;
        resultObj.m_nextState           = f_nextState;
        return resultObj;
    }

    ecucfg::StateMachineInfo CreateStateMachine(const String                                 f_name,
                                                Vector<ecucfg::TransitionRequestTableItems>& f_lookupTable,
                                                const String                                 f_initial,
                                                const String                                 f_final,
                                                const String                                 f_continueUpdate,
                                                const String                                 f_functionality)
    {

        ecucfg::StateMachineInfo resultObj;
        resultObj.m_stateMachineName                  = f_name;
        resultObj.m_lookUpTable                       = f_lookupTable;
        resultObj.m_stmStateMachineInitialMode        = f_initial;
        resultObj.m_stmStateMachineFinalMode          = f_final;
        resultObj.m_stmStateMachineFunctionality_Type = f_functionality;
        resultObj.m_stmStateMachineContinueUpdate     = f_continueUpdate;
        return resultObj;
    }
    void setupStateMachineManager()
    {
        except_call_getStateMachineInfoList();
        Set<String> fgList = {"MachineFG"};
        EXPECT_CALL(*smm::g_mockStateMachine, setStateMachineFGList(_));
        EXPECT_CALL(*smm::g_mockTransitionTable, getFGListFromActionItems(_)).WillOnce(Return(fgList));

        EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
        m_stateMachineManagerInstance =
            std::make_shared<CStateMachineManagerProject>(*m_eh, m_ecucfg, m_persistancyHander, m_subSysName);
        m_stateMachineManagerInstance->m_controllerName = "Controller";
    }
    void setupStateMachineManager_with_agent()
    {
        except_call_getStateMachineInfoList_with_agent();
        Set<String> fgList = {"MachineFG"};
        EXPECT_CALL(*smm::g_mockStateMachine, setStateMachineFGList(_)).Times(2);
        EXPECT_CALL(*smm::g_mockTransitionTable, getFGListFromActionItems(_)).WillRepeatedly(Return(fgList));

        EXPECT_CALL(*g_mockStateMachine, getType()).WillRepeatedly(Return(EStateMachineType::agent));
        m_stateMachineManagerInstance =
            std::make_shared<CStateMachineManagerProject>(*m_eh, m_ecucfg, m_persistancyHander, m_subSysName);
        m_stateMachineManagerInstance->m_controllerName = "Controller";
    }
    void except_call_getStateMachineInfoList()
    {
        auto lookupTableObj1 = CreateTransitionRequest("1000", "S_Basic", "S_Full");
        auto lookupTableObj2 = CreateTransitionRequest("1001", "S_Full", "S_Off");
        Vector<ecucfg::TransitionRequestTableItems> lookupTable;
        lookupTable.push_back(lookupTableObj1);
        lookupTable.push_back(lookupTableObj2);

        auto stateMachineObj =
            CreateStateMachine("Controller", lookupTable, "S_Basic", "S_Off", "S_ContinueUpdate", "Controller");

        Vector<ecucfg::StateMachineInfo> resultVector = {stateMachineObj};
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStateMachineInfoList())
            .Times(1)
            .WillOnce(Return(resultVector));
    }
    void except_call_getStateMachineInfoList_with_agent()
    {
        auto lookupTableObj1 = CreateTransitionRequest("1000", "S_Basic", "S_Full");
        auto lookupTableObj2 = CreateTransitionRequest("1001", "S_Full", "S_Off");
        Vector<ecucfg::TransitionRequestTableItems> lookupTable;
        lookupTable.push_back(lookupTableObj1);
        lookupTable.push_back(lookupTableObj2);

        auto stateMachineObj1 =
            CreateStateMachine("Controller", lookupTable, "S_Basic", "S_Off", "S_ContinueUpdate", "Controller");
        auto stateMachineObj2 =
            CreateStateMachine("Agent_01", lookupTable, "S_Basic", "S_Off", "S_ContinueUpdate", "Agent");

        Vector<ecucfg::StateMachineInfo> resultVector = {stateMachineObj1, stateMachineObj2};
        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStateMachineInfoList())
            .Times(1)
            .WillOnce(Return(resultVector));
    }
    void do_initFgMap()
    {
        ecucfg::StateMachineActionItemList obj1, obj2, obj3, obj4;
        obj1.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/Off", "DefaultFG/Off", "UpdateFG"};
        obj1.m_affectedState                  = "Controller/S_Basic";
        obj1.m_actionListName                 = "actionItemList1";
        obj2.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
        obj2.m_affectedState                  = "Controller/S_Full";
        obj2.m_actionListName                 = "actionItemList2";
        obj3.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
        obj3.m_affectedState                  = "Wrong";
        obj3.m_actionListName                 = "actionItemList2";
        obj4.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
        obj4.m_affectedState                  = "Controller/S_ContinueUpdate";
        obj4.m_actionListName                 = "actionItemList4";
        Vector<ecucfg::StateMachineActionItemList> resultVector = {obj1, obj2, obj3, obj4};

        EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getStateMachineActionItemList())
            .WillOnce(Return(resultVector));
        EXPECT_NO_THROW(m_stateMachineManagerInstance->initFgMap());
    }

protected:
    static std::shared_ptr<CStateMachine>         m_stateMachine;
    static std::shared_ptr<CTransitionTable>      m_transitionTable;
    std::shared_ptr<CStateMachineManagerProject>  m_stateMachineManagerInstance;
    static std::map<uint64_t, const std::string>  m_eventMap;
    static bosch::vrte::stm::eh::CEventNames      m_eventNames;
    static std::shared_ptr<eh::CEventHandler>     m_eh;
    static std::shared_ptr<ecucfg::CNMConfig>     m_cnn_config;
    ecucfg::CConfigManagerProject                 m_ecucfg;
    persistency::CIPersistencyHandlerMockDelegate m_persistancyHander;
    String                                        m_subSysName = "SMM";
};

std::map<uint64_t, const std::string> StateMachineManagerProjectTest::m_eventMap;
eh::CEventNames                       StateMachineManagerProjectTest::m_eventNames(m_eventMap);

std::shared_ptr<eh::CEventHandler> StateMachineManagerProjectTest::m_eh{};
std::shared_ptr<CStateMachine>     StateMachineManagerProjectTest::m_stateMachine{};
std::shared_ptr<CTransitionTable>  StateMachineManagerProjectTest::m_transitionTable;
std::shared_ptr<ecucfg::CNMConfig> StateMachineManagerProjectTest::m_cnn_config;

TEST_F(StateMachineManagerProjectTest, stateMachineManagerInitControllerType)
{
    except_call_getStateMachineInfoList();
    EXPECT_CALL(*smm::g_mockStateMachine, setStateMachineFGList(_));
    Set<String> fgList = {"MachineFG"};
    EXPECT_CALL(*smm::g_mockTransitionTable, getFGListFromActionItems(_)).WillOnce(Return(fgList));

    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::controller));
    m_stateMachineManagerInstance =
        std::make_shared<CStateMachineManagerProject>(*m_eh, m_ecucfg, m_persistancyHander, m_subSysName);
}

TEST_F(StateMachineManagerProjectTest, runStartupControllerInitMode_noErrors)
{
    setupStateMachineManager();
    EXPECT_CALL(*mockMockCStateMachineManagerPtr, run()).Times(1);

    // persistency works, and update session is false -> normal startup
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE, _)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->run());
}

TEST_F(StateMachineManagerProjectTest, runStartupControllerInitMode_withErrors)
{
    setupStateMachineManager();
    EXPECT_CALL(*mockMockCStateMachineManagerPtr, run()).Times(2);

    // persistency works, but retrieving update session is false -> normal startup
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(false)));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE, _)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->run());

    // persistency does not work -> normal startup
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(false));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE, _)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->run());
}

TEST_F(StateMachineManagerProjectTest, getStateMachinesWithTransitionTable)
{
    std::shared_ptr<CStateMachine>    machines{nullptr};
    std::shared_ptr<CTransitionTable> transitionTable{nullptr};
    setupStateMachineManager();
    // bad arguments
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "wrong"));
    // good arguments
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
    EXPECT_TRUE(machines);
    EXPECT_TRUE(transitionTable);
    // good arguments, but "transitionTable" is missing
    EXPECT_NO_THROW(m_stateMachineManagerInstance->m_stateMachines["Controller"].second.reset());
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
    // good arguments, but "machines" is missing
    EXPECT_NO_THROW(m_stateMachineManagerInstance->m_stateMachines["Controller"].first.reset());
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
}

TEST_F(StateMachineManagerProjectTest, initStateMachinesSecondTime)
{
    setupStateMachineManager();
    except_call_getStateMachineInfoList();
    EXPECT_NO_THROW(m_stateMachineManagerInstance->initStateMachines());
}

TEST_F(StateMachineManagerProjectTest, initFgMap)
{
    setupStateMachineManager();
    do_initFgMap();
    EXPECT_EQ(3U, m_stateMachineManagerInstance->m_fg2stateMachine.size());
}

TEST_F(StateMachineManagerProjectTest, setSmStateInitState_getStateMachineFails)
{
    setupStateMachineManager();

    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, _)).Times(1);
    // call without state machine, "getStateMachine" will fail
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("", ecucfg::INIT));
}

TEST_F(StateMachineManagerProjectTest, setSmStateInitStateButVerifyTriggerFails)
{
    setupStateMachineManager();
    String initState{"init_state"};
    String currentState{"current_state"};
    EXPECT_CALL(*g_mockStateMachine, getInitState()).WillOnce(ReturnRef(initState));
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String(ecucfg::INIT), initState))
        .WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", ecucfg::INIT));
}

TEST_F(StateMachineManagerProjectTest, setSmStateContinueUpdateNextState)
{
    setupStateMachineManager();
    String continueUpdateState{"continue_with_update"};
    String currentState{"current_state"};
    String controllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getContinueUpdate()).WillOnce(ReturnRef(continueUpdateState));
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_CALL(*g_mockTransitionTable,
                verifyTrigger(currentState, String(ecucfg::CONTINUEUPDATE), continueUpdateState))
        .WillOnce(Return(true));

    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::controller));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(controllerName));

    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", ecucfg::CONTINUEUPDATE));
}

TEST_F(StateMachineManagerProjectTest, setSmStateShutdownState)
{
    setupStateMachineManager();
    String currentState{"current_state"};
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String("MachineFG/Shutdown"), _))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::controller));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_UPDATE_IN_PROGRESS, String("Controller;MachineFG/Shutdown")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", "MachineFG/Shutdown"));
}

TEST_F(StateMachineManagerProjectTest, setSmStateErrorRecoveryOngoing)
{
    setupStateMachineManager();
    String currentState{"current_state"};
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String("MachineFG/Shutdown"), _))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, isErrorRecoveryOngoing()).WillOnce(Return(true));
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_STATE_RECOVERY_TRANSITION_ONGOING, String("Controller;MachineFG/Shutdown")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", "MachineFG/Shutdown"));
}

TEST_F(StateMachineManagerProjectTest, setSmStateRequestsIsNotEmptyController)
{
    setupStateMachineManager();
    String currentState{"current_state"};
    String ControllerName{"Controller"};
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String("MachineFG/Shutdown"), _))
        .WillOnce(Invoke([](const String&, const String&, String& next_state) {
            next_state = "next";
            return true;
        }));
    EXPECT_CALL(*g_mockStateMachine, getType())
        .WillOnce(Return(EStateMachineType::agent))
        .WillOnce(Return(EStateMachineType::controller));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, isErrorRecoveryOngoing()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, setCurrentTrigger(String("MachineFG/Shutdown"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setNextState(String("next"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{ecucfg::SYNC, RequestType::kSyncPoint})).Times(1);
    EXPECT_CALL(*g_mockStateMachine,
                addRequest(RequestAndStatePair{"MachineFG;Shutdown", RequestType::kFunctionGroupStateChange}))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, _)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", "MachineFG/Shutdown"));
}

TEST_F(StateMachineManagerProjectTest, setSmStateRequestsIsEmptyAgent)
{
    setupStateMachineManager();
    String currentState{"current_state"};
    String ControllerName{"Controller"};
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String("MachineFG/Shutdown"), _))
        .WillOnce(Invoke([](const String&, const String&, String& next_state) {
            next_state = "next";
            return true;
        }));
    EXPECT_CALL(*g_mockStateMachine, getType())
        .WillOnce(Return(EStateMachineType::agent))
        .WillOnce(Return(EStateMachineType::agent));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, isErrorRecoveryOngoing()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, stopCurrentRequest()).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setCurrentTrigger(String("MachineFG/Shutdown"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setNextState(String("next"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{ecucfg::SYNC, RequestType::kSyncPoint})).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->setSmState("Controller", "MachineFG/Shutdown"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsAddSyncpoint)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _)).WillOnce(Return(Vector<String>{ecucfg::SYNC}));
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{ecucfg::SYNC, RequestType::kSyncPoint})).Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsSlitFails)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"wrong"}))
        .WillOnce(Return(Vector<String>{"///"}));
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsMACHINEFG)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{String(ecucfg::MACHINEFG) + "/check"}));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT, _)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{String(ecucfg::MACHINEFG) + ";check",
                                                                    RequestType::kFunctionGroupStateChange}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsSLEEP)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{String(ecucfg::SLEEP) + "/check"}));
    EXPECT_CALL(*g_mockStateMachine,
                addRequest(RequestAndStatePair{String(ecucfg::SLEEP) + ";check", RequestType::kSleep}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsHandleDirectly)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"directly/check", "directly/first/second"}));
    EXPECT_CALL(*g_mockStateMachine,
                addRequest(RequestAndStatePair{String("directly;check"), RequestType::kFunctionGroupStateChange}))
        .Times(1);
    EXPECT_CALL(*g_mockStateMachine,
                addRequest(RequestAndStatePair{String("directly;first"), RequestType::kFunctionGroupStateChange}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsHandleStartStop)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillRepeatedly(Return(
            Vector<String>{String("Controller/") + ecucfg::START, String("Controller/") + ecucfg::STOP + "/next"}));
    String ControllerName{"Controller"};
    String FinalState{"Final"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, setCurrentState(_)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, getFinalState()).WillRepeatedly(ReturnRef(FinalState));
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillRepeatedly(Return(true));
    EXPECT_CALL(*g_mockStateMachine, setRunning(false)).Times(1);
    EXPECT_CALL(*g_mockStateMachine,
                addRequest(RequestAndStatePair{String("Controller;stop"), RequestType::kAgentRequestChange}))
        .Times(1);
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"Controller/start", "Controller/stop/next"}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsHandleWrongAgent)
{
    setupStateMachineManager();
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillRepeatedly(Return(Vector<String>{String("Controller/wrong")}));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Unknown agent command: "))).Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItems(m_stateMachine, m_transitionTable, "nextState"));
}

// test disabled.Tt will fail, because "GetTransitionTableFromStateMachineName" returns nullptr htat is not checked

TEST_F(StateMachineManagerProjectTest, DISABLED_processControllerActionItemsGetTransitionTableFromStateMachineNameFails)
{
    setupStateMachineManager();
    String WrongName{"Wrong"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(WrongName));
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second"};
    String initState{"init_state"};
    EXPECT_CALL(*g_mockStateMachine, getInitState()).WillOnce(ReturnRef(initState));
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStartIsRunningNothingToDo)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second"};
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("already running, nothing to do!"))).Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStartIsRunningInCorrectState)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second", "current_state"};
    String currentState{"current_state"};
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStartIsRunningOtherCorrectState)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second", "next_state"};
    String currentState{"current_state"};
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillRepeatedly(ReturnRef(currentState));
    EXPECT_CALL(*g_mockStateMachine, setCurrentState(_)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, String("next_state")))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStartIsNotRunningInitialState)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, setCurrentState(_)).Times(1);
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second"};
    String initState{"init_state"};
    EXPECT_CALL(*g_mockStateMachine, getInitState()).WillRepeatedly(ReturnRef(initState));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, initState))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStartIsNotRunningOtherState)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, setCurrentState(_)).Times(1);
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second", "next_state"};
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, String("next_state")))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SM_STATE_NOTIFICATION, _)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}))
        .Times(1);
    EXPECT_NO_THROW(
        m_stateMachineManagerInstance->processControllerActionItemsForStart(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStopIsRunning)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(true));
    String ControllerName{"Controller"};
    String FinalState{"Final"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, setCurrentState(_)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, getFinalState()).WillRepeatedly(ReturnRef(FinalState));
    EXPECT_CALL(*g_mockStateMachine, setRunning(false)).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, String("Final")))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second"};
    EXPECT_CALL(*g_mockStateMachine, addRequest(RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->processControllerActionItemsForStop(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, processControllerActionItemsForStopIsNotRunning)
{
    setupStateMachineManager();
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockStateMachine, isRunning()).WillOnce(Return(false));
    m_stateMachineManagerInstance->m_actionItemSplit = {"first", "second"};
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("first is not running, nothing to do!"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->processControllerActionItemsForStop(m_stateMachine, m_stateMachine));
}

TEST_F(StateMachineManagerProjectTest, selectStartupMode_withOngoingUpdateSession)
{
    setupStateMachineManager();
    String continueUpdateState{"continue_state"};
    String currentState{"current_state"};
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
        .WillOnce(DoAll(SetArgReferee<1>("true"), Return(true)));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_SMM_CONTINUE_UPDATE, String(""))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, getContinueUpdate()).WillOnce(ReturnRef(continueUpdateState));
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));

    // forcing a negative response from verifyTrigger in order to stop testing the rest of the code, since this is
    // already tested in StateMachineManagerProjectTest::setSmStateContinueUpdateNextState
    EXPECT_CALL(*g_mockTransitionTable,
                verifyTrigger(currentState, String(ecucfg::CONTINUEUPDATE), continueUpdateState))
        .WillOnce(Return(false));

    EXPECT_NO_THROW(m_stateMachineManagerInstance->selectStartupMode());
    EXPECT_TRUE(m_stateMachineManagerInstance->m_updateActive);
}

TEST_F(StateMachineManagerProjectTest, getStateMachineContainingRequestFoundNothing)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{RequestAndStatePair{"first", RequestType::kAgentRequestChange},
                                         RequestAndStatePair{"second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->getStateMachineContainingRequest("wrong"));
}

TEST_F(StateMachineManagerProjectTest, getStateMachineContainingRequestFoundSoneting)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{RequestAndStatePair{"first", RequestType::kAgentRequestChange},
                                         RequestAndStatePair{"second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NE(nullptr, m_stateMachineManagerInstance->getStateMachineContainingRequest("second"));
}

TEST_F(StateMachineManagerProjectTest, getImpactedStateMachineFailed)
{
    setupStateMachineManager();
    Set<String> fglist{"nothing"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->getImpactedStateMachine("wrong"));
}

TEST_F(StateMachineManagerProjectTest, getImpactedStateMachineSuccess)
{
    setupStateMachineManager();
    Set<String> fglist{"fg1"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    EXPECT_NE(nullptr, m_stateMachineManagerInstance->getImpactedStateMachine("fg1"));
}

TEST_F(StateMachineManagerProjectTest, getTransitionTableFromStateMachineNameFailed)
{
    setupStateMachineManager();
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->getTransitionTableFromStateMachineName("wrong"));
}

TEST_F(StateMachineManagerProjectTest, getTransitionTableFromStateMachineNameSuccess)
{
    setupStateMachineManager();
    EXPECT_NE(nullptr, m_stateMachineManagerInstance->getTransitionTableFromStateMachineName("Controller"));
}

TEST_F(StateMachineManagerProjectTest, handleEventInvalidEvent)
{
    setupStateMachineManager();
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(0U, ""));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_TRIGGER_INITIAL_CONTROLLER_STATE)
{
    setupStateMachineManager();

    String initState{"init_state"};
    String currentState{"current_state"};
    EXPECT_CALL(*g_mockStateMachine, getInitState()).WillOnce(ReturnRef(initState));
    EXPECT_CALL(*g_mockStateMachine, getCurrentState()).WillOnce(ReturnRef(currentState));

    EXPECT_CALL(*g_mockTransitionTable, verifyTrigger(currentState, String(ecucfg::INIT), initState))
        .WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, setRunning(true)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_TRIGGER_INITIAL_CONTROLLER_STATE, "fg"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_SET_SM_STATE)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("first;second")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_SET_SM_STATE, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_FGM_SET_FG_STATE_SUCCESS)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_NM_SET_NMH_STATE_SUCCESS)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_NM_SET_NMH_STATE_SUCCESS, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_SLEEP_SUCCESS)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_SLEEP_SUCCESS, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, String("first;second")))
        .Times(1);
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_FGM_SET_FG_STATE_INVALID)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_FGM_SET_FG_STATE_FAIL)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_NM_SET_NMH_STATE_FAILED)
{
    setupStateMachineManager();
    Vector<RequestAndStatePair> requests{};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_NM_SET_NMH_STATE_FAILED, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_NOTIFY_UPDATE_SESSION_GRANTED)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK, _)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_NOTIFY_UPDATE_SESSION_GRANTED, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_PREPARE_UPDATE)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_PREPARE_UPDATE, String("first;second")))
        .Times(AnyNumber());
    EXPECT_CALL(*g_mockCSotaStrategyPrepareUpdate, start(Vector<String>{"first;second"}))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockCSotaStrategyPrepareUpdate, handleEvent(EV_EH_PREPARE_UPDATE, String("first;second")))
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_EQ(&(m_stateMachineManagerInstance->m_sotaStepPrepareUpdate),
              m_stateMachineManagerInstance->m_activeSotaStep);
    // should fail, but the last sota step will be executed
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("A PrepareUpdate is already active!"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
    // start fails
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);

    Vector<String> sotasm{"Controller;MachineFG"};
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachines(sotasm, Vector<String>{}));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachines(sotasm, Vector<String>{"first;second"}));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_PREPARE_ROLLBACK)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_PREPARE_ROLLBACK, String("first;second")))
        .Times(AnyNumber());
    EXPECT_CALL(*g_mockCSotaStrategyPrepareRollback, start(Vector<String>{"first;second"}))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*g_mockCSotaStrategyPrepareRollback, handleEvent(EV_EH_PREPARE_ROLLBACK, String("first;second")))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_ROLLBACK, "first;second"));
    EXPECT_EQ(&(m_stateMachineManagerInstance->m_sotaStepPrepareRollback),
              m_stateMachineManagerInstance->m_activeSotaStep);
    // should fail, but the last sota step will be executed
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("A PrepareRollback is already active!"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_ROLLBACK, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
    // start fails
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_ROLLBACK, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_VERIFY_UPDATE)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_VERIFY_UPDATE, String("first;second")))
        .Times(AnyNumber());
    EXPECT_CALL(*g_mockCSotaStrategyVerifyUpdate, start(Vector<String>{"first;second"}))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*g_mockCSotaStrategyVerifyUpdate, handleEvent(EV_EH_VERIFY_UPDATE, String("first;second")))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_VERIFY_UPDATE, "first;second"));
    EXPECT_EQ(&(m_stateMachineManagerInstance->m_sotaStepVerifyUpdate),
              m_stateMachineManagerInstance->m_activeSotaStep);
    // should fail, but the last sota step will be executed
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("A VerifyUpdate is already active!"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_VERIFY_UPDATE, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
    // start fails
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_VERIFY_UPDATE, "first;second"));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_STOP_UPDATE)
{
    setupStateMachineManager();
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_STOP_UPDATE, String("first;second"))).Times(1);
    EXPECT_CALL(*g_mockCSotaStrategyStopUpdateSession, start(Vector<String>{})).WillOnce(Return(false));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_STOP_UPDATE, "first;second"));
    EXPECT_FALSE(m_stateMachineManagerInstance->m_updateActive);
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_RESET_MACHINE)
{
    setupStateMachineManager();
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_RESET_MACHINE, String(""))).Times(3);
    EXPECT_CALL(*g_mockCSotaStrategyResetMachine, start(Vector<String>{}))
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    // start() will return false
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_RESET_MACHINE, ""));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);

    // start() will return true, since m_sotaStepResetMachine is set
    EXPECT_CALL(*g_mockCSotaStrategyResetMachine, handleEvent(EV_EH_RESET_MACHINE, String(""))).WillOnce(Return(false));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_RESET_MACHINE, ""));
    EXPECT_EQ(&(m_stateMachineManagerInstance->m_sotaStepResetMachine),
              m_stateMachineManagerInstance->m_activeSotaStep);
    EXPECT_EQ("Controller", m_stateMachineManagerInstance->m_inSotaStateMachines[0]);

    // start() will return true, since already in m_sotaStepResetMachine, then error log and forcing m_activeSotaStep
    // back to nullptr
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("A ResetMachine is already active!"))).Times(1);
    EXPECT_CALL(*g_mockCSotaStrategyResetMachine, handleEvent(EV_EH_RESET_MACHINE, String(""))).WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_RESET_MACHINE, ""));
    EXPECT_EQ(nullptr, m_stateMachineManagerInstance->m_activeSotaStep);
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_UPDATE_TIMEOUT)
{
    setupStateMachineManager();
    m_stateMachineManagerInstance->m_updateActive = true;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_UPDATE_TIMEOUT, String("first;second"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_UPDATE_TIMEOUT, "first;second"));
    EXPECT_FALSE(m_stateMachineManagerInstance->m_updateActive);
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_TIMEOUT_ELAPSED_RECOVERY)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Starting internal recovery"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_TIMEOUT_ELAPSED_RECOVERY, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_EH_SET_SM_EXEC_ERROR_EVENT)
{
    setupStateMachineManager();
    Set<String> fglist{"nothing"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("first:second"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_NM_NOTIFY_NMH_STATE)
{
    setupStateMachineManager();
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_NM_NOTIFY_NMH_STATE, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_SH_ALIVE_TOKEN)
{
    setupStateMachineManager();
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, String("SMM"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_SH_ALIVE_TOKEN, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventEV_SH_ALIVE_TOKENSendAliveTokenSetOnFalse)
{
    setupStateMachineManager();
    m_stateMachineManagerInstance->m_sendAliveTokenResponse = false;
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, String("SMM"))).Times(0);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_SH_ALIVE_TOKEN, "first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventFGFail)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventFGFail("wrong"));

    Vector<RequestAndStatePair> requests1{};
    Vector<RequestAndStatePair> requests2{RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillOnce(ReturnRef(requests1)).WillOnce(ReturnRef(requests2));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No state machine was found for"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventFGFail("first;second"));

    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), false)).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventFGFail("first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSkeletonSuccessfulOffer_isRequestsEmpty)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("wrong"));

    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;second"));

    m_stateMachineManagerInstance->m_controllerName = "BadValue";
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No controller state machine was found for "))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSkeletonSuccessfulOffer_Not_IsRequestsEmpty)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillRepeatedly(Return(false));

    EXPECT_CALL(*g_mockStateMachine, isSyncWaiting())
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, isSleepWaiting()).WillOnce(Return(false)).WillOnce(Return(true));

    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), true)).Times(AnyNumber());
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;stop"), true)).Times(1);

    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("first;stop"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSkeletonSuccessfulOffer_Agent)
{
    setupStateMachineManager_with_agent();

    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillRepeatedly(Return(false));

    // Expectation for controller machine handling
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("Agent_01;second"), true)).Times(2);
    EXPECT_CALL(*g_mockStateMachine, isSyncWaiting())
        .WillOnce(Return(false))  // First for controller
        .WillOnce(Return(false))  // Then for agent
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, isSleepWaiting())
        .WillOnce(Return(false))  // First for controller
        .WillOnce(Return(false))  // Then for agent
        .WillOnce(Return(true));

    // Expect processRequests to be called for both controller and agent
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(2);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("Agent_01;second"));

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(2);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventStateMachineService("Agent_01;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSuccess_isRequestsEmpty)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("wrong"));

    Vector<RequestAndStatePair> requests1{};
    Vector<RequestAndStatePair> requests2{RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillOnce(ReturnRef(requests1)).WillOnce(ReturnRef(requests2));

    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No state machine was found for"))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));

    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillOnce(Return(true));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSuccess_Not_IsRequestsEmpty)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty()).WillRepeatedly(Return(false));
    EXPECT_CALL(*g_mockStateMachine, isSyncWaiting())
        .WillOnce(Return(false))
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, isSleepWaiting()).WillOnce(Return(false)).WillOnce(Return(true));

    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), true)).Times(AnyNumber());

    Vector<RequestAndStatePair> requests{RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests())
        .WillOnce(ReturnRef(requests))
        .WillOnce(ReturnRef(requests))
        .WillOnce(ReturnRef(requests))
        .WillOnce(ReturnRef(requests));

    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("SYNC waiting or there are no other requests to process.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));

    EXPECT_CALL(*g_mockStateMachine, isSyncWaiting()).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, isSleepWaiting()).WillOnce(Return(false));

    Vector<RequestAndStatePair> requests2{
        RequestAndStatePair{String(ecucfg::SLEEP) + ";second", RequestType::kAgentRequestChange}};
    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillOnce(ReturnRef(requests2));
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String(ecucfg::SLEEP) + ";second", true)).Times(AnyNumber());
    EXPECT_CALL(*g_mockStateMachine, setSleep(false)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess(String(ecucfg::SLEEP) + ";second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSuccesst_RequestsGetsEmpty)
{
    setupStateMachineManager();
    // Initial request list
    Vector<RequestAndStatePair> requests{RequestAndStatePair{"first;second", RequestType::kAgentRequestChange}};
    String                      stateMachineName{"first"};

    EXPECT_CALL(*g_mockStateMachine, getRequests()).WillRepeatedly(ReturnRef(requests));
    EXPECT_CALL(*g_mockStateMachine, isRequestsEmpty())
        .WillOnce(Return(false))  // First check before handleRequestResponse
        .WillOnce(Return(true));  // Check after handleRequestResponse

    // Simulate request processing by clearing requests
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), true)).Times(1);

    EXPECT_CALL(*g_mockStateMachine, isSyncWaiting()).WillOnce(Return(true));
    EXPECT_CALL(*g_mockStateMachine, getName()).WillOnce(ReturnRef(stateMachineName));

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSuccess("first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventSetSMState)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSetSMState("wrong"));

    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("first;second")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventSetSMState("first;second"));
}

TEST_F(StateMachineManagerProjectTest, getStateMachines)
{
    setupStateMachineManager();
    Vector<String> stateMachines;
    // empty arg
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachines(stateMachines, Vector<String>{}));
    EXPECT_EQ(stateMachines.size(), 0U);

    // empty "m_fg2stateMachine"

    Vector<String> arg1{"MachineFG"};
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachines(stateMachines, arg1));

    do_initFgMap();

    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::controller));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Controller cannot be part of an update."))).Times(1);
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachines(stateMachines, arg1));

    Vector<String> arg2{"MachineFG", "MachineFG", "DefaultFG"};
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachines(stateMachines, arg2));

    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
    m_stateMachineManagerInstance->m_fg2stateMachine[String("DefaultFG")] = String("DefaultFG");
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachines(stateMachines, arg2));

    m_stateMachineManagerInstance->m_stateMachines.clear();
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachines(stateMachines, arg2));
}

TEST_F(StateMachineManagerProjectTest, reloadConfiguration)
{
    setupStateMachineManager();
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, reloadEcuCfg()).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_FALSE(m_stateMachineManagerInstance->reloadConfiguration());
    except_call_getStateMachineInfoList();
    EXPECT_TRUE(m_stateMachineManagerInstance->reloadConfiguration());
}

TEST_F(StateMachineManagerProjectTest, removeStateMachines)
{
    setupStateMachineManager();
    Vector<String> arg{"Controller", "wrong"};
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Could not remove state machine \"wrong\": does not exist.")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->removeStateMachines(arg));
}

TEST_F(StateMachineManagerProjectTest, getControllerName)
{
    setupStateMachineManager();
    EXPECT_EQ("Controller", m_stateMachineManagerInstance->getControllerName());
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorInvalidData)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(2);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("wrong")));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("wrong;wrong;wrong")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorNoStateMachine)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("No impacted StateMachine found for given FunctionGroup first")))
        .Times(1);
    Set<String> fglist{"nothing"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    EXPECT_CALL(*eh::mockCEventHandlerPtr, acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, String("first;second")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));

    EXPECT_FALSE(m_stateMachineManagerInstance->m_sendAliveTokenResponse);
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorInactivateSotaStepWithTransitionTableWithErrorNextState)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockTransitionTable, getErrorNextState(String("second"), _))
        .WillOnce(Invoke([](const String&, String& f_nextState) {
            f_nextState = "nextstate";
            return true;
        }));
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), false)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setErrorRecoveryOngoing(true)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setAffectedFG(String("first"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setCurrentTrigger(String("second"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setNextState(String("nextstate"))).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorInactivateSotaStepWithTransitionTableWithOutErrorNextState)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockTransitionTable, getErrorNextState(String("second"), _)).WillOnce(Return(false));
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), false)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setErrorRecoveryOngoing(true)).Times(1);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorInactivateSotaStepWithoutTransitionTable)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String wrongName{"wrong"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(wrongName));
    EXPECT_CALL(*g_mockStateMachine, handleRequestResponse(String("first;second"), false)).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setErrorRecoveryOngoing(true)).Times(1);
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Transition table is null."))).Times(1);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorActivateSotaStepPrepareUpdateForStateMachine)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCSotaStrategyBase, isStateMachineInAffectedList(_)).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("because it is currently in update"))).Times(1);

    m_stateMachineManagerInstance->m_activeSotaStep = &(m_stateMachineManagerInstance->m_sotaStepPrepareUpdate);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorActivateSotaStepPrepareUpdateStateMachineNotInUpdate)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCSotaStrategyBase, isStateMachineInAffectedList(_)).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("because it is currently in update"))).Times(0);

    m_stateMachineManagerInstance->m_activeSotaStep = &(m_stateMachineManagerInstance->m_sotaStepPrepareUpdate);

    m_stateMachineManagerInstance->handleEventExecError(String("first;second"));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorActivateSotaStepPrepareRollbackStateMachine)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCSotaStrategyBase, isStateMachineInAffectedList(_)).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("because it is currently in update"))).Times(1);

    m_stateMachineManagerInstance->m_activeSotaStep = &(m_stateMachineManagerInstance->m_sotaStepPrepareRollback);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventExecErrorActivateSotaStepVerifyUpdateStateMachine)
{
    setupStateMachineManager();
    Set<String> fglist{"first"};
    EXPECT_CALL(*g_mockStateMachine, getStateMachineFGList()).WillOnce(ReturnRef(fglist));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCSotaStrategyBase, isStateMachineInAffectedList(_)).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("because it is currently in update"))).Times(1);

    m_stateMachineManagerInstance->m_activeSotaStep = &(m_stateMachineManagerInstance->m_sotaStepVerifyUpdate);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventExecError(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest, handleEventNetworkChange)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field!"))).Times(2);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("wrong")));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("wrong;wrong;wrong")));

    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillRepeatedly(Return(m_cnn_config));
    EXPECT_CALL(*ecucfg::g_mockCNMConfig, getNetworkHandleByInstanceId(String("first")))
        .WillRepeatedly(Return("networkhandle"));
    Vector<String> statemachines{"machine1", "machine2"};
    EXPECT_CALL(*ecucfg::g_mockCNMConfig, getStateMachinesByNetworkHandle(String("networkhandle")))
        .WillRepeatedly(Return(statemachines));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("first;second")));
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("machine1;networkhandle/fullCom")))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("machine2;networkhandle/fullCom")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("first;") + ecucfg::KFULLCOM));
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("machine1;networkhandle/noCom")))
        .Times(1);
    EXPECT_CALL(*eh::mockCEventHandlerPtr,
                acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("machine2;networkhandle/noCom")))
        .Times(1);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("first;") + ecucfg::KNOCOM));
}

TEST_F(StateMachineManagerProjectTest, handleEventNetworkChangeDuringSota)
{
    setupStateMachineManager();

    // simulate an active update session
    EXPECT_CALL(*eh::mockCEventHandlerPtr, getEventInfo(EV_EH_PREPARE_UPDATE, String("first;second"))).Times(1);
    EXPECT_CALL(*g_mockCSotaStrategyPrepareUpdate, start(Vector<String>{"first;second"})).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCSotaStrategyPrepareUpdate, handleEvent(EV_EH_PREPARE_UPDATE, String("first;second")))
        .WillOnce(Return(false));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEvent(EV_EH_PREPARE_UPDATE, "first;second"));
    EXPECT_EQ(&(m_stateMachineManagerInstance->m_sotaStepPrepareUpdate),
              m_stateMachineManagerInstance->m_activeSotaStep);
    // Simulate network state changes
    EXPECT_CALL(*ecucfg::mockCConfigManagerProjectPtr, getNmConfig()).WillRepeatedly(Return(m_cnn_config));
    EXPECT_CALL(*ecucfg::g_mockCNMConfig, getNetworkHandleByInstanceId(String("Controller")))
        .WillRepeatedly(Return("networkhandle"));
    Vector<String> statemachines{"Controller"};
    EXPECT_CALL(*ecucfg::g_mockCNMConfig, getStateMachinesByNetworkHandle(String("networkhandle")))
        .WillRepeatedly(Return(statemachines));

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleEventNetworkChange(String("Controller;") + ecucfg::KFULLCOM));
}

TEST_F(StateMachineManagerProjectTest, IsShutdownOrRestartTrigger)
{
    setupStateMachineManager();
    Vector<String> statemachines1{"MachineFG/Shutdown", "wrong"};
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
    EXPECT_FALSE(m_stateMachineManagerInstance->IsShutdownOrRestartTrigger(m_stateMachine, statemachines1));

    EXPECT_CALL(*g_mockStateMachine, getType()).WillRepeatedly(Return(EStateMachineType::controller));

    EXPECT_TRUE(m_stateMachineManagerInstance->IsShutdownOrRestartTrigger(m_stateMachine, statemachines1));
    Vector<String> statemachines2{"wrong", "MachineFG/Restart"};
    EXPECT_TRUE(m_stateMachineManagerInstance->IsShutdownOrRestartTrigger(m_stateMachine, statemachines2));
    Vector<String> statemachines3{"wrong", "alsoWrong"};
    EXPECT_FALSE(m_stateMachineManagerInstance->IsShutdownOrRestartTrigger(m_stateMachine, statemachines3));
}

TEST_F(StateMachineManagerProjectTest, handleRecoveryForActionItemTimeoutInvalidData)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("Invalid data field: "))).Times(2);
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("wrong")));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("wrong;wrong;wrong")));
}

TEST_F(StateMachineManagerProjectTest, handleRecoveryForActionItemTimeoutNoStateMachine)
{
    setupStateMachineManager();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("State machine is null."))).Times(1);
    std::shared_ptr<CStateMachine>    machines{nullptr};
    std::shared_ptr<CTransitionTable> transitionTable{nullptr};
    // bad arguments
    EXPECT_FALSE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "first"));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("first;second")));
}

TEST_F(StateMachineManagerProjectTest,
       handleRecoveryForActionItemTimeoutInactivateSotaStepWithTransitionTableWithErrorNextState)
{
    setupStateMachineManager();
    std::shared_ptr<CStateMachine>    machines{nullptr};
    std::shared_ptr<CTransitionTable> transitionTable{nullptr};
    // good arguments
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
    EXPECT_TRUE(machines);
    EXPECT_TRUE(transitionTable);
    EXPECT_CALL(*g_mockStateMachine, setCurrentTrigger(String("ANY"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, setNextState(String("nextState"))).Times(1);
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemListTimeout(_, _))
        .WillOnce(Return(std::chrono::milliseconds(5U)));
    EXPECT_CALL(*g_mockStateMachine, setTimeoutValue(std::chrono::milliseconds(5U)));
    EXPECT_CALL(*smm::g_mockTransitionTable, getActionItemList(_, _))
        .WillOnce(Return(Vector<String>{"MachineFG/Shutdown"}));
    EXPECT_CALL(*g_mockStateMachine, enqueueActionItems(Vector<String>{"MachineFG/Shutdown"})).Times(1);
    EXPECT_CALL(*g_mockStateMachine, processRequests()).Times(1);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("Controller;nextState")));
}

TEST_F(StateMachineManagerProjectTest, handleRecoveryForActionItemTimeoutActivateSotaStep)
{
    setupStateMachineManager();
    std::shared_ptr<CStateMachine>    machines{nullptr};
    std::shared_ptr<CTransitionTable> transitionTable{nullptr};
    // good arguments
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("because update is currently active"))).Times(1);

    m_stateMachineManagerInstance->m_activeSotaStep = &(m_stateMachineManagerInstance->m_sotaStepPrepareUpdate);

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("Controller;second")));
}

TEST_F(StateMachineManagerProjectTest, handleRecoveryStateForPreviouslyFailedRecovery)
{
    setupStateMachineManager();
    std::shared_ptr<CStateMachine>    machines{nullptr};
    std::shared_ptr<CTransitionTable> transitionTable{nullptr};
    // good arguments
    EXPECT_TRUE(m_stateMachineManagerInstance->getStateMachine(machines, transitionTable, "Controller"));
    String ControllerName{"Controller"};
    EXPECT_CALL(*g_mockStateMachine, getName()).WillRepeatedly(ReturnRef(ControllerName));
    EXPECT_CALL(*g_mockCLogger, trace(_, _, HasSubstr("The internal recovery has failed"))).Times(1);
    EXPECT_CALL(*g_mockStateMachine, isInternalRecoveryStarted()).WillOnce(Return(true));

    EXPECT_NO_THROW(m_stateMachineManagerInstance->handleRecoveryForActionItemTimeout(String("Controller;second")));
}

TEST_F(StateMachineManagerProjectTest, updateSotaStateMachineList)
{
    setupStateMachineManager();
    do_initFgMap();

    Vector<String> sotaStateMachines;
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::controller));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->updateSotaStateMachineList("MachineFG"));

    Vector<String> arg1{"MachineFG", "MachineFG", "DefaultFG"};
    EXPECT_CALL(*g_mockStateMachine, getType()).WillOnce(Return(EStateMachineType::agent));
    EXPECT_NO_THROW(m_stateMachineManagerInstance->updateSotaStateMachineList("MachineFG"));
}

// "CStateMachineManagerProject::GetStateMachine" and "CStateMachineManagerProject::GetFunctionGroup" are fully tested
// by test for "initFGMap"

}  // namespace testing
}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
