//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file       AraExecMacros.hpp
/// @brief      Macros for Tests
/// @copyright  Robert Bosch GmbH  2019
/// @author     Arnaud Riess

#ifndef COMMON_ARAEXECMACROS_HPP_INCLUDED
#define COMMON_ARAEXECMACROS_HPP_INCLUDED

#include "gtest/gtest.h"
#include "ara/exec/execution_client.h"

#ifndef EXM_AR_VERSION_R1810
#define EXM_AR_VERSION_R1810 0
#endif

#ifndef EXM_AR_VERSION_R1911
#define EXM_AR_VERSION_R1911 0
#endif

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif

#if (EXM_AR_VERSION_R1810 == 1)

#define TEST_REPORT_STATE_OK(state)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        ara::exec::ExecutionClient client;                                                                             \
        if (client.ReportExecutionState(ara::exec::ExecutionState::state) != ara::exec::ExecutionReturnType::kSuccess) \
        {                                                                                                              \
            TEST_FAILED("client.ReportExecutionState() failed");                                                       \
        }                                                                                                              \
    } while (false)

#define TEST_REPORT_STATE_NOK(state)                                                                                    \
    do                                                                                                                 \
    {                                                                                                                  \
        ara::exec::ExecutionClient client;                                                                             \
        if (client.ReportExecutionState(ara::exec::ExecutionState::state) == ara::exec::ExecutionReturnType::kSuccess) \
        {                                                                                                              \
            TEST_FAILED("client.ReportExecutionState() wrongly succeeded");                                            \
        }                                                                                                              \
    } while (false)

#define EXPECT_REPORT_STATE_OK(state)                                                                                       \
    do                                                                                                                      \
    {                                                                                                                       \
        ara::exec::ExecutionClient client;                                                                                  \
        ASSERT_EQ(client.ReportExecutionState(ara::exec::ExecutionState::state), ara::exec::ExecutionReturnType::kSuccess); \
    } while (false)

#define EXPECT_REPORT_STATE_NOK(state)                                                                                      \
    do                                                                                                                      \
    {                                                                                                                       \
        ara::exec::ExecutionClient client;                                                                                  \
        ASSERT_NE(client.ReportExecutionState(ara::exec::ExecutionState::state), ara::exec::ExecutionReturnType::kSuccess); \
    } while (false)

#elif (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)

#define TEST_REPORT_STATE_OK(state)                                                         \
    do                                                                                      \
    {                                                                                       \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        if (!result.HasValue())                                                             \
        {                                                                                   \
            TEST_FAILED("client.ReportExecutionState() failed");                            \
        }                                                                                   \
    } while (false)

#define TEST_REPORT_STATE_NOK(state)                                                        \
    do                                                                                      \
    {                                                                                       \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        if (result.HasValue())                                                              \
        {                                                                                   \
            TEST_FAILED("client.ReportExecutionState() hasl value");                        \
        }                                                                                   \
    } while (false)

#define EXPECT_REPORT_STATE_OK(state)                                                       \
    do                                                                                      \
    {                                                                                       \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        ASSERT_EQ(result.HasValue(), true);                                                 \
    } while (false)

#define EXPECT_REPORT_STATE_NOK(state)                                                      \
    do                                                                                      \
    {                                                                                       \
        ara::exec::ExecutionClient client;                                           \
        auto result = client.ReportExecutionState(ara::exec::ExecutionState::state); \
        ASSERT_EQ(result.HasValue(), false);                                                \
    } while (false)

#endif

#endif
