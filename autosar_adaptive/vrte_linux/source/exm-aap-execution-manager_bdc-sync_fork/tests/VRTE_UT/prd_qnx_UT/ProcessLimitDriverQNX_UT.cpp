//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      ProcessLimitDriverQNX_UT.cpp
 *  \brief
 *  \copyright Robert Bosch GmbH  2020
 *  \author    Yohan Pistor
 *  \version
 */

#include "gtest/gtest.h"
#define private public

#include "prd/ProcessLimitDriver.hpp"
#include "TestMacros.hpp"
#include "function_replacement/RLimit.hpp"

#include <sys/resource.h>

namespace exm
{
namespace testing
{


/// @brief   Fixture for unit testing of ProcessLimitDriverQNX_UT

/// @page ProcessLimitDriverQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessLimitDriverQNX_UT
///      :id: TS_UT_ProcessLimitDriverQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessLimitDriverQNX_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ProcessLimitDriverQNX_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessLimitDriverQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessLimitDriverQNX_UT
class ProcessLimitDriverQNX_UT: public ::testing::Test
{
public:

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
    }

    int SetLimit(uint32_t limit_type, uint32_t limit_value)
    {
        rlimit limits;

        limits.rlim_max = limit_value;
        limits.rlim_cur = limit_value;

        return setrlimit(limit_type, &limits);
    }

    uint32_t GetLimit(uint32_t limit_type)
    {
        rlimit limits;

        if(getrlimit(limit_type, &limits) != 0)
        {
            return 0;
        }

        return limits.rlim_max;
    }

    prd::ProcessLimitDriver rlimitDriver;   // unit under test
    utils::ProcessLimits plimits;
    const uint32_t cpu_limit = 5U;
    const uint32_t stack_limit = 222222U;
    const uint32_t heap_limit = 333333U;
    const uint32_t as_limit = 444444U;
};

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/ all process limits configured (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimits)
{
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::CPU,cpu_limit)),StdReturnType::OK);
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE,as_limit)),StdReturnType::OK);
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::HEAP,heap_limit)),StdReturnType::OK);

    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits),StdReturnType::OK);

    ASSERT_EQ(GetLimit(RLIMIT_CPU),cpu_limit);
    ASSERT_EQ(GetLimit(RLIMIT_AS),as_limit);
    ASSERT_EQ(GetLimit(RLIMIT_DATA),heap_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/o configured process limits (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimitsNoConfig)
{
    uint32_t curr_cpu_limit = GetLimit(RLIMIT_CPU);
    uint32_t curr_as_limit = GetLimit(RLIMIT_AS);
    uint32_t curr_heap_limit = GetLimit(RLIMIT_DATA);

    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits),StdReturnType::OK);

    ASSERT_EQ(GetLimit(RLIMIT_CPU),curr_cpu_limit);
    ASSERT_EQ(GetLimit(RLIMIT_AS),curr_as_limit);
    ASSERT_EQ(GetLimit(RLIMIT_DATA),curr_heap_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/ configured CPU limit and setting limit fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimitsCpuFails)
{
    uint32_t curr_cpu_limit = GetLimit(RLIMIT_CPU);

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::CPU,cpu_limit)),StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_CPU),curr_cpu_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/ configured AS limit and setting limit fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimitsAsFails)
{
    uint32_t curr_as_limit = GetLimit(RLIMIT_AS);

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE,as_limit)),StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_AS),curr_as_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/ configured Heap limit and setting limit fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimitsHeapFails)
{
    uint32_t curr_heap_limit = GetLimit(RLIMIT_DATA);

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::HEAP,heap_limit)),StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_DATA),curr_heap_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetProcessLimits (good case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetProcessLimits)
{
    utils::ProcessLimit::LimitValue limitValue;
    ASSERT_EQ(SetLimit(RLIMIT_CPU,cpu_limit),0);
    ASSERT_EQ(SetLimit(RLIMIT_AS,as_limit),0);
    ASSERT_EQ(SetLimit(RLIMIT_DATA,heap_limit),0);

    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits),StdReturnType::OK);

    StdReturnType rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, cpu_limit);

    rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, as_limit);

    rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue) ;

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, heap_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetProcessLimits and getting CPU limits fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetProcessLimitsCpuFails)
{
    FailGetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetProcessLimits and getting AS limits fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetProcessLimitsAsFails)
{
    FailGetRlimitIn(2);
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetProcessLimits and getting Heap limits fails (bad case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetProcessLimitsHeapFails)
{
    FailGetRlimitIn(3);
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits),StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for MapProcessLimitTypeToRlimitType with unknown limit type**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, MapProcessLimitTypeToRlimitTypeUnknownType)
{
    int32_t rlimit_type;
    ASSERT_ERR(rlimitDriver.MapProcessLimitTypeToRlimitType(static_cast<utils::ProcessLimit::LimitType>(-1),rlimit_type));
}


}   // testing
}   // exm
