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
/// @file      tests/VRTE_UT/fsmmachinefgimpl_UT/fsmmachinefgimpl_UT.cpp
/// @brief     Unit test of fsmmachinefg
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmmachinefgimpl.hpp"
#undef protected
#undef public

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroup.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroupmanager.h"

#include <gtest/gtest.h>

#include <memory>

#include "fsmmachinefgplugin.hpp"

using ::testing::_;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace fgm
{
namespace test
{

class CFsmMachineFgImpl_Test : public ::testing::Test
{
public:
    CFsmMachineFgImpl_Test()
        : m_fg(FunctionGroupMachineFG::STM_MACHINEFG_FUNCTIONGROUP)
    {
        auto instanceSpecifierPreamble = JoinStrings(
            {STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME, SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME},
            '/');

        m_monitorInstance = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_MachineStateFG";
    }

protected:
    void SetUp()
    {
        m_fsm = std::make_shared<CFsmMachineFgImpl>(m_eh, m_fg);
    }

    eh::testing::CMockEventHandler     m_eh;
    testing::CMockIFunctionGroup       m_fg;
    std::shared_ptr<CFsmMachineFgImpl> m_fsm;
    std::string                        m_monitorInstance;
};

typedef std::tuple<std::vector<std::string>,                        // requested state
                   std::vector<std::tuple<uint64_t, std::string>>,  // response from FG
                   std::string>                                     // final state
    setstate_values_t;

class CFsmMachineFgImpl_Test_SetState : public ::testing::WithParamInterface<setstate_values_t>,
                                        public CFsmMachineFgImpl_Test
{
};

TEST_P(CFsmMachineFgImpl_Test_SetState, SetState)
{
    const auto& params     = GetParam();
    const auto& states     = std::get<0>(params);
    auto        responses  = std::get<1>(params);
    const auto& finalState = std::get<2>(params);

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    EXPECT_CALL(m_fg, setState(_))
        .Times(static_cast<int>(responses.size()))
        .WillRepeatedly(::testing::InvokeWithoutArgs([&]() {
            // pop next trigger
            std::tuple<uint64_t, std::string> response = responses.front();
            responses.erase(responses.begin());

            m_fsm->acceptEvent(std::get<0>(response), std::get<1>(response));
        }));

    for (const auto& state : states)
    {
        m_fsm->acceptEvent(EV_EH_SET_FG_STATE, state);
    }

    EXPECT_STREQ(m_fsm->getCurrentState(), finalState.c_str());
}

static const setstate_values_t g_values[] = {
    {{"Restart", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Restart"}}, "Restart"},
    {{"Shutdown", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Shutdown"}}, "Shutdown"},
    {{"Restart", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_FAIL, "Restart"}}, "ErrorState"},
    {{"Shutdown", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_FAIL, "Shutdown"}}, "ErrorState"},
    {{"Restart", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_INVALID, "Restart"}}, "ErrorState"},
    {{"Shutdown", "Shutdown_Entered"}, {{EV_FGM_SET_FG_STATE_INVALID, "Shutdown"}}, "ErrorState"},
    {{"Shutdown", "Shutdown_Entered", "Shutdown_Reached"},
     {{EV_FGM_SET_FG_STATE_SUCCESS, "Shutdown"}, {EV_FGM_SET_FG_STATE_INVALID, "ShutdownOS"}},
     "ErrorState"},
    {{"Restart", "Shutdown_Entered", "Shutdown_Reached"},
     {{EV_FGM_SET_FG_STATE_SUCCESS, "Restart"}, {EV_FGM_SET_FG_STATE_SUCCESS, "RestartOS"}},
     "RestartOS"},
    {{"Restart", "Shutdown_Entered", "Shutdown_Reached"},
     {{EV_FGM_SET_FG_STATE_SUCCESS, "Restart"}, {EV_FGM_SET_FG_STATE_INVALID, "RestartOS"}},
     "ErrorState"},
    {{"Shutdown", "Shutdown_Entered", "Shutdown_Reached"},
     {{EV_FGM_SET_FG_STATE_SUCCESS, "Shutdown"}, {EV_FGM_SET_FG_STATE_FAIL, "ShutdownOS"}},
     "ErrorState"},
    {{"Shutdown", "Shutdown_Entered", "Shutdown_Reached"},
     {{EV_FGM_SET_FG_STATE_SUCCESS, "Shutdown"}, {EV_FGM_SET_FG_STATE_SUCCESS, "ShutdownOS"}},
     "ShutdownOS"},
};

INSTANTIATE_TEST_CASE_P(CFsmMachineFgImpl_Test_SetState_Instantiation,
                        CFsmMachineFgImpl_Test_SetState,
                        ::testing::ValuesIn(g_values));

/// <dt>Description</dt><dd>This test request Invalid and empty data </dd>
/// <dt>Expected result</dt><dd>Code coverage in FsmMachineFGImpl.cpp:acceptEvent() will be covered for
/// Invalid event, empty/unsupported data and Otherthan SET and GET event</dd>
TEST_F(CFsmMachineFgImpl_Test, acceptEvent_InvalidEvent_EmptyandUnsupportData)
{
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "Shutdown_Entered");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_INVALID,
                                  std::string("MachineFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "Unsupported_Data"));
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "Unsupported_Data");  // unsupported  data

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "");                   // empty data
    m_fsm->acceptEvent(EH_INTERNAL_INVALID, "Shutdown_Entered");  // Other than SET and GET event
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_INVALID, "");          // empty data
}

/// <dt>Description</dt><dd>Request exitErrorState test</dd>
/// <dt>Expected result</dt><dd>exitErrorState function will be called </dd>
TEST_F(CFsmMachineFgImpl_Test, call_exitErrorState_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_NO_THROW(m_fsm->exitErrorState(nullptr));
}

/// <dt>Description</dt><dd>Request exitRestartOS test</dd>
/// <dt>Expected result</dt><dd>exitRestartOS function will be called </dd>
TEST_F(CFsmMachineFgImpl_Test, call_exitRestartOS_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_NO_THROW(m_fsm->exitRestartOS(nullptr));
}

/// <dt>Description</dt><dd>Request exitShutdownOS test</dd>
/// <dt>Expected result</dt><dd>exitShutdownOS function will be called </dd>
TEST_F(CFsmMachineFgImpl_Test, call_exitShutdownOS_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_NO_THROW(m_fsm->exitShutdownOS(nullptr));
}

}  // namespace test
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
