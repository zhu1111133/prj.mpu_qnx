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
/// @file      T_FunctionGroupState.cpp
/// @brief     component test for ara::exec::FunctionGroupState
/// @copyright Robert Bosch GmbH 2018
/// @author    Anjana Devi Narayanan
//=============================================================================

#include "test_support.hpp"
#include "FileSync.hpp"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"
#include <utility>

#include "ara/exec/state_client.h"
#include "ara/exec/execution_client.h"

TEST(T_ARA_EXEC_FunctionGroupState, ConfiguredFGState)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
    ara::exec::FunctionGroup fgroup(std::move(fgroup_token));

    auto fgState_res = ara::exec::FunctionGroupState::Preconstruct(fgroup, "Startup");
    ASSERT_TRUE(fgState_res.HasValue());

    ara::exec::FunctionGroupState::CtorToken fgS_token = fgState_res.Value();
    ara::exec::FunctionGroupState fgroupState(std::move(fgS_token));
    ASSERT_EQ(fgroupState.token.short_name_state, "Startup");

}

TEST(T_ARA_EXEC_FunctionGroupState, Operators)
{
    //function group 1
    auto fgroup_result1 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token1 = fgroup_result1.Value();
    ara::exec::FunctionGroup fgroup1(std::move(fgroup_token1));

    // function group state 1
    auto fgState1 = ara::exec::FunctionGroupState::Preconstruct(fgroup1, "Off");
    ASSERT_TRUE(fgState1.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token1 = fgState1.Value();
    ara::exec::FunctionGroupState fgS1(std::move(fgS_token1));
    ASSERT_EQ(fgS1.token.short_name_state, "Off");

    // function group 2
    auto fgroup_result2 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result2.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token2 = fgroup_result2.Value();
    ara::exec::FunctionGroup fgroup2(std::move(fgroup_token2));

    // function group state 2
    auto fgState2 = ara::exec::FunctionGroupState::Preconstruct(fgroup2, "Off");
    ASSERT_TRUE(fgState2.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token2 = fgState2.Value();
    ara::exec::FunctionGroupState fgS2(std::move(fgS_token2));
    ASSERT_EQ(fgS2.token.short_name_state, "Off");

    // function group 3
    auto fgroup_result3 = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result3.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token3 = fgroup_result3.Value();
    ara::exec::FunctionGroup fgroup3(std::move(fgroup_token3));

    // function group state 3
    auto fgState3 = ara::exec::FunctionGroupState::Preconstruct(fgroup3, "HighWay");
    ASSERT_TRUE(fgState3.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgS_token3 = fgState3.Value();
    ara::exec::FunctionGroupState fgS3(std::move(fgS_token3));
    ASSERT_EQ(fgS3.token.short_name_state, "HighWay");

    ASSERT_TRUE(fgS1 == fgS1);
    ASSERT_TRUE(fgS2 == fgS2);
    ASSERT_FALSE(fgS1 == fgS3);
    ASSERT_FALSE(fgS1 != fgS1);
    ASSERT_FALSE(fgS1 != fgS2);
    ASSERT_TRUE(fgS1 != fgS3);
}


TEST(T_ARA_EXEC_FunctionGroupState, ConfiguredFGStatePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_result = ara::exec::FunctionGroupState::Preconstruct(fg, "/some/random/path/to/MachineState/Off");
    ASSERT_TRUE(fgs_result.HasValue());
    ara::exec::FunctionGroupState::CtorToken fgs_token(fgs_result.Value());
    ara::exec::FunctionGroupState fgs(std::move(fgs_token));

    ASSERT_EQ(fgs.token.short_name_state, "Off");

}

TEST(T_ARA_EXEC_FunctionGroupState, ConfiguredFGStateWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "/Startup");
    auto fgroupstate = fgs_preconstruct.Value();
    ASSERT_EQ(fgroupstate.short_name_state, "Startup");
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGState)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "SomeFGState");
    ASSERT_EQ(fgs_preconstruct.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGStateWithPath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "/some/random/path/to/CruiseControl/SomeFGState");

    ASSERT_EQ(fgs_preconstruct.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGStateWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "/SomeFGState");
    ASSERT_EQ(fgs_preconstruct.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, EmptyFGStatePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "/");
    ASSERT_EQ(fgs_preconstruct.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroupState, EmptyFGStateName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_preconstruct = ara::exec::FunctionGroupState::Preconstruct(fg, "");
    ASSERT_EQ(fgs_preconstruct.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroupState, FGStatePathWithEmptyName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgtoken(fgroup_result.Value());
    ara::exec::FunctionGroup fg(std::move(fgtoken));

    auto fgs_result = ara::exec::FunctionGroupState::Preconstruct(fg, "/some/random/path/to/CruiseControl/");
    ASSERT_EQ(fgs_result.Error(), ara::exec::ExecErrc::kGeneralError);
}
TEST(T_ARA_EXEC_FunctionGroupState, TestCopyCtorFGState)
{
    auto fgroup_result1 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token1 = fgroup_result1.Value();
    ara::exec::FunctionGroup fg(std::move(fgroup_token1));

    auto fgs_result = ara::exec::FunctionGroupState::Preconstruct(fg, "Startup");
    ASSERT_TRUE(fgs_result.HasValue());

    ara::exec::FunctionGroupState::CtorToken fgs_token(fgs_result.Value());
    ara::exec::FunctionGroupState fgs1(std::move(fgs_token));

    ASSERT_NO_FATAL_FAILURE(ara::exec::FunctionGroupState fgs2(fgs1));
}
