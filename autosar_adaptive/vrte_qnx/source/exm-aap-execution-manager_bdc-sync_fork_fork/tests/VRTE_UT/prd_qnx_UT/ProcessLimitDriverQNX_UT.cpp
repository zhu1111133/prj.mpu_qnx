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
/// @file      ProcessLimitDriverQNX_UT.cpp
/// @brief     Unit tests for the ProcessLimitDriverQNX class
/// @author    Yohan Pistor
//====================================================================================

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
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of ProcessLimitDriverQNX_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ProcessLimitDriverQNX_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessLimitDriverQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessLimitDriverQNX_UT
class ProcessLimitDriverQNX_UT : public ::testing::Test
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
        // backup the rlimit values.
        defaultCpuLimit = GetLimit(RLIMIT_CPU);
        defaultHeapLimit = GetLimit(RLIMIT_DATA);
        defaultASLimit = GetLimit(RLIMIT_AS);
        ASSERT_NE(defaultCpuLimit, 0);
        ASSERT_NE(defaultHeapLimit, 0);
        ASSERT_NE(defaultASLimit, 0);

        // RLIMIT_STACK is not supported in prd_qnx. Uncomment it if it's supported.
        // defaultStackLimit = GetLimit(RLIMIT_STACK);
        // ASSERT_NE(defaultStackLimit, 0);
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
        // restore the rlimit values.
        ASSERT_EQ(SetLimit(RLIMIT_CPU, defaultCpuLimit), 0);
        ASSERT_EQ(SetLimit(RLIMIT_DATA, defaultHeapLimit), 0);
        ASSERT_EQ(SetLimit(RLIMIT_AS, defaultASLimit), 0);

        // RLIMIT_STACK is not supported in prd_qnx. Uncomment it if it's supported.
        // ASSERT_EQ(SetLimit(RLIMIT_STACK, defaultStackLimit),0);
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

        if (getrlimit(limit_type, &limits) != 0)
        {
            return 0;
        }

        return limits.rlim_max;
    }

    prd::ProcessLimitDriver rlimitDriver; // unit under test
    utils::ProcessLimits plimits;
    const uint32_t cpu_limit = 5U;
    const uint32_t stack_limit = 2222222U;
    const uint32_t heap_limit = 3333333U;
    const uint32_t as_limit = 4444444U;

    uint32_t defaultCpuLimit = 0;
    uint32_t defaultStackLimit = 0;
    uint32_t defaultHeapLimit = 0;
    uint32_t defaultASLimit = 0;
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
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::CPU, cpu_limit)), StdReturnType::OK);
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE, as_limit)), StdReturnType::OK);
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::HEAP, heap_limit)), StdReturnType::OK);
    // Stack settings are ignored
    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::STACK, stack_limit)), StdReturnType::OK);

    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::OK);

    ASSERT_EQ(GetLimit(RLIMIT_CPU), cpu_limit);
    ASSERT_EQ(GetLimit(RLIMIT_AS), as_limit);
    ASSERT_EQ(GetLimit(RLIMIT_DATA), heap_limit);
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

    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::OK);

    ASSERT_EQ(GetLimit(RLIMIT_CPU), curr_cpu_limit);
    ASSERT_EQ(GetLimit(RLIMIT_AS), curr_as_limit);
    ASSERT_EQ(GetLimit(RLIMIT_DATA), curr_heap_limit);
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

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::CPU, cpu_limit)), StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_CPU), curr_cpu_limit);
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

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::ADDRESSSPACE, as_limit)), StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_AS), curr_as_limit);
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

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::HEAP, heap_limit)), StdReturnType::OK);

    FailSetRlimitIn(1);
    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);

    ASSERT_EQ(GetLimit(RLIMIT_DATA), curr_heap_limit);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for SetProcessLimits w/ configured Heap limit and setting limit(zero) is ignored**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, SetProcessLimitsHeapZeroIgnored)
{
    uint32_t curr_heap_limit = GetLimit(RLIMIT_DATA);

    ASSERT_EQ(plimits.PushLimit(utils::ProcessLimit(utils::ProcessLimit::LimitType::HEAP, 0)), StdReturnType::OK);

    ASSERT_EQ(rlimitDriver.SetProcessLimits(plimits), StdReturnType::OK);

    ASSERT_EQ(GetLimit(RLIMIT_DATA), curr_heap_limit);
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
    ASSERT_EQ(SetLimit(RLIMIT_CPU, cpu_limit), 0);
    ASSERT_EQ(SetLimit(RLIMIT_AS, as_limit), 0);
    ASSERT_EQ(SetLimit(RLIMIT_DATA, heap_limit), 0);

    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits), StdReturnType::OK);

    StdReturnType rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::CPU, limitValue);

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, cpu_limit);

    rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::ADDRESSSPACE, limitValue);

    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(limitValue, as_limit);

    rv = plimits.GetLimitByType(utils::ProcessLimit::LimitType::HEAP, limitValue);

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
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits), StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetRLimit(Stack) fails (not support case)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetRLimitStackFails)
{
    auto result = rlimitDriver.GetRLimit(plimits, utils::ProcessLimit::LimitType::STACK);
    ASSERT_EQ(result, StdReturnType::GENERAL_ERROR);
}

/// @page ProcessLimitDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for GetRLimit fails (2nd push fails)**
///
/// @endverbatim
/// @}
TEST_F(ProcessLimitDriverQNX_UT, GetRLimitPushFails)
{
    ASSERT_EQ(SetLimit(RLIMIT_CPU, cpu_limit), 0);
    ASSERT_EQ(SetLimit(RLIMIT_AS, as_limit), 0);
    ASSERT_EQ(SetLimit(RLIMIT_DATA, heap_limit), 0);

    ASSERT_EQ(rlimitDriver.GetProcessLimits(plimits), StdReturnType::OK);
    // 2nd push fails
    ASSERT_NE(rlimitDriver.GetProcessLimits(plimits), StdReturnType::OK);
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
    ASSERT_ERR(rlimitDriver.MapProcessLimitTypeToRlimitType(static_cast<utils::ProcessLimit::LimitType>(-1), rlimit_type));
}

} // namespace testing
} // namespace exm
