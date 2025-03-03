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
/// @file      tests/VRTE_UT/statemachinemanager_transitiontable_UT/statemachinemanager_transitiontable_UT.cpp
/// @brief     Unit test for StateMachineManagerProject
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the TransitionTable class.</ts_dd>

#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#define protected public
#include "bosch/vrte/stm/smm/transitiontable.hpp"
#undef protected
#include "bosch/vrte/stm/stringutils.hpp"

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

#include <ara/core/vector.h>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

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

/// @defgroup TransitionTable_Test TransitionTable unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: TransitionTableTest
///     :id: TS_UNIT_TransitionTableTest
///     :tags: test_equi_class
///
///     Tests functions of transitiontable lke getItemActionsList, getFGListFromActionItems, getErrorNextState, isNetworkTrigger and verifyTrigger under different scenarios.
///
///     .. doxygengroup:: TransitionTable_Test_Cases
///         :project: stm-aap-state-manager-project-shared-platform
/// @endverbatim
class TransitionTableTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        ecucfg::TransitionRequestTableItems item1, item2, item3, item4;
        item1.m_stmTriggerEventName = "ev_Full";
        item1.m_assumedCurrentState = "S_Basic";
        item1.m_nextState           = "S_Full";
        item2.m_stmTriggerEventName = "ev_Basic";
        item2.m_assumedCurrentState = "S_Full";
        item2.m_nextState           = "S_Basic";
        item3.m_stmTriggerEventName = "9";
        item3.m_assumedCurrentState = "";
        item3.m_nextState           = "S_Basic";
        item4.m_stmTriggerEventName = "ANY";
        item4.m_assumedCurrentState = "";
        item4.m_nextState           = "S_Full";

        lookUpTable.push_back(item1);
        lookUpTable.push_back(item2);
        lookUpTable.push_back(item3);
        lookUpTable.push_back(item4);

        String stateMachineName = "Controller";

        transitionTablePtr =
            std::make_shared<bosch::vrte::stm::smm::CTransitionTable>(eh, stateMachineName, lookUpTable);
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
    }

protected:
    eh::CIEventHandlerMockDelegate                           eh;
    bosch::vrte::stm::ecucfg::CIConfigManagerMockDelegate    ecucfg;
    Vector<ecucfg::TransitionRequestTableItems>              lookUpTable = {};
    flatbuffers::FlatBufferBuilder                           m_flatBufBuilder;
    std::shared_ptr<bosch::vrte::stm::smm::CTransitionTable> transitionTablePtr;
};

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getItemActionsList**
/// 
/// Description: 
///       Get the action item list of statemachine
/// Expected Result:
///       Given a statemachine state, the corresponding action item list is found and retrieved
/// inside the configuration.
///
/// @endverbatim
TEST_F(TransitionTableTest, getItemActionsList)
{
    ecucfg::StateMachineActionItemList obj1, obj2;
    obj1.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/Off", "DefaultFG/Off", "UpdateFG/Off"};
    obj1.m_affectedState                  = "Controller/S_Basic";
    obj1.m_actionListName                 = "actionItemList1";
    obj2.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
    obj2.m_affectedState                  = "Controller/S_Full";
    obj2.m_actionListName                 = "actionItemList2";
    Vector<ecucfg::StateMachineActionItemList> resultVector = {obj1, obj2};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineActionItemList())
        .Times(3)
        .WillRepeatedly(Return(resultVector));

    Vector<String> expectedResult1 = {"MachineFG/Startup", "PlatformFG/Off", "DefaultFG/Off", "UpdateFG/Off"};
    Vector<String> expectedResult2 = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};

    auto result1 = transitionTablePtr->getActionItemList(ecucfg, "S_Basic");
    auto result2 = transitionTablePtr->getActionItemList(ecucfg, "S_Full");
    auto result3 = transitionTablePtr->getActionItemList(ecucfg, "invalid");

    EXPECT_EQ(result1, expectedResult1);
    EXPECT_EQ(result2, expectedResult2);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getFGListFromActionItems**
/// 
/// Description: 
///       Get the function group list through action items
/// Expected Result:
///       Calling the getFGListFromActionItems will retrieve the list of function groups of the
/// statemachine.
///
/// @endverbatim
TEST_F(TransitionTableTest, getFGListFromActionItems)
{
    ecucfg::StateMachineActionItemList obj1, obj2;
    obj1.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "Agent_01/start", "SYNC",         "Agent_01/stop",
                                             "DefaultFG/On",      "SYNC",           "DefaultFG/Off"};
    obj1.m_affectedState                  = "Controller/S_Basic";
    obj1.m_actionListName                 = "actionItemList1";
    Vector<ecucfg::StateMachineActionItemList> resultVector = {obj1};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineActionItemList()).WillOnce(Return(resultVector));
    auto result = transitionTablePtr->getFGListFromActionItems(ecucfg);
    EXPECT_EQ(result.size(), 2U);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getFGListFromActionItemsWrongStateMachineName**
/// 
/// Description: 
///       Fail getting the function group list through action items
/// Expected Result:
///       Calling the getFGListFromActionItems will fail retrieving the list of function groups of
/// the statemachine, because the given name does not match the configured one.
///
/// @endverbatim
TEST_F(TransitionTableTest, getFGListFromActionItemsWrongStateMachineName)
{
    ecucfg::StateMachineActionItemList obj1, obj2;
    obj1.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "Agent_01/start", "SYNC",         "Agent_01/stop",
                                             "DefaultFG/On",      "SYNC",           "DefaultFG/Off"};
    obj1.m_affectedState                  = "SM_0/S_Basic";
    obj1.m_actionListName                 = "actionItemList1";
    Vector<ecucfg::StateMachineActionItemList> resultVector = {obj1};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineActionItemList()).WillOnce(Return(resultVector));
    auto result = transitionTablePtr->getFGListFromActionItems(ecucfg);
    EXPECT_EQ(result.size(), 0U);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getErrorNextState**
/// 
/// Description: 
///       Get the next state for an error code
/// Expected Result:
///       Given an error code, the corresponding next state is retrieved from the lookup
/// table.
///
/// @endverbatim
TEST_F(TransitionTableTest, getErrorNextState)
{
    String trigger = "9";
    String nextState;
    auto   result = transitionTablePtr->getErrorNextState(trigger, nextState);
    EXPECT_EQ(result, true);
    EXPECT_EQ(nextState, "S_Basic");
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: getErrorNextStateAnyCase**
/// 
/// Description: 
///       Get the next state for an unconfigured error code
/// Expected Result:
///       Given an error code that is not present inside the error table, the corresponsing next
/// state (ANY) is retrieved from the lookup table.
///
/// @endverbatim
TEST_F(TransitionTableTest, getErrorNextStateAnyCase)
{
    String trigger = "52";
    String nextState;
    auto   result = transitionTablePtr->getErrorNextState(trigger, nextState);
    EXPECT_EQ(result, true);
    EXPECT_EQ(nextState, "S_Full");
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: verifyTrigger**
/// 
/// Description: 
///       Check trigger validity
/// Expected Result:
///       Given a current and next state and a trigger, the method returns true after finding the
/// corresponding pair inside the lookup table.
///
/// @endverbatim
TEST_F(TransitionTableTest, verifyTrigger)
{
    String nextState = "S_Full";

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);
    auto result = transitionTablePtr->verifyTrigger("S_Basic", "ev_Full", nextState);

    EXPECT_TRUE(result);
}

TEST_F(TransitionTableTest, verifyTriggerFailed)
{
    String nextState = "S_Full";

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(_, _)).Times(0);
    auto result = transitionTablePtr->verifyTrigger("S_Basic", "ev_Full/untested", nextState);

    EXPECT_FALSE(result);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: verifyTriggerInit**
/// 
/// Description: 
///       Check trigger validity
/// Expected Result:
///       Given the init trigger, the method returns true.
///
/// @endverbatim
TEST_F(TransitionTableTest, verifyTriggerInit)
{
    String nextState = "test";
    auto   result    = transitionTablePtr->verifyTrigger("S_Full", "init", nextState);

    EXPECT_EQ(result, true);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: verifyTriggerElseCases**
/// 
/// Description: 
///       Check trigger validity
/// Expected Result:
///       Given a current and next state and a trigger, the method returns false after failing to
/// find the corresponding pair inside the lookup table.
///
/// @endverbatim
TEST_F(TransitionTableTest, verifyTriggerElseCases)
{
    String nextState = "invalid";

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, String("Controller;invalid"))).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED, String("Controller;ev_Basic"))).Times(1);

    auto result1 = transitionTablePtr->verifyTrigger("S_Full", "invalid", nextState);
    auto result2 = transitionTablePtr->verifyTrigger("invalid", "ev_Basic", nextState);

    EXPECT_EQ(result1, false);
    EXPECT_EQ(result2, false);
}

/// @addtogroup TransitionTable_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: verifyIsNetworkTrigger**
/// 
/// Description: 
///       Check isNetworkTrigger method
/// Expected Result:
///       Expect to return proper boolean flag based on the input received
///
/// @endverbatim
TEST_F(TransitionTableTest, verifyIsNetworkTrigger)
{
    String trigger = "invalid";
    auto   result  = transitionTablePtr->isNetworkTrigger(trigger);
    EXPECT_EQ(result, false);
    trigger = "NM_NetworkHandle_PN1/fullCom";
    result  = transitionTablePtr->isNetworkTrigger(trigger);
    EXPECT_EQ(result, true);
}

TEST_F(TransitionTableTest, getActionItemListTimeoutValidAllCases)
{
    ecucfg::StateMachineActionItemList obj1, obj2, obj3;
    obj1.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/Off", "DefaultFG/Off", "UpdateFG/Off"};
    obj1.m_affectedState                  = "Controller/S_Basic";
    obj1.m_actionListName                 = "actionItemList1";
    obj1.m_currentActionListTimeout       = "60";
    obj2.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
    obj2.m_affectedState                  = "Controller/S_Full";
    obj2.m_actionListName                 = "actionItemList2";
    obj2.m_currentActionListTimeout       = "0";
    obj3.m_modeDeclarationGroupReferences = {"MachineFG/Startup", "PlatformFG/On", "DefaultFG/On", "UpdateFG/On"};
    obj3.m_affectedState                  = "Controller/S_Calibrate";
    obj3.m_actionListName                 = "actionItemList3";
    obj3.m_currentActionListTimeout       = "abc";
    Vector<ecucfg::StateMachineActionItemList> resultVector = {obj1, obj2, obj3};

    uint32_t val1, val2;

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineActionItemList())
        .Times(3)
        .WillRepeatedly(Return(resultVector));

    EXPECT_TRUE(bosch::vrte::stm::ToUint32("60", val1));
    EXPECT_EQ(val1, 60);

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _))
        .WillRepeatedly(Return(std::chrono::milliseconds(10U)));

    EXPECT_FALSE(bosch::vrte::stm::ToUint32("abc", val2));

    std::chrono::milliseconds expectedResult1 = std::chrono::milliseconds(60000U);
    std::chrono::milliseconds expectedResult2 = std::chrono::milliseconds(10U);
    std::chrono::milliseconds expectedResult3 = std::chrono::milliseconds(10U);

    auto result1 = transitionTablePtr->getActionItemListTimeout(ecucfg, "S_Basic");
    auto result2 = transitionTablePtr->getActionItemListTimeout(ecucfg, "S_Full");
    auto result3 = transitionTablePtr->getActionItemListTimeout(ecucfg, "S_Calibrate");

    EXPECT_EQ(result1.count(), expectedResult1.count());
    EXPECT_EQ(result2.count(), expectedResult2.count());
    EXPECT_EQ(result3.count(), expectedResult3.count());
}

TEST_F(TransitionTableTest, getActionItemListTimeoutNoElements)
{
    Vector<ecucfg::StateMachineActionItemList> resultVector = {};

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getStateMachineActionItemList())
        .Times(1)
        .WillRepeatedly(Return(resultVector));

    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _))
        .WillRepeatedly(Return(std::chrono::milliseconds(10U)));


    std::chrono::milliseconds expectedResult1 = std::chrono::milliseconds(10U);

    auto result1 = transitionTablePtr->getActionItemListTimeout(ecucfg, "S_Basic");

    EXPECT_EQ(result1.count(), expectedResult1.count());
}

}  // namespace testing
}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
