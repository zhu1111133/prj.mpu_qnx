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
/// @file      tests/VRTE_UT/fsmplatformfgimpl_UT/fsmplatformfgimpl_UT.cpp
/// @brief     Unit test of CFsmPlatformFgImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmplatformfgimpl.hpp"
#undef protected
#undef public

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroup.h"

#include <gtest/gtest.h>

#include <memory>

#include "fsmplatformfgplugin.hpp"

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

class CFsmPlatformFgImpl_Test : public ::testing::Test
{
public:
    CFsmPlatformFgImpl_Test()
        : m_fg(FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP)
    {
        auto instanceSpecifierPreamble = JoinStrings(
            {STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME, SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME},
            '/');
        m_monitorInstance = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_PlatformFG";
    }

protected:
    void SetUp()
    {
        m_fsm = std::make_shared<fgm::CFsmPlatformFgImpl>(m_eh, m_fg);
    }

    eh::testing::CMockEventHandler           m_eh;
    testing::CMockIFunctionGroup             m_fg;
    std::shared_ptr<fgm::CFsmPlatformFgImpl> m_fsm;
    std::string                              m_monitorInstance;
};

typedef std::tuple<std::vector<std::string>,                        // requested state
                   std::vector<std::tuple<uint64_t, std::string>>,  // response from FG
                   std::string>                                     // final state
    setstate_values_t;

class CFsmPlatformFgImpl_Test_SetState : public ::testing::WithParamInterface<setstate_values_t>,
                                         public CFsmPlatformFgImpl_Test
{
};

TEST_P(CFsmPlatformFgImpl_Test_SetState, SetState)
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
    {{"On"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "On"}}, "On"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Verify"}}, "Verify"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_FAIL, "Verify"}}, "ErrorState"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_INVALID, "Verify"}}, "ErrorState"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_FAIL, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_INVALID, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"Verify", "On"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Verify"}, {EV_FGM_SET_FG_STATE_SUCCESS, "On"}}, "On"},
};

INSTANTIATE_TEST_CASE_P(CFsmPlatformFgImpl_Test_SetState_Instantiation,
                        CFsmPlatformFgImpl_Test_SetState,
                        ::testing::ValuesIn(g_values));

/// <dt>Description</dt><dd>Request non existing state. State change invalid</dd>
/// <dt>Expected result</dt><dd>State remains in current state</dd>
TEST_F(CFsmPlatformFgImpl_Test, acceptEvent_UnknownState_invalid)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("On"))).Times(1);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "On");           // event to set state "On"
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");          // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "On");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");           // state changed

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_INVALID,
                                  std::string("PlatformFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "NoState"));

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "NoState");           // event to set state "On"
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");                // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_INVALID, "NoState");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");                // state not changed
}

/// <dt>Description</dt><dd>Request with non existing event on acceptEvent.</dd>
/// <dt>Expected result</dt><dd>State remains in current state</dd>
TEST_F(CFsmPlatformFgImpl_Test, acceptEvent_invalid_event)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("Verify"))).Times(1);

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "Verify");           // event to set state "Verify"
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");              // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "Verify");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "Verify");           // state changed

    uint64_t NON_EXISTING_EVENT = 952872644304UL;   // creating a non registered event
    m_fsm->acceptEvent(NON_EXISTING_EVENT, "Off");  // event not recognized by acceptEvent and therefore skipped
    EXPECT_STREQ(m_fsm->getCurrentState(),
                 "Verify");  // state not yet changed, no response event, since no request to EXM done
}

/// <dt>Description</dt><dd>This test shall test when data is empty.</dd>
/// <dt>Expected result</dt><dd>The acceptEvent has no impact, since no data is given. The state is not changed.</dd>
TEST_F(CFsmPlatformFgImpl_Test, acceptEvent_no_data)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "");  // event to set state "Verify"
    EXPECT_STREQ(m_fsm->getCurrentState(),
                 "Off");  // state not yet changed, no notifyNewState since empty event-data skipped
}

/// <dt>Description</dt><dd>Dynamic register monitor instance</dd>
/// <dt>Expected result</dt><dd>Register monitor instance and events in diagmonitor</dd>
TEST_F(CFsmPlatformFgImpl_Test, registerToMonitorInstance_test)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    auto eventData =
        JoinStrings({m_monitorInstance, fgm::FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP},
                    COMMA_DELIMITER);
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_CREATE_INSTANCE, eventData));

    auto eventIdFailed = JoinStrings({m_monitorInstance, "failEvent", std::to_string(EV_FGM_PRECONSTRUCT_FAILED),
                                      fgm::FuncGroupPlatformFunctionGroup::STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP},
                                     COMMA_DELIMITER);
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_REGISTER_EVENT, eventIdFailed));

    m_fsm->registerToMonitorInstance();
}

}  // namespace test
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
