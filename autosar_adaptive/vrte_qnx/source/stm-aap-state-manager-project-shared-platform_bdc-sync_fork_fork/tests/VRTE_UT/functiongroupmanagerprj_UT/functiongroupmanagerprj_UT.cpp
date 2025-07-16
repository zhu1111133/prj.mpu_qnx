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
/// @file      tests/VRTE_UT/functiongroupmanagerprj_UT/functiongroupmanagerprj_UT.cpp
/// @brief     Unit test for CFunctionGroupManagerProject
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanager.hpp"
#include <ara/core/future.h>
#include <ara/core/promise.h>
#undef protected
#undef public

#include "ara/core/mock_abort.hpp"
#include "ara/exec/mock_functiongroup.hpp"
#include "ara/exec/mock_istateclient.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroupmanager.hpp"
#include "bosch/vrte/stm/fgm/mock_functiongroupproject.hpp"
#include "bosch/vrte/stm/mock_event.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_thread.hpp"
#include "bosch/vrte/stm/mock_tracing.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#undef protected
#undef public

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::ReturnRef;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{
// todo
//=============================================================================

// FunctionGroupProject test class
class FunctionGroupManagerProjectTest : public StateManagementTest
{
public:
    static void SetUpTestCase()
    {
        StateManagementTest::SetUpTestCase();
    }
    void SetUp() override
    {
        m_config = {{"TestFG", "/TestFG", "Startup", {"Off, Restart, RestartOS, Shutdown, ShutdownOS, Startup"}, true}};
    }

    void TearDown() override
    {
        m_fgm.reset();
        StateManagementTest::TearDown();
    }
    void setup_m_fgm(Vector<ecucfg::FunctionGroupInfo>& f_config)
    {
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _)).WillOnce(Return(std::chrono::milliseconds(0U)));
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(Return(f_config));
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(m_eh, m_configManager, "fgm");
        EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, run()).Times(1);
        EXPECT_CALL(*g_mockCEventLoop, stop()).Times(1);
        m_fgm->run();
    }

    eh::CIEventHandlerMockDelegate                        m_eh;
    bosch::vrte::stm::ecucfg::CIConfigManagerMockDelegate m_configManager;
    Vector<ecucfg::FunctionGroupInfo>                     m_config;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
    std::shared_ptr<ara::exec::StateClient>               m_client;
    static bool                                           m_shutDownRequestCalled;

    static void setShutdownRequestFlagCallback(bool f_flag)
    {
        m_shutDownRequestCalled = f_flag;
    }
};

bool FunctionGroupManagerProjectTest::m_shutDownRequestCalled = false;

////////////////////////////////////////////////////////////////////////////////

TEST_F(FunctionGroupManagerProjectTest, constructorDestructorAndRun)
{
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _)).WillOnce(Return(std::chrono::milliseconds(0U)));
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillOnce(Return(m_config));
    fgm::CFunctionGroupManagerProject fgm(m_eh, m_configManager, "fgm");
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, run()).Times(1);
    EXPECT_CALL(*g_mockCEventLoop, stop()).Times(1);
    fgm.run();
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_ParseError)
{
    setup_m_fgm(m_config);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "MachineFG");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_zero_names)
{
    setup_m_fgm(m_config);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, ";Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_wrong_name)
{
    setup_m_fgm(m_config);
    String retValue("DefaultFg");
    EXPECT_CALL(*fgm::mockCFunctionGroupPtr, getName()).WillRepeatedly(ReturnRef(retValue));
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, getFunctionGroup(_)).WillRepeatedly(Return(nullptr));
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "MachineFG;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_two_names)
{
    setup_m_fgm(m_config);
    String retValue("DefaultFg");
    EXPECT_CALL(*fgm::mockCFunctionGroupPtr, getName()).WillRepeatedly(ReturnRef(retValue));
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, getFunctionGroup(_))
        .WillRepeatedly(Return(m_fgm->m_functionGroups[0]));
    EXPECT_CALL(*fgm::mockCFunctionGroupPtr, acceptEvent(EV_EH_SET_FG_STATE, String("Off"))).Times(2);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, String("DefaultFg;Off"))).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFg,MachineFG;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_isFgStateChangeRequestNotAllowed)
{
    setup_m_fgm(m_config);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, String("DefaultFg;Off"))).Times(1);
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFg;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_FG_STATE_isFgStateChangeRequest)
{
    setup_m_fgm(m_config);
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, getFunctionGroup(_))
        .WillRepeatedly(Return(m_fgm->m_functionGroups[0]));
    EXPECT_CALL(*fgm::mockCFunctionGroupPtr, acceptEvent(EV_EH_SET_FG_STATE, String("Off"))).Times(1);
    m_fgm->m_initialMachineStateReceived = true;
    m_fgm->handleEvent(EV_EH_SET_FG_STATE, "DefaultFg;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_FGM_SET_FG_STATE_SUCCESS_FAIL_INVALID_emptyData)
{
    setup_m_fgm(m_config);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "");
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "");
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_FGM_SET_FG_STATE_SUCCESS_FAIL_INVALID_valid)
{
    setup_m_fgm(m_config);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, String(";Off"))).Times(1);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, ";Off");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_FAIL, String("DefaultFg;Off"))).Times(1);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFg;Off");
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_FGM_SET_FG_STATE_INVALID, String("DefaultFg,MachineFG;Off")))
        .Times(1);
    m_fgm->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "DefaultFg,MachineFG;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_SH_ALIVE_TOKEN)
{
    setup_m_fgm(m_config);
    m_fgm->handleEvent(EV_SH_ALIVE_TOKEN, "DefaultFg;Off");
}
TEST_F(FunctionGroupManagerProjectTest, stateClientCallback)
{
    setup_m_fgm(m_config);

    auto                           fg      = ara::exec::FunctionGroup::Create("DefaultFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, bosch::vrte::stm::String("DefaultFG;1")))
        .Times(1);
    m_fgm->stateClientCallback(errEvent);
}

TEST_F(FunctionGroupManagerProjectTest, setReceivedShutdownFlagCallback)
{
    setup_m_fgm(m_config);
    std::function<void(bool)> callback{[](bool data) { static_cast<void>(data); }};
    m_fgm->setReceivedShutdownFlagCallback(callback);
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_unknown_token)
{
    setup_m_fgm(m_config);
    EXPECT_CALL(*fgm::mockCFunctionGroupManagerPtr, handleEvent(0U, String("DefaultFg;Off"))).Times(1);
    m_fgm->handleEvent(0U, "DefaultFg;Off");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED)
{
    setup_m_fgm(m_config);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, String("DefaultFg;5"))).Times(1);
    m_fgm->handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, "DefaultFg;5");
}

TEST_F(FunctionGroupManagerProjectTest, handleEvent_EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS)
{
    setup_m_fgm(m_config);
    m_fgm->handleEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, ";Off");
}

TEST_F(FunctionGroupManagerProjectTest, createFunctionGroupCallbackCall)
{
    setup_m_fgm(m_config);
    m_fgm->createFunctionGroup("TestFG", "ARPath", "Startup");
    // call callback
    auto                           fg      = ara::exec::FunctionGroup::Create("TestFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    fgm::mockCFunctionGroupProjectPtr->m_undefinedStateCallback(errEvent);

    EXPECT_NE(m_fgm->m_functionGroups.size(), 0U);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, String("TestFG;1"))).Times(1);
    m_fgm->handleEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, "TestFG;1");
}
////////////////////////////////////////////////////////////////////////////////

// will replaced if thread class is available

#include <time.h>
extern "C" int nanosleep(const struct timespec* /*req*/, struct timespec* /*rem*/)
{
    return 0;
}

////////////////////////////////////////////////////////////////////////////////

TEST_F(FunctionGroupManagerProjectTest, isFgStateChangeRequestAllowed)
{
    setup_m_fgm(m_config);
    m_fgm->m_initialMachineStateReceived = false;
    EXPECT_TRUE(m_fgm->isFgStateChangeRequestAllowed("MachineFG", "Off"));
    m_fgm->m_initialMachineStateReceived = true;
    EXPECT_TRUE(m_fgm->isFgStateChangeRequestAllowed("MachineFG", "Off"));

    setup_m_fgm(m_config);
    m_fgm->m_initialMachineStateReceived = false;
    EXPECT_FALSE(m_fgm->isFgStateChangeRequestAllowed("DefaultFG", "Off"));
    m_fgm->m_initialMachineStateReceived = true;
    EXPECT_TRUE(m_fgm->isFgStateChangeRequestAllowed("DefaultFG", "Off"));
}

TEST_F(FunctionGroupManagerProjectTest, destructorRemainingCase)
{
    EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(_, _)).WillOnce(Return(std::chrono::milliseconds(0U)));
    std::shared_ptr<fgm::CFunctionGroupManagerProject> fgm_ptr =
        std::make_shared<fgm::CFunctionGroupManagerProject>(m_eh, m_configManager, "fgm");

    fgm_ptr->m_functionGroups.push_back(nullptr);
    fgm_ptr.reset();
}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
