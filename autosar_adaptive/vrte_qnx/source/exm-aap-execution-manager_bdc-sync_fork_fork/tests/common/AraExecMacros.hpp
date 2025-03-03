//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

/// @file       AraExecMacros.hpp
/// @brief      Macros for Tests
/// @copyright  2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author     Arnaud Riess

#ifndef COMMON_ARAEXECMACROS_HPP_INCLUDED
#define COMMON_ARAEXECMACROS_HPP_INCLUDED

#include "gtest/gtest.h"
#include "ara/exec/execution_client.h"

#define TEST_REPORT_STATE_OK(state)                                                  \
    do                                                                               \
    {                                                                                \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        if (!result.HasValue())                                                      \
        {                                                                            \
            TEST_FAILED("client.ReportExecutionState() failed");                     \
        }                                                                            \
    } while (false)

#define TEST_REPORT_STATE_NOK(state)                                                 \
    do                                                                               \
    {                                                                                \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        if (result.HasValue())                                                       \
        {                                                                            \
            TEST_FAILED("client.ReportExecutionState() hasl value");                 \
        }                                                                            \
    } while (false)

#define EXPECT_REPORT_STATE_OK(state)                                                \
    do                                                                               \
    {                                                                                \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        ASSERT_EQ(result.HasValue(), true);                                          \
    } while (false)

#define EXPECT_REPORT_STATE_NOK(state)                                               \
    do                                                                               \
    {                                                                                \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        ASSERT_EQ(result.HasValue(), false);                                         \
    } while (false)
