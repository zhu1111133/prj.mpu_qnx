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
/// @file      Time_UT.cpp
/// @brief     Unit tests for the Time class
/// @author    Pankaj Kumar Misra
//====================================================================================

#include "function_replacement/Time.hpp"
#include "utils/StdReturnType.hpp"
#include "gtest/gtest.h"
#include <stdint.h>
#define private public
#include "utils/Time.hpp"
#include "utils/ResourceGroup.hpp"
#undef private

namespace exm
{
namespace testing
{
/// @brief   Fixture for unit testing of Time and ResourceGroup

/// @page Time_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Time_UT
///      :id: TS_UT_Time
///      :status: accepted
///      :tests: SC_EXM_UTILS
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of Time and ResourceGroup class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for Time and ResourceGroup class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | new_ms_time         | Valid        | [UINT64_MAX + 1 <= 1 <= UINT64_MAX] | | UINT64_MAX + 1: `Set`_                                        |
///         |                     |              |                                     | | 1: `Set`_                                                     |
///         |                     |              |                                     | | UINT64_MAX: `Set`_                                            |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | other_us_time       | Valid        | [UINT64_MAX + 1 <= 1 <= UINT64_MAX] | | UINT64_MAX + 1: `AccumulateUs_WithInvalidArguments`_          |
///         |                     |              |                                     | | 1: `AccumulateUs_WithNewTimeOverUsecMax`_                     |
///         |                     |              |                                     | | UINT64_MAX: `AccumulateUs_WithDataOverflow`_                  |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: Time_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    Time_UT
class Time_UT : public ::testing::Test
{
public:
    /// \brief UTILS Time Test Constructor
    ///
    ///
    Time_UT() {}

    /// \brief UTILS Time Test Destructor
    ///
    ///
    ~Time_UT()
    {
        // intentionally left blank
    }
    /// \brief Component Under Test 1
    utils::Time timer1;
    utils::Time timer2;
    utils::Time otherTimer;
};

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Do nothing. Only call constructor and destructor**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, DoNothing) {}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Initialize timers**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, InitTimer)
{
    ASSERT_EQ(timer1.getUs(), 0);
    ASSERT_EQ(timer2.getUs(), 0);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Now() method**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Now)
{
    StdReturnType rv = StdReturnType::OK;

    rv = timer1.Now();
    ASSERT_EQ(rv, StdReturnType::OK);
    rv = timer2.Now();
    ASSERT_EQ(rv, StdReturnType::OK);
    struct timespec tp;
    ASSERT_EQ(clock_gettime(CLOCK_MONOTONIC, &tp), 0);

    ASSERT_GE(timer2.getMs(), timer1.getMs());
    ASSERT_GE(timer2.getUs(), timer1.getUs());

    long int t2 = timer2.getUs() * 1000; // convert to ns
    long int ts = tp.tv_nsec + tp.tv_sec * 1000000000;
    long int delta = ts - t2;

    ASSERT_GE(delta, 0);
    ASSERT_LE(delta, 50 * 1000 * 1000); // 50us
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Set() method**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Set)
{
    StdReturnType rv = StdReturnType::OK;

    rv = timer1.Set(1);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer1.getMs(), 1);
    ASSERT_EQ(timer1.getUs(), 1000);

    rv = timer1.Set(utils::Time::MSEC_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer1.getMs(), utils::Time::MSEC_MAX);
    ASSERT_EQ(timer1.getUs(), utils::Time::MSEC_MAX * 1000);

    rv = timer1.Set(utils::Time::MSEC_MAX + 1);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test AccumulateMs() method**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AccumulateMs)
{
    StdReturnType rv = StdReturnType::OK;

    rv = timer1.Accumulate(1);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer1.getMs(), 1);
    ASSERT_EQ(timer1.getUs(), 1000);

    rv = timer1.Accumulate(1);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer1.getMs(), 2);
    ASSERT_EQ(timer1.getUs(), 2000);

    rv = timer1.Accumulate(utils::Time::MSEC_MAX);
    ASSERT_NE(rv, StdReturnType::OK);

    rv = timer2.Accumulate(utils::Time::MSEC_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer2.getMs(), utils::Time::MSEC_MAX);
    ASSERT_EQ(timer2.getUs(), 1000 * utils::Time::MSEC_MAX);

    rv = timer2.Accumulate(1);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Accumulate() method**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AccumulateTime)
{
    StdReturnType rv = StdReturnType::OK;

    rv = timer1.Set(1);
    ASSERT_EQ(rv, StdReturnType::OK);
    rv = timer2.Accumulate(timer1);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer2.getMs(), 1);
    ASSERT_EQ(timer2.getUs(), 1000);

    rv = timer2.Accumulate(timer1);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer2.getMs(), 2);
    ASSERT_EQ(timer2.getUs(), 2000);

    rv = timer2.Accumulate(timer2);
    ASSERT_EQ(rv, StdReturnType::OK);
    ASSERT_EQ(timer2.getMs(), 4);
    ASSERT_EQ(timer2.getUs(), 4000);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test RelativeSleep() method**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, NowAndSleep)
{
    ASSERT_EQ(otherTimer.Set(100), StdReturnType::OK);
    ASSERT_EQ(timer1.Now(), StdReturnType::OK);
    ASSERT_EQ(otherTimer.RelativeSleep(), StdReturnType::OK);
    ASSERT_EQ(timer2.Now(), StdReturnType::OK);
    ASSERT_GE(timer2.getUs(), timer1.getUs());

    uint64_t delta = timer2.getMs() - timer1.getMs();
    ASSERT_GE(delta, 100);
    ASSERT_LE(delta, 109);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Accumulate() with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Accumulate_WithInvalidArguments)
{
    StdReturnType rv = StdReturnType::OK;
    rv = timer1.Set(0);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time = timer1.MSEC_MAX + 1U;
    rv = timer1.Accumulate(other_ms_time);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test AccumulateUs() with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AccumulateUs_WithInvalidArguments)
{
    StdReturnType rv = StdReturnType::OK;
    rv = timer1.Set(0);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time = timer1.USEC_MAX + 1U;
    rv = timer1.AccumulateUs(other_ms_time);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test AccumulateUs() with data overflow**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AccumulateUs_WithDataOverflow)
{
    StdReturnType rv = StdReturnType::OK;
    rv = timer1.Set(timer1.MSEC_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time = timer1.USEC_MAX;
    rv = timer1.AccumulateUs(other_ms_time);
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test AccumulateUs() with new_us_time over USEC_MAX**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AccumulateUs_WithNewTimeOverUsecMax)
{
    timer1.m_microSec = timer1.USEC_MAX;

    uint64_t other_ms_time = 1;
    StdReturnType rv = timer1.AccumulateUs(other_ms_time);
    ASSERT_EQ(rv, StdReturnType::INVALID_STATE);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test exm::utils::ResourceGroup::SetResourceGroupName with nullptr**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Invalid_SetResourceGroupName)
{
    StdReturnType rv = StdReturnType::OK;
    exm::utils::ResourceGroup resource;
    rv = resource.SetResourceGroupName(nullptr);
    EXPECT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to exm::utils::ResourceGroup::SetResourceGroupName**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Check_SetResourceGroupName)
{
    StdReturnType rv = StdReturnType::OK;
    exm::utils::ResourceGroup resource;
    rv = resource.SetResourceGroupName("MachineResourceGroup");
    EXPECT_EQ(rv, StdReturnType::OK);

    EXPECT_EQ(resource.HasName("MachineResourceGroup"), true);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to make sure that exm::utils::ResourceGroup(constResourceGroup&other) execution is successful **.
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Check_ArgumentsConstructor)
{
    StdReturnType rv = StdReturnType::OK;
    exm::utils::ResourceGroup resource;
    rv = resource.SetResourceGroupName("MachineResourceGroup");
    EXPECT_EQ(rv, StdReturnType::OK);
    exm::utils::ResourceGroup resource2(resource);

    EXPECT_EQ(resource2.HasName("MachineResourceGroup"), true);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to exm::utils::ResourceGroup::SetResourceBudget and assignment operator**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, Check_SetResourceBudgetAndAssignmentOperator)
{
    exm::utils::ResourceGroup resource, resourceCopy;
    uint8_t min_guarantee_param = 10, max_budget_param = 100;

    resource.SetResourceBudget(min_guarantee_param, max_budget_param);
    EXPECT_EQ(resource.min_guarantee, min_guarantee_param);
    EXPECT_EQ(resource.max_budget, max_budget_param);

    resource.SetResourceGroupId(static_cast<ResourceGroupId>(2));
    EXPECT_EQ(resource.resGrpId, static_cast<ResourceGroupId>(2));

    resourceCopy = resource;

    EXPECT_EQ(resource.resGrpId, resourceCopy.resGrpId);
    EXPECT_EQ(resource.min_guarantee, resourceCopy.min_guarantee);
    EXPECT_EQ(resource.max_budget, resourceCopy.max_budget);
}

/// @page Time_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Assigning same object for increasing coverage**
///
/// @endverbatim
/// @}
TEST_F(Time_UT, AssigningSameTimeObject)
{
    utils::Time time;
    time = time;
}

} // namespace testing
} // namespace exm
