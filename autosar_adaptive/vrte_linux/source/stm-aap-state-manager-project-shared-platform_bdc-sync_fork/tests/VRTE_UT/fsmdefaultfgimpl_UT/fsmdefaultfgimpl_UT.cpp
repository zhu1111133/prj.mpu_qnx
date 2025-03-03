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
/// @file      tests/VRTE_UT/fsmdefaultfgimpl_UT/fsmdefaultfgimpl_UT.cpp
/// @brief     Unit test of CFsmDefaultFgImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#define protected public
#include "fsmdefaultfgimpl.hpp"
#undef protected
#undef public
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/fgm/mock_ifunctiongroup.h"

#include <gtest/gtest.h>

#include <memory>

#include "fsmdefaultfgplugin.hpp"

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

class CFsmDefaultFgImpl_Test : public ::testing::Test
{
public:
    CFsmDefaultFgImpl_Test()
        : m_fg(FunctionGroupDefaultFunctionGroup::STM_DEFAULTFUNCTIONGROUP_FUNCTIONGROUP)
    {
        auto instanceSpecifierPreamble = JoinStrings(
            {STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME, SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME},
            '/');
        m_monitorInstance = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_DefaultFG";
    }

protected:
    void SetUp() override
    {
        m_fsm = std::make_shared<CFsmDefaultFgImpl>(m_eh, m_fg);
    }

    eh::testing::CMockEventHandler     m_eh;
    testing::CMockIFunctionGroup       m_fg;
    std::shared_ptr<CFsmDefaultFgImpl> m_fsm;
    std::string                        m_monitorInstance;
};

/// <dt>Description</dt><dd>This test request state On </dd>
/// <dt>Expected result</dt><dd>After receiving successfully event got the state == "On".</dd>
TEST_F(CFsmDefaultFgImpl_Test, acceptEventSetStateSuccessOn_off_inStateOn)
{
    EXPECT_CALL(m_fg, setState(::testing::StrEq("On"))).WillOnce(::testing::InvokeWithoutArgs([this]() {
        m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS, "On");
    }));

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "On");
    EXPECT_STREQ(m_fsm->getCurrentState(), "On");
}

typedef std::tuple<std::vector<std::string>,                        // requested state
                   std::vector<std::tuple<uint64_t, std::string>>,  // response from FG
                   std::string>                                     // final state
    setstate_values_t;

class CFsmDefaultFgImpl_Test_SetState : public ::testing::WithParamInterface<setstate_values_t>,
                                        public CFsmDefaultFgImpl_Test
{
};

TEST_P(CFsmDefaultFgImpl_Test_SetState, SetState)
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
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_FAIL, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"On", "Off"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "On"}, {EV_FGM_SET_FG_STATE_SUCCESS, "Off"}}, "Off"},
    {{"Calibrate"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Calibrate"}}, "Calibrate"},
    {{"Calibrate"}, {{EV_FGM_SET_FG_STATE_FAIL, "Calibrate"}}, "ErrorState"},
    {{"Calibrate"}, {{EV_FGM_SET_FG_STATE_INVALID, "Calibrate"}}, "ErrorState"},
    {{"Calibrate", "On"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Calibrate"}, {EV_FGM_SET_FG_STATE_SUCCESS, "On"}}, "On"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_SUCCESS, "Verify"}}, "Verify"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_FAIL, "Verify"}}, "ErrorState"},
    {{"Verify"}, {{EV_FGM_SET_FG_STATE_INVALID, "Verify"}}, "ErrorState"},
};

INSTANTIATE_TEST_CASE_P(CFsmDefaultFgImpl_Test_SetState_Instantiation,
                        CFsmDefaultFgImpl_Test_SetState,
                        ::testing::ValuesIn(g_values));

/// <dt>Description</dt><dd>Request Invalid state verify, Empty and Unsupported data test</dd>
/// <dt>Expected result</dt><dd>Code coverage in FsmDefaultFunctionGroupImpl.cpp:acceptEvent() will be covered for
/// Invalid state, empty/unsupported data and Otherthan SET event</dd>
TEST_F(CFsmDefaultFgImpl_Test, acceptEvent_InvalidEvent_EmptyandUnsupportData)
{
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "");  // Empty data
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    EXPECT_CALL(m_eh, acceptEvent(EV_FGM_SET_FG_STATE_INVALID,
                                  std::string("DefaultFG") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "UnsupportedData"));
    m_fsm->acceptEvent(EV_EH_SET_FG_STATE, "UnsupportedData");  // UnsupportedData
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");
}

/// <dt>Description</dt><dd>Request Unsupported event Empty data test</dd>
/// <dt>Expected result</dt><dd>Code coverage in FsmDefaultFunctionGroupImpl.cpp:acceptEvent() will be covered for
/// Unsupported event, empty data</dd>
TEST_F(CFsmDefaultFgImpl_Test, acceptEvent_InvalidEvent_EmptyData)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));

    m_fsm->acceptEvent(EV_FGM_SET_FG_STATE_INVALID, "");  // Empty data
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");

    m_fsm->acceptEvent(EV_CM_REQUEST_COMPONENT_STATE_FORCED, "");  // Unsupported event id
    EXPECT_STREQ(m_fsm->getCurrentState(), "Off");
}

/// <dt>Description</dt><dd>Request requestSetStateOn test</dd>
/// <dt>Expected result</dt><dd>requestSetStateOn function will be called </dd>
TEST_F(CFsmDefaultFgImpl_Test, call_requestSetStateOn_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("On"))).Times(1);
    EXPECT_NO_THROW(m_fsm->requestSetStateOn(nullptr));
}

/// <dt>Description</dt><dd>Request requestSetStateOff test</dd>
/// <dt>Expected result</dt><dd>requestSetStateOff function will be called </dd>
TEST_F(CFsmDefaultFgImpl_Test, call_requestSetStateOff_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("Off"))).Times(1);
    EXPECT_NO_THROW(m_fsm->requestSetStateOff(nullptr));
}

/// <dt>Description</dt><dd>Request requestSetStateCalibrate test</dd>
/// <dt>Expected result</dt><dd>requestSetStateCalibrate function will be called </dd>
TEST_F(CFsmDefaultFgImpl_Test, call_requestSetStateCalibrate_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("Calibrate"))).Times(1);
    EXPECT_NO_THROW(m_fsm->requestSetStateCalibrate(nullptr));
}

/// <dt>Description</dt><dd>Request requestSetStateVerify test</dd>
/// <dt>Expected result</dt><dd>requestSetStateVerify function will be called </dd>
TEST_F(CFsmDefaultFgImpl_Test, call_requestSetStateVerify_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_CALL(m_fg, setState(::testing::StrEq("Verify"))).Times(1);
    EXPECT_NO_THROW(m_fsm->requestSetStateVerify(nullptr));
}

/// <dt>Description</dt><dd>Request exitDefaultFunctionGroupVerify test</dd>
/// <dt>Expected result</dt><dd>exitDefaultFunctionGroupVerify function will be called </dd>
TEST_F(CFsmDefaultFgImpl_Test, call_exitDefaultFunctionGroupVerify_Function)
{
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_DIAGMONITOR_DESTROY_INSTANCE, m_monitorInstance));
    EXPECT_NO_THROW(m_fsm->exitDefaultFunctionGroupVerify(nullptr));
}

}  // namespace test
}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
