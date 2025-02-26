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
    auto fgroup_resultCC = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_resultCC.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_tokenCC = fgroup_resultCC.Value();
    ara::exec::FunctionGroup fgroupCC(std::move(fgroup_tokenCC));
    ASSERT_EQ(fgroupCC.token.short_name, "CruiseControl");

    // function group state CruiseControl::HighWay
    auto fgStateCC_result = ara::exec::FunctionGroupState::Preconstruct(fgroupCC, "City");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgSHW_token = fgStateCC_result.Value();
    ara::exec::FunctionGroupState fgSCity(std::move(fgSHW_token));
    ASSERT_EQ(fgSCity.token.short_name_state, "City");

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test");
    };
    ara::exec::StateClient state_client(lm);
    auto futureCity = state_client.SetState(fgSCity);
    ASSERT_TRUE(futureCity.valid());
    futureCity.wait();
    auto resultHW = futureCity.GetResult();
    ASSERT_FALSE(resultHW.HasValue());

    ara::core::Result<ara::exec::ExecutionErrorEvent>ret = state_client.GetExecutionError(fgroupCC);
    ASSERT_EQ(ret.Value().executionError, 4);
    ASSERT_EQ(ret.Value().functionGroup.token.short_name, fgroup_tokenCC.short_name);
}


TEST(T_STATECLT_StateManager, ResportedError)
{
    // function group CruiseControl
    auto fgroup_resultCC = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_resultCC.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_tokenCC = fgroup_resultCC.Value();
    ara::exec::FunctionGroup fgroupCC(std::move(fgroup_tokenCC));
    ASSERT_EQ(fgroupCC.token.short_name, "CruiseControl");

    // function group state CruiseControl::HighWay
    auto fgStateCC_result = ara::exec::FunctionGroupState::Preconstruct(fgroupCC, "HighWay");
    ASSERT_TRUE(fgStateCC_result.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgSHW_token = fgStateCC_result.Value();
    ara::exec::FunctionGroupState fgSHighway(std::move(fgSHW_token));
    ASSERT_EQ(fgSHighway.token.short_name_state, "HighWay");

    auto lm = [](ara::exec::FunctionGroup &FGObg)
    {
        TEST_PRINTF("Inside Lambda of T_SetState Test\n");
    };
    ara::exec::StateClient state_client(lm);
    auto futureHighway = state_client.SetState(fgSHighway);
    ASSERT_TRUE(futureHighway.valid());
    futureHighway.wait();
    auto resultHW = futureHighway.GetResult();
    ASSERT_TRUE(resultHW.HasValue());

    ara::core::Result<ara::exec::ExecutionErrorEvent>ret = state_client.GetExecutionError(fgroupCC);
    ASSERT_EQ(ret.Error(), ara::exec::ExecErrc::kFailed);
}