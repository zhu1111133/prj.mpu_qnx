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
/// @file      tests/VRTE_UT/functiongroup_UT/functiongroup_UT.cpp
/// @brief     Unit test for CFunctionGroupProject class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit tests for the CFunctionGroupProject class.</ts_dd>

#include "ara/exec/mock_istateclient.h"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/mock_clogger.h"

#include "bosch/vrte/stm/fgm/mock_functiongroup.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroupplugin.h"
#include "mocks/bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"
#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupproject.hpp"
#undef protected
#undef private

#include <ara/core/future.h>
#include <ara/core/promise.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Return;

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace testing
{

// FunctionGroupProject test class
class FunctionGroupProjectTest : public ::testing::Test
{
public:
    static void TearDownTestCase()
    {
        DELETE_ALL_MOCKS;
    }
    void SetUp() override
    {
        ara::exec::PreconstructErrMock = false;
    }
    void TearDown() override
    {
        m_fg.reset();

        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }
        VERIFY_ALL_MOCKS;
    }

    void setupFG()
    {
        std::string fgName       = "DefaultFG";
        std::string initState    = "Off";
        std::string fgPluginName = fgm::FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME + fgName +
                                   fgm::FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;

        m_plugin = std::make_shared<fgm::testing::CMockIFunctionGroupPlugin>();
        EXPECT_CALL(*m_plugin, create(_, _)).Times(AnyNumber());

        ara::exec::mockStateClient = new ara::exec::MockIStateClient();

        m_client = std::make_shared<ara::exec::StateClient>(
            std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));

        m_fg = std::make_shared<fgm::CFunctionGroupProject>(
            fgName, initState, fgPluginName, m_eh, m_pluginManager, m_fgm, m_client,
            std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));
    }
    static std::string DefaultFgString;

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
    ara::exec::FunctionGroupState constructFGState(std::string f_fgName, std::string f_state)
    {
        auto fg = ara::exec::FunctionGroup(
            std::move(ara::exec::FunctionGroup::Create(ara::core::StringView(f_fgName.c_str())).Value()));
        auto statePreconstruct = ara::exec::FunctionGroupState::Create(fg, ara::core::StringView(f_state.c_str()));
        return ara::exec::FunctionGroupState{ara::exec::FunctionGroupState(statePreconstruct.Value().short_name_fg,
                                                                           statePreconstruct.Value().short_name_state)};
    }

    std::shared_ptr<fgm::CFunctionGroupProject>              m_fg;
    eh::testing::CMockEventHandler                           m_eh;
    fgm::testing::CMockIFunctionGroupManager                 m_fgm;
    pluginmanager::testing::CMockIPluginManager              m_pluginManager;
    std::shared_ptr<fgm::testing::CMockIFunctionGroupPlugin> m_plugin;
    std::shared_ptr<ara::exec::StateClient>                  m_client;
    MockStateClientCallBack                                  m_mockStateClientCallBack;
};

std::string                      FunctionGroupProjectTest::DefaultFgString("DefaultFG");
ara::core::ErrorDomain::CodeType FunctionGroupProjectTest::g_noError = 0;

///////////////////////////////////////////////

/// <dt>Description</dt><dd>Successfully construction of function group </dd>
/// <dt>Expected result</dt><dd>function group is successfully created</dd>
TEST_F(FunctionGroupProjectTest, construtorSuccess)
{
    EXPECT_NO_THROW(setupFG());
    EXPECT_TRUE(m_fg);
    EXPECT_TRUE(m_fg->m_fgroup);
}

/// <dt>Description</dt><dd>Successfully construction of function group </dd>
/// <dt>Expected result</dt><dd>function group is successfully created</dd>
TEST_F(FunctionGroupProjectTest, construtorFails)
{
    ara::exec::PreconstructErrMock = true;
    std::string fgName             = "DefaultFG";
    std::string initState          = "Off";
    std::string fgPluginName       = fgm::FunctionGroupPluginsInfo::FGM_PLUGINS_PREFIX_NAME + fgName +
                               fgm::FunctionGroupPluginsInfo::FGM_PLUGINS_FILE_EXT;

    m_plugin = std::make_shared<fgm::testing::CMockIFunctionGroupPlugin>();
    EXPECT_CALL(*m_plugin, create(_, _)).Times(AnyNumber());

    ara::exec::mockStateClient = new ara::exec::MockIStateClient();

    m_client = std::make_shared<ara::exec::StateClient>(
        std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));

    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, acceptEvent(EV_FGM_PRECONSTRUCT_FAILED, fgName));
    m_fg = std::make_shared<fgm::CFunctionGroupProject>(
        fgName, initState, fgPluginName, m_eh, m_pluginManager, m_fgm, m_client,
        std::bind(&FunctionGroupProjectTest::stateClientCallback, this, std::placeholders::_1));
    EXPECT_TRUE(m_fg);
    EXPECT_FALSE(m_fg->m_fgroup);
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>Successfully set function group to On state </dd>
/// <dt>Expected result</dt><dd>Set state Ok and generate the result event</dd>
TEST_F(FunctionGroupProjectTest, setState_On)
{
    setupFG();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.set_value();
        return future;
    }));

    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "On")).Times(1);
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Successfully set function group to error state </dd>
/// <dt>Expected result</dt><dd>Set state to error state let FunctionGroupState::Create fail</dd>
TEST_F(FunctionGroupProjectTest, setState_ErrorState)
{
    setupFG();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "ErrorState"))
        .Times(1);
    m_fg->setState("ErrorState");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError works, state is not repeated</dd>
/// <dt>Expected result</dt><dd>call stateclient call</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_state_client_call)
{
    setupFG();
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
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError works, but state is repeated</dd>
/// <dt>Expected result</dt><dd>do not call stateclient call</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_state_no_client_call)
{
    setupFG();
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
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>setStateInternal failed and GetExecutionError also fails</dd>
/// <dt>Expected result</dt><dd>generate the result event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_Error_GetExecutionError)
{
    setupFG();
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(false));
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillOnce(::testing::InvokeWithoutArgs([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        return future;
    }));
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Not Successfully set function group to On state because m_group not set </dd>
/// <dt>Expected result</dt><dd>do not perform Set state and generate the result error event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_no_m_fgroup)
{
    setupFG();
    m_fg->m_fgroup.reset();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

/// <dt>Description</dt><dd>Not Successfully set function group to On state because m_client not set </dd>
/// <dt>Expected result</dt><dd>do not perform Set state and generate the result error event</dd>
TEST_F(FunctionGroupProjectTest, setState_On_no_m_client)
{
    setupFG();
    m_fg->m_client.reset();
    EXPECT_CALL(*bosch::vrte::stm::fgm::mockCFunctionGroupPtr, getName())
        .WillOnce(::testing::ReturnRef(DefaultFgString));
    EXPECT_CALL(m_fgm, acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                   std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "On"))
        .Times(1);
    m_fg->setState("On");
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>call createState success</dd>
/// <dt>Expected result</dt><dd>usable unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_success)
{
    setupFG();
    auto result = m_fg->createState(g_noError, "On");
    EXPECT_TRUE(result);
}

/// <dt>Description</dt><dd>call createState without m_fgroup set</dd>
/// <dt>Expected result</dt><dd>empty unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_no_m_fgroup)
{
    setupFG();
    m_fg->m_fgroup.reset();
    auto result = m_fg->createState(g_noError, "On");
    EXPECT_FALSE(result);
}

/// <dt>Description</dt><dd>call createState with FunctionGroupState create fails</dd>
/// <dt>Expected result</dt><dd>empty unique pointer is returned</dd>
TEST_F(FunctionGroupProjectTest, createState_FunctionGroupStateCreateFailed)
{
    setupFG();
    auto result = m_fg->createState(g_noError, "ErrorState");
    EXPECT_FALSE(result);
}

///////////////////////////////////////////////

/// <dt>Description</dt><dd>call setStateInternal success</dd>
/// <dt>Expected result</dt><dd>return g_noError</dd>
TEST_F(FunctionGroupProjectTest, setStateInternal_success)
{
    setupFG();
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
    setupFG();
    m_fg->m_fgroup.reset();
    auto state  = m_fg->createState(g_noError, "On");
    auto result = m_fg->setStateInternal(state, "name");
    EXPECT_NE(result, 0);
}

// <dt>Description</dt><dd>call setStateInternal without valid state pointer</dd>
/// <dt>Expected result</dt><dd>return g_noError</dd>
TEST_F(FunctionGroupProjectTest, setStateInternal_state_pointer_invalid)
{
    setupFG();
    auto state  = m_fg->createState(g_noError, "ErrorState");
    auto result = m_fg->setStateInternal(state, "name");
    EXPECT_NE(result, 0);
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
