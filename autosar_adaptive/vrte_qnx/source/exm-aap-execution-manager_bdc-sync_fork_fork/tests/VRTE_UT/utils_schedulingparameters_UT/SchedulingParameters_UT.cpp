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
//
/// @file      SchedulingParameters_UT.cpp
/// @brief     Unit tests for SchedulingParameters class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "gtest/gtest.h"
#include "MockPosix.hpp"
#include "utils/SchedulingParameters.hpp"
#include "UnmockPosix.hpp"

namespace exm
{
namespace testing
{
/// @brief Fixture for NumCores unit testing
///
/// @page SchedulingParameters_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SchedulingParameters_UT
///      :id: TS_UT_SchedulingParameters
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Scope**
///
///         This test is focusing on NumCores class.
///
///      **Test Design**
///
///         Google test for NumCores class.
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
///      .. doxygenpage:: NumCores_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    SchedulingParameters_UT
class SchedulingParameters_UT : public ::testing::Test
{
    void SetUp() override
    {
        mock_posix = new MockPosix();
    }
    
    void TearDown() override
    {
        delete mock_posix;
        mock_posix = nullptr;
    }
};

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: GetPriorityMin returns SCHED_RR_MIN**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetPriorityMin_SCHED_RR)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMin(SCHED_RR), 1);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Trying to set a nullptr as supplementary group list should not succeed**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetPriorityMinInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMin(-1), -1);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Trying to get the maximum priority for an invalid scheduling policy**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetPriorityMaxInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMax(-1), -1);
}

#ifdef __QNX__
/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the maximum priority for a valid scheduling policy QNX OS**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetPriorityMax)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMax(2), 255);
}
#else
/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get the maximum priority for a valid scheduling policy Linux OS**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetPriorityMax)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMax(2), 99);
}
#endif

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy assignment operator**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, CopyAssignmentOperator)
{
    utils::SchedulingParameters a;
    a.Set_SchedulingParameters(SCHED_FIFO, 1);
    utils::SchedulingParameters b;
    b.Set_SchedulingParameters(SCHED_OTHER, 2);

    a = b;

    EXPECT_EQ(a.Get_SchedulingPolicy(), SCHED_OTHER);
    EXPECT_EQ(a.Get_SchedulingPriority()->sched_priority, 2);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copy itself with copy assignment operator**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, CopyOperatorItself)
{
    utils::SchedulingParameters schedulingParameters;
    schedulingParameters.Set_SchedulingParameters(SCHED_FIFO, 1);

    schedulingParameters = schedulingParameters;

    EXPECT_EQ(schedulingParameters.Get_SchedulingPolicy(), SCHED_FIFO);

    const sched_param* sched_param = schedulingParameters.Get_SchedulingPriority();
    ASSERT_NE(sched_param, nullptr);
    ASSERT_EQ(sched_param->sched_priority, 1);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetSchedulingParameters boundary test with MAX value**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetSchedulingParameters_BoundaryMAX)
{
    int policy = INT_MAX;
    int priority = INT_MAX;
    utils::SchedulingParameters schedulingParameters;
    schedulingParameters.Set_SchedulingParameters(policy, priority);

    EXPECT_EQ(schedulingParameters.Get_SchedulingPolicy(), static_cast<Integer>(INT_MAX));

    const sched_param* sched_param = schedulingParameters.Get_SchedulingPriority();
    ASSERT_NE(sched_param, nullptr);
    ASSERT_EQ(sched_param->sched_priority, INT_MAX);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetSchedulingParameters boundary test with MIN value**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetSchedulingParameters_BoundaryMIN)
{
    int policy = INT_MIN;
    int priority = INT_MIN;
    utils::SchedulingParameters schedulingParameters;
    schedulingParameters.Set_SchedulingParameters(policy, priority);

    EXPECT_EQ(schedulingParameters.Get_SchedulingPolicy(), static_cast<Integer>(INT_MIN));

    const sched_param* sched_param = schedulingParameters.Get_SchedulingPriority();
    ASSERT_NE(sched_param, nullptr);
    ASSERT_EQ(sched_param->sched_priority, INT_MIN);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check invalid scheduling priority**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetInvalidSchedulingPriority)
{
    utils::SchedulingParameters schedulingParameters;

    ASSERT_EQ(schedulingParameters.isValidSchedulingParameters(SCHED_FIFO, -1), false);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: isValidSchedulingParameters returns true**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, IsValidSchedulingParameters)
{
    utils::SchedulingParameters schedulingParameters;

    ASSERT_EQ(schedulingParameters.isValidSchedulingParameters(SCHED_FIFO, 10), true);
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get max and minimum of scheduling priority for SCHED_OTHER**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, GetSchedulingPriority)
{
    utils::SchedulingParameters schedulingParameters;

    ASSERT_EQ(schedulingParameters.GetPriorityMin(SCHED_OTHER), sched_get_priority_min(SCHED_OTHER));
    ASSERT_EQ(schedulingParameters.GetPriorityMax(SCHED_OTHER), sched_get_priority_max(SCHED_OTHER));
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetDefault returns GENERAL_ERROR**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetInvalidDefault)
{
    utils::SchedulingParameters schedulingParameters;
    EXPECT_CALL(*mock_posix, PthreadGetSchedParam(::testing::_,::testing::_,::testing::_))
        .WillOnce(::testing::Return(1));
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, schedulingParameters.SetDefault());
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetDefault returns INVALID_ARGUMENTS**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetDefault_InvalidArguments)
{
    utils::SchedulingParameters schedulingParameters;
    EXPECT_CALL(*mock_posix, PthreadGetSchedParam(::testing::_,::testing::_,::testing::_))
        .WillOnce(::testing::Return(0));
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, schedulingParameters.SetDefault());
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetDefault returns OK**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, SetDefault_Ok)
{
    utils::SchedulingParameters schedulingParameters;
    int* policy = new int(1);
    struct sched_param param;
    param.sched_priority = 10;
    EXPECT_CALL(*mock_posix, PthreadGetSchedParam(::testing::_,::testing::_,::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgPointee<1>(*policy),
            ::testing::SetArgPointee<2>(param),
            ::testing::Return(0)));

    ASSERT_EQ(StdReturnType::OK, schedulingParameters.SetDefault());
}

/// @page SchedulingParameters_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IsSchedulingConfigured returns false**
///
/// @endverbatim
/// @}
TEST_F(SchedulingParameters_UT, IsSchedulingConfigured)
{
    utils::SchedulingParameters schedulingParameters;
    EXPECT_EQ(schedulingParameters.IsSchedulingConfigured(), false);
}

} // namespace testing
} // namespace exm
