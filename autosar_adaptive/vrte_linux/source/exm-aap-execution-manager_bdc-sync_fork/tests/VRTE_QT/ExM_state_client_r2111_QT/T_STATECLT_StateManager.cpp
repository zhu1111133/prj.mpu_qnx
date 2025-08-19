//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      T_STATECLT_StateManagerr.cpp
/// @brief     qualification test for functiongroup/state
/// @copyright Robert Bosch GmbH 2021
/// @author    Avnish kasbi
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"
#include "gtest/gtest.h"
#include "log/Debug.hpp"
#include "AraExecMacros.hpp"
#include "ara/core/result.h"

#include "ara/exec/state_client.h"
#include "ara/exec/execution_client.h"
#include "ara/exec/execution_error_event.h"
#include "ara_exec_state_client/StateClientNotificator.hpp"


#include "bosch/vrte/exm/StateClient.hpp"

#include <utility>


TEST(T_STATECLT_StateManager, ResportedFG)
{
    // function group CruiseControl
    auto fgroup_resultCC = ara::exec::FunctionGroup::Create("CruiseControl");
    ASSERT_TRUE(fgroup_resultCC.HasValue());
    ara::exec::FunctionGroup fgroupCC{fgroup_resultCC.Value().short_name};
    ASSERT_EQ(fgroupCC.short_name, "CruiseControl");

    // function group state CruiseControl::HighWay
    auto fgStateCC_result = ara::exec::FunctionGroupState::Create(fgroupCC, "City");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState fgSCity{fgStateCC_result.Value().short_name_fg, fgStateCC_result.Value().short_name_state};
    ASSERT_EQ(fgSCity.short_name_state, "City");

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test");
    };

    std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);
    auto futureCity = state_client.SetState(fgSCity);
    ASSERT_TRUE(futureCity.valid());
    futureCity.wait();
    auto resultHW = futureCity.GetResult();
    ASSERT_FALSE(resultHW.HasValue());

    ara::core::Result<ara::exec::ExecutionErrorEvent>ret = state_client.GetExecutionError(fgroupCC);
    ASSERT_EQ(ret.Value().executionError, 4);
    ASSERT_EQ(ret.Value().functionGroup.short_name, fgroupCC.short_name);

    fgStateCC_result = ara::exec::FunctionGroupState::Create(fgroupCC, "Off");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState fgSOff{fgStateCC_result.Value().short_name_fg, fgStateCC_result.Value().short_name_state};
    ASSERT_EQ(fgSOff.short_name_state, "Off");  

    auto futureOff = state_client.SetState(fgSOff);
    ASSERT_TRUE(futureOff.valid());
}


TEST(T_STATECLT_StateManager, ResportedError)
{
    // function group CruiseControl
    auto fgroup_resultCC = ara::exec::FunctionGroup::Create("CruiseControl");
    ASSERT_TRUE(fgroup_resultCC.HasValue());
    ara::exec::FunctionGroup fgroupCC{fgroup_resultCC.Value().short_name};
    ASSERT_EQ(fgroupCC.short_name, "CruiseControl");

    // function group state CruiseControl::HighWay
    auto fgStateCC_result = ara::exec::FunctionGroupState::Create(fgroupCC, "HighWay");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState fgSHighway{fgStateCC_result.Value().short_name_fg, fgStateCC_result.Value().short_name_state};
    ASSERT_EQ(fgSHighway.short_name_state, "HighWay");

    std::function< void(const ara::exec::ExecutionErrorEvent &)> undefinedStateCallback;
    ara::exec::StateClient state_client(undefinedStateCallback);
    auto futureHighway = state_client.SetState(fgSHighway);
    ASSERT_TRUE(futureHighway.valid());
    futureHighway.wait();
    auto resultHW = futureHighway.GetResult();
    ASSERT_TRUE(resultHW.HasValue());

    ara::core::Result<ara::exec::ExecutionErrorEvent>ret = state_client.GetExecutionError(fgroupCC);
    ASSERT_EQ(ret.Error(), ara::exec::ExecErrc::kFailed);

    fgStateCC_result = ara::exec::FunctionGroupState::Create(fgroupCC, "Off");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState fgSOff{fgStateCC_result.Value().short_name_fg, fgStateCC_result.Value().short_name_state};
    ASSERT_EQ(fgSOff.short_name_state, "Off");  

    auto futureOff = state_client.SetState(fgSOff);
    ASSERT_TRUE(futureOff.valid());

}