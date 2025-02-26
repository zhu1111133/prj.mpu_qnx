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
    auto fgroup_result = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fgroup{fgroup_result.Value().short_name};

    auto fgState_res = ara::exec::FunctionGroupState::Create(fgroup, "Startup");
    ASSERT_TRUE(fgState_res.HasValue());

    ara::exec::FunctionGroupState fgState{fgState_res.Value().short_name_fg, fgState_res.Value().short_name_state, fgState_res.Value().parentGroup};
    ASSERT_EQ(fgState.short_name_state, "Startup");

}

TEST(T_ARA_EXEC_FunctionGroupState, Operators)
{
    //function group 1
    auto fgroup_result1 = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup fgroup1{fgroup_result1.Value().short_name};

    // function group state 1
    auto fgState1 = ara::exec::FunctionGroupState::Create(fgroup1, "Off");
    ASSERT_TRUE(fgState1.HasValue());
    ara::exec::FunctionGroupState fgS1{fgState1.Value().short_name_fg, fgState1.Value().short_name_state, fgState1.Value().parentGroup};
    ASSERT_EQ(fgS1.short_name_state, "Off");

    // function group 2
    auto fgroup_result2 = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result2.HasValue());
    ara::exec::FunctionGroup fgroup2{fgroup_result2.Value().short_name};

    // function group state 2
    auto fgState2 = ara::exec::FunctionGroupState::Create(fgroup2, "Off");
    ASSERT_TRUE(fgState2.HasValue());
    ara::exec::FunctionGroupState fgS2{fgState2.Value().short_name_fg, fgState2.Value().short_name_state, fgState2.Value().parentGroup};
    ASSERT_EQ(fgS2.short_name_state, "Off");

    // function group 3
    auto fgroup_result3 = ara::exec::FunctionGroup::Create("CruiseControl");
    ASSERT_TRUE(fgroup_result3.HasValue());
    ara::exec::FunctionGroup fgroup3{fgroup_result3.Value().short_name};

    // function group state 3
    auto fgState3 = ara::exec::FunctionGroupState::Create(fgroup3, "HighWay");
    ASSERT_TRUE(fgState3.HasValue());
    ara::exec::FunctionGroupState fgS3{fgState3.Value().short_name_fg, fgState3.Value().short_name_state, fgState3.Value().parentGroup};
    ASSERT_EQ(fgS3.short_name_state, "HighWay");

    ASSERT_TRUE(fgS1 == fgS1);
    ASSERT_TRUE(fgS2 == fgS2);
    ASSERT_FALSE(fgS1 == fgS3);
    ASSERT_FALSE(fgS1 != fgS1);
    ASSERT_FALSE(fgS1 != fgS2);
    ASSERT_TRUE(fgS1 != fgS3);
}


TEST(T_ARA_EXEC_FunctionGroupState, ConfiguredFGStatePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("/some/random/path/to/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_result = ara::exec::FunctionGroupState::Create(fg, "/some/random/path/to/MachineState/Off");
    ASSERT_TRUE(fgs_result.HasValue());
    ara::exec::FunctionGroupState fgs{fgs_result.Value().short_name_fg, fgs_result.Value().short_name_state, fgs_result.Value().parentGroup};

    ASSERT_EQ(fgs.short_name_state, "Off");

}

TEST(T_ARA_EXEC_FunctionGroupState, ConfiguredFGStateWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "/Startup");
    ara::exec::FunctionGroupState fgroupstate{fgs_create.Value().short_name_fg, fgs_create.Value().short_name_state, fgs_create.Value().parentGroup};
    ASSERT_EQ(fgroupstate.short_name_state, "Startup");
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGState)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "SomeFGState");
    ASSERT_EQ(fgs_create.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGStateWithPath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("/some/random/path/to/CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "/some/random/path/to/CruiseControl/SomeFGState");

    ASSERT_EQ(fgs_create.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, UnConfiguredFGStateWithSimplePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("/MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());
    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "/SomeFGState");
    ASSERT_EQ(fgs_create.Error(), ara::exec::ExecErrc::kMetaModelError);
}

TEST(T_ARA_EXEC_FunctionGroupState, EmptyFGStatePath)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "/");
    ASSERT_EQ(fgs_create.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroupState, EmptyFGStateName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_create = ara::exec::FunctionGroupState::Create(fg, "");
    ASSERT_EQ(fgs_create.Error(), ara::exec::ExecErrc::kGeneralError);
}

TEST(T_ARA_EXEC_FunctionGroupState, FGStatePathWithEmptyName)
{
    auto fgroup_result = ara::exec::FunctionGroup::Create("/some/random/path/to/CruiseControl");
    ASSERT_TRUE(fgroup_result.HasValue());

    ara::exec::FunctionGroup fg{fgroup_result.Value().short_name};

    auto fgs_result = ara::exec::FunctionGroupState::Create(fg, "/some/random/path/to/CruiseControl/");
    ASSERT_EQ(fgs_result.Error(), ara::exec::ExecErrc::kGeneralError);
}
TEST(T_ARA_EXEC_FunctionGroupState, TestMoveCtorFGState)
{
    auto fgroup_result1 = ara::exec::FunctionGroup::Create("MachineState");
    ASSERT_TRUE(fgroup_result1.HasValue());
    ara::exec::FunctionGroup fg{fgroup_result1.Value().short_name};

    auto fgs_result = ara::exec::FunctionGroupState::Create(fg, "Startup");
    ASSERT_TRUE(fgs_result.HasValue());

    ara::exec::FunctionGroupState fgs1{fgs_result.Value().short_name_fg, fgs_result.Value().short_name_state, fgs_result.Value().parentGroup};

    ASSERT_NO_FATAL_FAILURE(ara::exec::FunctionGroupState fgs2(std::move(fgs1)));
}
