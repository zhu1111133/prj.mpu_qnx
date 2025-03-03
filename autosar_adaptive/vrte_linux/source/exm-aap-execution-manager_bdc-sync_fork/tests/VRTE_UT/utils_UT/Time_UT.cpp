//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// \file      Time_UT.cpp
/// \brief     UTILS Test Cases for Time
/// \copyright Robert Bosch GmbH  2018
/// \author    Pankaj Kumar Misra
/// \version
/// \remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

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
/// @brief   Fixture for unit testing of Time

/// @page Time_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  Time_UT
///      :id: TS_UT_Time
///      :status: accepted
///      :tests: SC_EXM_UTILS
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of Time class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for Time class.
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
    rv= timer1.Set(0);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time= timer1.MSEC_MAX + 1U;
    rv = timer1.Accumulate(other_ms_time)  ;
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
    rv= timer1.Set(0);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time= timer1.USEC_MAX + 1U;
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
    rv= timer1.Set(timer1.MSEC_MAX);
    ASSERT_EQ(rv, StdReturnType::OK);

    uint64_t other_ms_time= timer1.USEC_MAX;
    rv = timer1.AccumulateUs(other_ms_time);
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

} // namespace testing
} // namespace exm
