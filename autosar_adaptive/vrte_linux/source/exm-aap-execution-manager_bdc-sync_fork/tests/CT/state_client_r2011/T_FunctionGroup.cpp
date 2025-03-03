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
/// @file      T_FunctionGroup.cpp
/// @brief     component test for ara::exec::FunctionGroup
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

TEST(T_ARA_EXEC_FunctionGroup, ConfiguredFG)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup::CtorToken fgroup_token = fgroup_result.Value();
    ara::exec::FunctionGroup fgroup(std::move(fgroup_token));
    ASSERT_EQ(fgroup.token.short_name, "MachineState");
}

TEST(T_ARA_EXEC_FunctionGroup, Operators)
{
    auto fgroup_result1 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token1 = fgroup_result1.Value();
    ara::exec::FunctionGroup MachineState1(std::move(fgroup_token1));
    ASSERT_EQ(MachineState1.token.short_name, "MachineState");

    auto fgroup_result2 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result2.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token2 = fgroup_result2.Value();
    ara::exec::FunctionGroup MachineState2(std::move(fgroup_token2));
    ASSERT_EQ(MachineState2.token.short_name, "MachineState");

    auto fgroup_result3 = ara::exec::FunctionGroup::Preconstruct("CruiseControl");
    ASSERT_TRUE(fgroup_result3.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token3 = fgroup_result3.Value();
    ara::exec::FunctionGroup fgroup3(std::move(fgroup_token3));
    ASSERT_EQ(fgroup3.token.short_name, "CruiseControl");

    ASSERT_TRUE(MachineState1 == MachineState1);
    ASSERT_TRUE(MachineState1 == MachineState2);
    ASSERT_FALSE(MachineState1 == fgroup3);
    ASSERT_FALSE(MachineState1 != MachineState1);
    ASSERT_FALSE(MachineState1 != MachineState2);
    ASSERT_TRUE(MachineState1 != fgroup3);
}

TEST(T_ARA_EXEC_FunctionGroup, ConfiguredFGWithPath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    auto fgroup = fgroup_result.Value();
    ASSERT_EQ(fgroup.short_name, "MachineState");
}

TEST(T_ARA_EXEC_FunctionGroup, ConfiguredFGWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    auto fgroup = fgroup_result.Value();
    ASSERT_EQ(fgroup.short_name, "MachineState");
}

TEST(T_ARA_EXEC_FunctionGroup, UnConfiguredFG)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("UnConfiguredFunctionGroup");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroup, UnConfiguredFGWithPath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/UnConfiguredFunctionGroup");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroup, UnConfiguredFGWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/UnConfiguredFunctionGroup");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroup, EmptyPath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroup, EmptyName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroup, PathWithEmptyName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Preconstruct("/some/random/path/to/");
    ASSERT_FALSE(fgroup_result.HasValue());
    ASSERT_EQ(fgroup_result.Error(), ara::exec::ExecErrc::kGeneralError);
}
TEST(T_ARA_EXEC_FunctionGroup, TestCopyCtor)
{
    auto fgroup_result1 = ara::exec::FunctionGroup::Preconstruct("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup::CtorToken fgroup_token1 = fgroup_result1.Value();
    ara::exec::FunctionGroup MachineState1(std::move(fgroup_token1));
    ASSERT_NO_FATAL_FAILURE(ara::exec::FunctionGroup MachineState2(MachineState1));
}