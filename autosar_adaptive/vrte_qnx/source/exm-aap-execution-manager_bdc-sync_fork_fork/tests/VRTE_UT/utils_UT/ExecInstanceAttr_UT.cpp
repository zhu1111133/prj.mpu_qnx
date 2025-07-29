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

/// @file      ExecInstanceAttr_UT.cpp
/// @brief     UTILS Test Cases for ExecInstAttr
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Christopher Serr
/// @remarks   to be changed by user: no <BR>
///            platform dependent:    no
///

#include "TestMacros.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "function_replacement/Thread.hpp"
#include "gtest/gtest.h"

#include <grp.h>
#include <pwd.h>

namespace exm
{

namespace testing
{
/// @brief Fixture for ExecInstanceAttr and SchedulingParameters unit testing
///
/// @page ExecInstanceAttr_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ExecInstanceAttr_UT
///      :id: TS_UT_ExecInstanceAttr
///      :status: accepted
///      :tests:
///         SC_EXM_THCLT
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
///         This test is focusing on ExecInstanceAttr and SchedulingParameters class.
///
///      **Test Design**
///
///         Google test for ExecInstanceAttr and SchedulingParameters class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | mask                | Valid        | [-1 <= 1 <= UINT32_MAX]          | | -1: `SetCpuMask_BoundaryMIN`_                                 |
///         |                     |              |                                  | | 1: `SetCpuMask_Valid`_                                        |
///         |                     |              |                                  | | UINT32_MAX: `SetCpuMask_BoundaryMAX`_                         |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | policy,             | Valid        | [INT_MIN <= 1 <= INT_MAX]        | | INT_MIN: `SetSchedulingParameters_BoundaryMIN`_               |
///         | priority            |              |                                  | | 0: `CopyOperatorItself`_                                      |
///         |                     |              |                                  | | INT_MAX: `SetSchedulingParameters_BoundaryMAX`_               |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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

    ExecInstanceAttr_UT() : inst_attr() {}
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
/// **Test case: SetCpuMask boundary test with MAX value**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetCpuMask_BoundaryMAX)
{
    uint32_t mask = UINT32_MAX;

    EXPECT_EQ(StdReturnType::INVALID_ARGUMENTS, inst_attr.set_cpumask(mask));
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: SetCpuMask boundary test with MAX value**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetCpuMask_BoundaryMIN)
{
    uint32_t mask = -1;

    EXPECT_EQ(StdReturnType::INVALID_ARGUMENTS, inst_attr.set_cpumask(mask));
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
/// **Test case: Test clear the cpu mask**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, Clear_CpuMask)
{
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_cpumask(1U));
    inst_attr.clear_cpumask();
    ASSERT_EQ(inst_attr.get_cpumask(), 0U);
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
        EXPECT_NE(StdReturnType::OK, inst_attr.set_cpumask(utils::NumCores(utils::NumCores::MAX).ToMask()));
    }
    else
    {
        EXPECT_EQ(StdReturnType::OK, inst_attr.set_cpumask(utils::NumCores(utils::NumCores::MAX).ToMask()));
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
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO)));
    utils::SchedulingParameters schedulingParameters_FIFO;
    inst_attr.get_SchedulingParameters(schedulingParameters_FIFO);
    EXPECT_NE(schedulingParameters_FIFO.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_FIFO.Get_SchedulingPolicy(), SCHED_FIFO);
    const sched_param* sched_param_FIFO = schedulingParameters_FIFO.Get_SchedulingPriority();
    ASSERT_NE(sched_param_FIFO, nullptr);
    EXPECT_EQ(sched_param_FIFO->sched_priority, sched_get_priority_min(SCHED_FIFO));

    // Round Robin
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(SCHED_RR, sched_get_priority_min(SCHED_RR)));

    utils::SchedulingParameters schedulingParameters_RR;
    inst_attr.get_SchedulingParameters(schedulingParameters_RR);
    EXPECT_NE(schedulingParameters_RR.IsSchedulingConfigured(), false);
    EXPECT_EQ(schedulingParameters_RR.Get_SchedulingPolicy(), SCHED_RR);
    const sched_param* sched_param_RR = schedulingParameters_RR.Get_SchedulingPriority();
    ASSERT_NE(sched_param_RR, nullptr);
    EXPECT_EQ(sched_param_RR->sched_priority, sched_get_priority_min(SCHED_RR));

    // Other

    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(SCHED_OTHER, sched_get_priority_min(SCHED_OTHER)));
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
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) - 1));
    EXPECT_EQ(StdReturnType::OK, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_max(SCHED_FIFO) + 1));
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
    EXPECT_EQ(inst_attr.IsSecureIdConfigured(), true);
}
/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Setting and getting and clearing of uid , gid**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, SetAndGetAndClearCredentials)
{
    inst_attr.set_credentials(123u, 456u);
    EXPECT_EQ(inst_attr.get_uid(), 123u);
    EXPECT_EQ(inst_attr.get_gid(), 456u);
    EXPECT_EQ(inst_attr.IsSecureIdConfigured(), true);
    inst_attr.clear_credentials();
    EXPECT_EQ(inst_attr.get_uid(), 0u);
    EXPECT_EQ(inst_attr.get_gid(), 0u);
    EXPECT_EQ(inst_attr.IsSecureIdConfigured(), false);
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test clear supplementary group**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, ClearSupplementaryGroupe)
{
    utils::ExecInstanceAttr copied(inst_attr);
    uid_t uid_orig = 987;
    gid_t gid_orig = 654;
    gid_t glist_orig[5] = {11, 22, 33, 44, 55};
    Integer ngroups_orig = 5;
    inst_attr.set_credentials(uid_orig, gid_orig, ngroups_orig, glist_orig);
    inst_attr.clear_supplementary_group();
    ASSERT_NE(copied.get_ngroups(), ngroups_orig);
}

/// @page ExecInstanceAttr_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: clear SecPolType**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, ClearSecPolType)
{
    EXPECT_OK(inst_attr.set_qnx_secpol_type("foo"));
    EXPECT_OK(inst_attr.clear_qnx_secpol_type());
    EXPECT_STRNE(inst_attr.get_qnx_secpol_type_name().AsStr(), "foo");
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
/// **Test case: clear and get process limit**
///
/// @endverbatim
/// @}
TEST_F(ExecInstanceAttr_UT, ClearProcessLimit)
{
    utils::ProcessLimits plimits;
    utils::ProcessLimit::LimitValue limitValue = 0U;
    const utils::ProcessLimit plimit(utils::ProcessLimit::LimitType::STACK, 1);
    inst_attr.SetProcessLimit(plimit);
    inst_attr.ClearProcessLimit();
    plimits = inst_attr.GetProcessLimits();
    plimits.GetLimitByType(utils::ProcessLimit::LimitType::STACK, limitValue);
    ASSERT_NE(limitValue, 1);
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
    gid_t glist_orig[5] = {11, 22, 33, 44, 55};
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

} // namespace testing
} // namespace exm
