//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/fsmupdatefgimpl_UT/fsmupdatefgimpl_UT.cpp
/// @brief     Unit test of CFsmUpdateFgImpl
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE StM PiNTeam Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmupdatefgimpl.hpp"
#undef protected
#undef public

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/fgm/functiongroupconfigureproject.hpp"

#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroup.h"

#include <gtest/gtest.h>

#include <memory>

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

class CFsmUpdateFgImpl_Test : public ::testing::Test
{
public:
    CFsmUpdateFgImpl_Test()
        : m_fg("UpdateFG")
    {
    }

protected:
    void SetUp()
    {
        m_fsm = std::make_shared<fgm::CFsmUpdateFgImpl>(m_eh, m_fg);
    }

    std::shared_ptr<fgm::CFsmUpdateFgImpl> m_fsm;
    eh::testing::CMockEventHandler         m_eh;
    testing::CMockIFunctionGroup           m_fg;
};

typedef std::tuple<std::vector<std::string>,                        // requested state
                   std::vector<std::tuple<uint64_t, std::string>>,  // response from FG
                   std::string>                                     // final state
    setstate_values_t;

class CFsmUpdateFgImpl_Test_SetState : public ::testing::WithParamInterface<setstate_values_t>,
                                       public CFsmUpdateFgImpl_Test
{
};

TEST_P(CFsmUpdateFgImpl_Test_SetState, SetState)
{
    const auto& params     = GetParam();
    const auto& states     = std::get<0>(params);
    auto        responses  = std::get<1>(params);
    const auto& finalState = std::get<2>(params);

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
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_INVALID, "Verify"}}, "ErrorState"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_FAIL, "Verify"}}, "ErrorState"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_FAIL, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_INVALID, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"Verify", "On"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Verify"}, {EV_FGM_SET_FG_STATE_SUCCESS, "On"}}, "On"},
};

INSTANTIATE_TEST_CASE_P(CFsmUpdateFgImpl_Test_SetState_Instantiation,
                        CFsmUpdateFgImpl_Test_SetState,
                        ::testing::ValuesIn(g_values));

/// <dt>Description</dt><dd>Request non existing state. State change invalid</dd>
/// <dt>Expected result</dt><dd>State remains in current state</dd>
TEST_F(CFsmUpdateFgImpl_Test, acceptEvent_UnknownState_invalid)
{
    EXPECT_CALL(m_fg, setState(::testing::StrEq("On"))).Times(1);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "On");           // event to set state "On"
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");          // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "On");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");           // state changed

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_INVALID,
                                  std::string("UpdateFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "NoState"));

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "NoState");           // event to set state "On"
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");                // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_INVALID, "NoState");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");                // state not changed
}

/// <dt>Description</dt><dd>Request with non existing event on acceptEvent.</dd>
/// <dt>Expected result</dt><dd>State remains in current state</dd>
TEST_F(CFsmUpdateFgImpl_Test, acceptEvent_invalid_event)
{
    EXPECT_CALL(m_fg, setState(::testing::StrEq("Verify"))).Times(1);
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "Verify");           // event to set state "Verify"
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");              // state not yet changed
    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "Verify");  // event with success notification
    EXPECT_STREQ(m_fsm->getCurrentState(), "Verify");           // state changed

    uint64_t NON_EXISTING_EVENT = 952872644304UL;   // creating a non registered event
    m_fsm->acceptEvent(NON_EXISTING_EVENT, "Off");  // event not recognized by acceptEvent and therefore skipped
    EXPECT_STREQ(m_fsm->getCurrentState(),
                 "Verify");  // state not yet changed, no response via acceptEvent, since no request to EXM done
}

/// <dt>Description</dt><dd>This test shall test when data is empty.</dd>
/// <dt>Expected result</dt><dd>The acceptEvent has no impact, since no data is given. The state is not changed.</dd>
TEST_F(CFsmUpdateFgImpl_Test, acceptEvent_no_data)
{
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "");  // event to set state "Verify"
    EXPECT_STREQ(m_fsm->getCurrentState(),
                 "Off");  // state not yet changed, no notifyNewState since empty event-data skipped
}

}  // namespace test
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
