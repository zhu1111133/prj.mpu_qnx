//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecInstanceAttr_UT.cpp
/// @brief     UTILS Test Cases for ExecInstAttr
/// @copyright Robert Bosch GmbH  2019
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "TestMacros.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "gtest/gtest.h"

#include <grp.h>
#include <pwd.h>

namespace exm
{

namespace testing
{
/// @brief Fixture for ExecInstanceAttr unit testing
///
/// @page ExecInstanceAttr_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ExecInstanceAttr_UT
///      :id: TS_UT_ExecInstanceAttr
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
///
///      **Test Scope**
///
///          This test is focusing on ExecInstanceAttr class.
///
///      **Test Design**
///
///          Google test for ExecInstanceAttr class.
///
///      **Test cases**
///
///      .. doxygenpage:: ExecInstanceAttr_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ExecInstanceAttr_UT
class ExecInstanceAttr_UT : public ::testing::Test
{
protected:
    utils::ExecInstanceAttr inst_attr;

    ExecInstanceAttr_UT()
        : inst_attr() {}
};

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Simple construction/destruction test**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, Creation)
{
    // Simple construction/destruction test.
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test setting the cpu mask to a reasonable value**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetCpuMask_Valid)
{
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_cpumask(1U));
    EXPECT_EQ(inst_attr.get_cpumask(), 1U);
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test setting the cpu mask to zero, which is invalid**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetCpuMask_Zero)
{
    EXPECT_NE(StdReturnType::OK, inst_attr.set_cpumask(0U));
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test setting the cpu mask to all cpus, which is invalid on most testing environments**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetCpuMask_All)
{
    if (utils::NumCores().GetValue() < utils::NumCores::MAX)
    {
        EXPECT_NE(
            StdReturnType::OK,
            inst_attr.set_cpumask(utils::NumCores(utils::NumCores::MAX).ToMask()));
    }
    else
    {
        EXPECT_EQ(
            StdReturnType::OK,
            inst_attr.set_cpumask(utils::NumCores(utils::NumCores::MAX).ToMask()));
    }
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Setting valid scheduling values**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetSched_Valid)
{
    EXPECT_EQ(
        StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO)));
    utils::SchedulingParameters schedulingParameters_FIFO;
    inst_attr.get_SchedulingParameters(schedulingParameters_FIFO);
    EXPECT_NE(schedulingParameters_FIFO.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_FIFO.Get_SchedulingPolicy(), SCHED_FIFO);
    const sched_param* sched_param_FIFO = schedulingParameters_FIFO.Get_SchedulingPriority();
    ASSERT_NE(sched_param_FIFO, nullptr);
    EXPECT_EQ(sched_param_FIFO->sched_priority, sched_get_priority_min(SCHED_FIFO));

    // Round Robin
    EXPECT_EQ(
        StdReturnType::OK, inst_attr.set_sched(SCHED_RR, sched_get_priority_min(SCHED_RR)));

    utils::SchedulingParameters schedulingParameters_RR;
    inst_attr.get_SchedulingParameters(schedulingParameters_RR);
    EXPECT_NE(schedulingParameters_RR.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_RR.Get_SchedulingPolicy(), SCHED_RR);
    const sched_param* sched_param_RR = schedulingParameters_RR.Get_SchedulingPriority();
    ASSERT_NE(sched_param_RR, nullptr);
    EXPECT_EQ(sched_param_RR->sched_priority, sched_get_priority_min(SCHED_RR));

    // Other

    EXPECT_EQ(
        StdReturnType::OK, inst_attr.set_sched(SCHED_OTHER, sched_get_priority_min(SCHED_OTHER)));
    utils::SchedulingParameters schedulingParameters_OTHER;
    inst_attr.get_SchedulingParameters(schedulingParameters_OTHER);
    EXPECT_NE(schedulingParameters_OTHER.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_OTHER.Get_SchedulingPolicy(), SCHED_OTHER);
    const sched_param* sched_param_OTHER = schedulingParameters_OTHER.Get_SchedulingPriority();
    ASSERT_NE(sched_param_OTHER, nullptr);
    EXPECT_EQ(sched_param_OTHER->sched_priority, sched_get_priority_min(SCHED_OTHER));
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Setting invalid scheduling values**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetSched_Invalid)
{
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(420, sched_get_priority_min(SCHED_FIFO)));
    EXPECT_EQ(
        StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) - 1));
    EXPECT_EQ(
        StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_max(SCHED_FIFO) + 1));
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Setting and getting of credentials**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetAndGetCredentials)
{
    inst_attr.set_credentials(123u, 456u);
    EXPECT_EQ(inst_attr.get_uid(), 123u);
    EXPECT_EQ(inst_attr.get_gid(), 456u);
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Setting and getting of SecPolType**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SecPolType)
{
    char foo[utils::MAXSIZE_SECPOL_TYPE_NAME + 2];
    memset(foo, ' ', utils::MAXSIZE_SECPOL_TYPE_NAME + 2);
    foo[utils::MAXSIZE_SECPOL_TYPE_NAME + 1] = '\0';

    EXPECT_TRUE(inst_attr.get_qnx_secpol_type_name().IsEmpty());

    EXPECT_ERR(inst_attr.set_qnx_secpol_type(nullptr));
    EXPECT_TRUE(inst_attr.get_qnx_secpol_type_name().IsEmpty());

    EXPECT_ERR(inst_attr.set_qnx_secpol_type(foo));
    EXPECT_TRUE(inst_attr.get_qnx_secpol_type_name().IsEmpty());

    EXPECT_ERR(inst_attr.set_qnx_secpol_type(""));
    EXPECT_TRUE(inst_attr.get_qnx_secpol_type_name().IsEmpty());

    EXPECT_OK(inst_attr.set_qnx_secpol_type("foo"));
    EXPECT_STREQ(inst_attr.get_qnx_secpol_type_name().AsStr(), "foo");

    EXPECT_ERR(inst_attr.set_qnx_secpol_type(nullptr));
    EXPECT_STREQ(inst_attr.get_qnx_secpol_type_name().AsStr(), "foo");
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copying of ExecInstAttr via copy assignment and copy constructor**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, Copying)
{
    inst_attr.set_cpumask(1u);
    inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO));
    inst_attr.set_credentials(123u, 456u);

    utils::ExecInstanceAttr copied(inst_attr);

    ASSERT_EQ(copied.get_cpumask(), 1U);

    utils::SchedulingParameters schedulingParameters_copied;
    copied.get_SchedulingParameters(schedulingParameters_copied);

    EXPECT_NE(schedulingParameters_copied.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_copied.Get_SchedulingPolicy(), SCHED_FIFO);

    const sched_param* sched_param_copied = schedulingParameters_copied.Get_SchedulingPriority();
    ASSERT_NE(sched_param_copied, nullptr);
    EXPECT_EQ(sched_param_copied->sched_priority, sched_get_priority_min(SCHED_FIFO));

    EXPECT_EQ(copied.get_uid(), 123u);
    EXPECT_EQ(copied.get_gid(), 456u);
    EXPECT_EQ(copied.get_ngroups(), 0);
    EXPECT_TRUE(copied.get_qnx_secpol_type_name().IsEmpty());

    EXPECT_OK(copied.set_qnx_secpol_type("foo"));

    copied = copied;

    ASSERT_EQ(copied.get_cpumask(), 1U);

    utils::SchedulingParameters schedulingParameters_copied_2;
    copied.get_SchedulingParameters(schedulingParameters_copied_2);

    ASSERT_NE(schedulingParameters_copied_2.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_copied_2.Get_SchedulingPolicy(), SCHED_FIFO);
    const sched_param* sched_param_copied_2 = schedulingParameters_copied.Get_SchedulingPriority();
    ASSERT_NE(sched_param_copied_2, nullptr);
    EXPECT_EQ(sched_param_copied_2->sched_priority, sched_get_priority_min(SCHED_FIFO));

    EXPECT_EQ(copied.get_uid(), 123u);
    EXPECT_EQ(copied.get_gid(), 456u);
    EXPECT_EQ(copied.get_ngroups(), 0);
    EXPECT_STREQ(copied.get_qnx_secpol_type_name().AsStr(), "foo");

    utils::ExecInstanceAttr copied2 = copied;

    EXPECT_STREQ(copied2.get_qnx_secpol_type_name().AsStr(), "foo");
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Copying of ExecInstAttr via copy assignment and copy constructor**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, CopyingCredentialsExtended)
{
    uid_t uid_orig = 987;
    gid_t gid_orig = 654;
    gid_t glist_orig[5] = { 11, 22, 33, 44, 55 };
    Integer ngroups_orig = 5;
    inst_attr.set_credentials(uid_orig, gid_orig, ngroups_orig, glist_orig);

    utils::ExecInstanceAttr copied(inst_attr);
    ASSERT_EQ(copied.get_uid(), uid_orig);
    ASSERT_EQ(copied.get_gid(), gid_orig);
    ASSERT_EQ(copied.get_ngroups(), ngroups_orig);
    const gid_t* glist_copied = copied.get_glist().data();

    for (int i = 0; i < ngroups_orig; i++)
    {
        ASSERT_EQ(glist_copied[i], glist_orig[i]);
    }

    copied = copied;

    ASSERT_EQ(copied.get_uid(), uid_orig);
    ASSERT_EQ(copied.get_gid(), gid_orig);
    ASSERT_EQ(copied.get_ngroups(), ngroups_orig);
    const gid_t* glist_copied_2 = copied.get_glist().data();

    for (int i = 0; i < ngroups_orig; i++)
    {
        ASSERT_EQ(glist_copied_2[i], glist_orig[i]);
    }
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Trying to set a nullptr as supplementary group list should not succeed**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, setCredentials_NullptrGlist)
{
    gid_t* glist_nullptr = nullptr;
    ASSERT_NE(StdReturnType::OK, inst_attr.set_credentials(1, 2, 3, glist_nullptr));
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Trying to set a nullptr as supplementary group list should not succeed**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, GetPriorityMinInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMin(-1), -1);
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Trying to get the maximum priority for an invalid scheduling policy**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, GetPriorityMaxInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::GetPriorityMax(-1), -1);
}

} // namespace testing
} // namespace exm
