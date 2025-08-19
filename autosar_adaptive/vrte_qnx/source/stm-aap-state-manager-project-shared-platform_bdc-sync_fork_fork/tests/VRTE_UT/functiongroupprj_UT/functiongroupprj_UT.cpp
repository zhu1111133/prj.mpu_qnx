//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/functiongroupprj_UT/functiongroupprj_UT.cpp
/// @brief     Unit test for CFunctionGroupProject class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit tests for the CFunctionGroupProject class.</ts_dd>

#define private public
#define protected public
#include <ara/core/future.h>
#include <ara/core/promise.h>
#undef protected
#undef private

#include "ara/core/initialization.h"
#include "ara/exec/mock_functiongroup.hpp"
#include "ara/exec/mock_functiongroupstate.hpp"
#include "ara/exec/mock_istateclient.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroup.hpp"
#include "bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#undef protected
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;
using ::testing::HasSubstr;

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace testing
{

// FunctionGroupProject test class
class FunctionGroupProjectTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        ara::exec::mockFGCondition      = false;
        ara::exec::mockFGStateCondition = false;
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, ignoreEvents()).Times(AnyNumber());
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE, _)).Times(1);
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, _)).Times(1);
        EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, _)).Times(1);
    }
    void TearDown() override
    {
        m_fg.reset();
        StateManagementTest::TearDown();
    }

    void setupFG(bosch::vrte::stm::String fgName)
    {
        bosch::vrte::stm::String fgARPath  = "/" + fgName;
        bosch::vrte::stm::String initState = "Off";

        m_client = std::make_shared<ara::exec::StateClient>(
            std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));

        m_fg = std::make_shared<fgm::CFunctionGroupProject>(
            fgName, fgARPath, initState, m_eh, m_fgm, m_client,
            std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));
    }
    static bosch::vrte::stm::String DefaultFgString;

    class MockStateClientCallBack
    {
    public:
        MOCK_METHOD1(stateClientCallback, void(const ara::exec::ExecutionErrorEvent&));
    };

    /// @brief call back function of EXM state client
    ///
    /// @param [in] f_functiongroup function group of the report undefined function group state
    void stateClientCallback(const ara::exec::ExecutionErrorEvent& f_executionError)
    {
        m_mockStateClientCallBack.stateClientCallback(f_executionError);
    }
    static ara::core::ErrorDomain::CodeType g_noError;

protected:
    std::shared_ptr<fgm::CFunctionGroupProject> m_fg;
    eh::CIEventHandlerMockDelegate              m_eh;
    fgm::testing::CMockIFunctionGroupManager    m_fgm;
    std::shared_ptr<ara::exec::StateClient>     m_client;
    MockStateClientCallBack                     m_mockStateClientCallBack;
};

bosch::vrte::stm::String         FunctionGroupProjectTest::DefaultFgString("DefaultFG");
ara::core::ErrorDomain::CodeType FunctionGroupProjectTest::g_noError = 0;

///////////////////////////////////////////////

/// <dt>Description</dt><dd>Successfully construction of function group </dd>
/// <dt>Expected result</dt><dd>function group is successfully created</dd>
TEST_F(FunctionGroupProjectTest, construtorSuccess)
{
    EXPECT_NO_THROW(setupFG("DefaultFG"));
    EXPECT_TRUE(m_fg);
    EXPECT_TRUE(m_fg->m_fgroup);
}

/// <dt>Description</dt><dd>Successfully construction of function group </dd>
/// <dt>Expected result</dt><dd>function group is successfully created</dd>
TEST_F(FunctionGroupProjectTest, constructorFails)
{
    ara::exec::mockFGCondition         = true;
    bosch::vrte::stm::String fgName    = "DefaultFG";
    bosch::vrte::stm::String fgARPath  = "/" + fgName;
    bosch::vrte::stm::String initState = "Off";

    m_client = std::make_shared<ara::exec::StateClient>(
        std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));

    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, acceptEvent(EV_FGM_PRECONSTRUCT_FAILED, fgName));
    m_fg = std::make_shared<fgm::CFunctionGroupProject>(
        fgName, fgARPath, initState, m_eh, m_fgm, m_client,
        std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));
    EXPECT_TRUE(m_fg);
    EXPECT_FALSE(m_fg->m_fgroup);
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>Successfully set function group to On state </dd>
/// <dt>Expected result</dt><dd>Set state Ok and generate the result event</dd>
TEST_F(FunctionGroupProjectTest, setState_On)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.set_value();
        return future;
    }));

    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

TEST_F(FunctionGroupProjectTest, setState_invalidFuture)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        future.extra_state_             = nullptr;
        return future;
    }));

    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Successfully set function group to error state </dd>
/// <dt>Expected result</dt><dd>Set state to error state let FunctionGroupState::Create fail</dd>
TEST_F(FunctionGroupProjectTest, setState_ErrorState)
{
    auto res                        = ara::core::Initialize();
    ara::exec::mockFGStateCondition = true;
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, bosch::vrte::stm::String("DefaultFG") +
                                                                 FUNCTION_GROUP_STATE_ADD_DELIMITER + "ErrorState"))
        .Times(1);
    m_fg->setState("ErrorState");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError works, state is not repeated</dd>
/// <dt>Expected result</dt><dd>call stateclient call</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_state_client_call)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        return future;
    }));
    EXPECT_CALL(m_mockStateClientCallBack, stateClientCallback(_)).Times(1);
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError works, but state is repeated</dd>
/// <dt>Expected result</dt><dd>do not call stateclient call</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_state_no_client_call)
{
    setupFG("DefaultFG");
    m_fg->m_laststate = "On";
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(true));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        return future;
    }));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError also fails</dd>
/// <dt>Expected result</dt><dd>generate the result event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_GetExecutionError)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(false));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        return future;
    }));
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    
    EXPECT_CALL(*g_mockCLogger, 
        trace(CLogger::Context::FGM, 
        CLogger::LogLevel::Error, HasSubstr("GetExecutionError for \"DefaultFG\" failed")));
    
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Not Successfully set function group to On state because m_group not set </dd>
/// <dt>Expected result</dt><dd>do not perform Set state and generate the result error event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_no_m_fgroup)
{
    setupFG("DefaultFG");
    m_fg->m_fgroup.reset();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Not Successfully set function group to On state because m_client not set </dd>
/// <dt>Expected result</dt><dd>do not perform Set state and generate the result error event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_no_m_client)
{
    setupFG("DefaultFG");
    m_fg->m_client.reset();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

TEST_F(FunctionGroupProjectTest, setState__kFailure_with_last_state_different__failure)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        auto                     errc = ara::exec::ExecErrc::kFailed;
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.SetError(errc);  // Let SetState() return with error = kFailed
        return future;
    }));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

TEST_F(FunctionGroupProjectTest, setState__kFailure_with_last_state_same__success)
{
    setupFG("DefaultFG");
    m_fg->m_laststate = "On";  // Set the last state to the same state as the currently requested one
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        auto                     errc = ara::exec::ExecErrc::kFailed;
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.SetError(errc);  // Let SetState() return with error = kFailed
        return future;
    }));

    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

TEST_F(FunctionGroupProjectTest, setState__kAlreadyInState__success)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        auto                     errc = ara::exec::ExecErrc::kAlreadyInState;
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.SetError(errc);  // Let SetState() return with error = kAlreadyInState
        return future;
    }));

    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, bosch::vrte::stm::String("DefaultFG") +
                                                                    FUNCTION_GROUP_STATE_ADD_DELIMITER +
                                                                    bosch::vrte::stm::String("On")))
        .Times(1);
    m_fg->setState("On");
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>call createState success</dd>
/// <dt>Expected result</dt><dd>usable unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_success)
{
    setupFG("DefaultFG");
    auto result = m_fg->createState(g_noError, "On");
    EXPECT_TRUE(result);
}

/// <dt>Description</dt><dd>call createState without m_fgroup set</dd>
/// <dt>Expected result</dt><dd>empty unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_no_m_fgroup)
{
    setupFG("DefaultFG");
    m_fg->m_fgroup.reset();
    auto result = m_fg->createState(g_noError, "On");
    EXPECT_FALSE(result);
}

/// <dt>Description</dt><dd>call createState with FunctionGroupState create fails</dd>
/// <dt>Expected result</dt><dd>empty unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_FunctionGroupStateCreateFailed)
{
    ara::exec::mockFGStateCondition = true;
    setupFG("DefaultFG");
    auto result = m_fg->createState(g_noError, "ErrorState");
    EXPECT_FALSE(result);
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>call setStateInternal success</dd>
/// <dt>Expected result</dt><dd>return g_noError</dd>
TEST_F(FunctionGroupProjectTest, setStateInternal_success)
{
    setupFG("DefaultFG");
    auto state = m_fg->createState(g_noError, "On");

    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.set_value();
        return future;
    }));

    auto result = m_fg->setStateInternal(state, "name");

    EXPECT_EQ(result, 0);
}

// <dt>Description</dt><dd>call setStateInternal without valid m_fgroup pointer</dd>
/// <dt>Expected result</dt><dd>return g_noError</dd>
TEST_F(FunctionGroupProjectTest, setStateInternal_m_fgroup_pointer_invalid)
{
    setupFG("DefaultFG");
    m_fg->m_fgroup.reset();
    auto state  = m_fg->createState(g_noError, "On");
    auto result = m_fg->setStateInternal(state, "name");
    EXPECT_NE(result, 0);
}

// <dt>Description</dt><dd>call setStateInternal without valid state pointer</dd>
/// <dt>Expected result</dt><dd>return g_noError</dd>
TEST_F(FunctionGroupProjectTest, setStateInternal_state_pointer_invalid)
{
    ara::exec::mockFGStateCondition = true;
    setupFG("DefaultFG");
    auto state  = m_fg->createState(g_noError, "ErrorState");
    auto result = m_fg->setStateInternal(state, "name");
    EXPECT_NE(result, 0);
}

TEST_F(FunctionGroupProjectTest, handleEvent_unknown_event_handled_by_base_class)
{
    setupFG("DefaultFG");

    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr,
                handleEvent(0xDEADBEEFDEADBEEFU, bosch::vrte::stm::String("TEST")));

    m_fg->handleEvent(0xDEADBEEFDEADBEEFU, "TEST");
}

TEST_F(FunctionGroupProjectTest, handleEvent_EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT_success)
{
    setupFG("MachineFG");

    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(::testing::Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, _)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, String("MachineFG;Startup")))
        .Times(1);

    m_fg->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);
}

TEST_F(FunctionGroupProjectTest, handleEvent_EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT_failed)
{
    setupFG("MachineFG");

    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(::testing::Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.SetError(ara::exec::ExecErrc::kFailed);
            return future;
        }));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL, _)).Times(1);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, _)).Times(0);

    m_fg->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);
}

TEST_F(FunctionGroupProjectTest, handleEvent_EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT_invalid)
{
    setupFG("MachineFG");

    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(::testing::Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            future.extra_state_             = nullptr;
            return future;
        }));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, _)).Times(0);

    m_fg->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);
}

TEST_F(FunctionGroupProjectTest, handleEvent_EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT_no_MachineFG_unhandled)
{
    setupFG("DefaultFG");

    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult()).Times(0);

    m_fg->handleEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT);
}

TEST_F(FunctionGroupProjectTest, handleEvent_EV_EH_SET_FG_STATE_setState_On_Succedes)
{
    setupFG("DefaultFG");
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.set_value();
        return future;
    }));

    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                   bosch::vrte::stm::String("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->handleEvent(EV_EH_SET_FG_STATE, "On");
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
