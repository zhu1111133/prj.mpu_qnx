#include "TestMacros.hpp"
#include "utils/ExecInstanceAttr.hpp"
#include "function_replacement/Thread.hpp"
#include "gtest/gtest.h"

#include <grp.h>
#include <pwd.h>

namespace prd
{

namespace testing
{
class UTILS_ExecInstAttr : public ::testing::Test
{
protected:
    utils::ExecInstanceAttr inst_attr;
    ~UTILS_ExecInstAttr() noexcept override
    {
    } 
    UTILS_ExecInstAttr()
        : inst_attr() {}
};

TEST_F(UTILS_ExecInstAttr, SetCpuMask_Valid)
{
    inst_attr.set_cpumask(1U);
    inst_attr.get_cpumask();
}

TEST_F(UTILS_ExecInstAttr, get_process_limits)
{
    inst_attr.get_process_limits();
}

TEST_F(UTILS_ExecInstAttr, SetCpuMask_Zero)
{
    EXPECT_NE(true, inst_attr.set_cpumask(0U));
}

TEST_F(UTILS_ExecInstAttr, SetSched_Valid)
{
    EXPECT_EQ(true, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO)));
    utils::SchedulingParameters schedulingParameters_FIFO;
    inst_attr.get_scheduling_parameters(schedulingParameters_FIFO);
    EXPECT_NE(schedulingParameters_FIFO.is_scheduling_configured(), false);
    EXPECT_EQ(schedulingParameters_FIFO.get_scheduling_policy(), SCHED_FIFO);
    const sched_param* sched_param_FIFO = schedulingParameters_FIFO.get_scheduling_priority();
    ASSERT_NE(sched_param_FIFO, nullptr);
    EXPECT_EQ(sched_param_FIFO->sched_priority, sched_get_priority_min(SCHED_FIFO));

    // Round Robin
    EXPECT_EQ(true, inst_attr.set_sched(SCHED_RR, sched_get_priority_min(SCHED_RR)));

    utils::SchedulingParameters schedulingParameters_RR;
    inst_attr.get_scheduling_parameters(schedulingParameters_RR);
    EXPECT_NE(schedulingParameters_RR.is_scheduling_configured(), false);
    EXPECT_EQ(schedulingParameters_RR.get_scheduling_policy(), SCHED_RR);
    const sched_param* sched_param_RR = schedulingParameters_RR.get_scheduling_priority();
    ASSERT_NE(sched_param_RR, nullptr);
    EXPECT_EQ(sched_param_RR->sched_priority, sched_get_priority_min(SCHED_RR));

    // Other

    EXPECT_EQ(true, inst_attr.set_sched(SCHED_OTHER, sched_get_priority_min(SCHED_OTHER)));
    utils::SchedulingParameters schedulingParameters_OTHER;
    inst_attr.get_scheduling_parameters(schedulingParameters_OTHER);
    EXPECT_NE(schedulingParameters_OTHER.is_scheduling_configured(), false);
    EXPECT_EQ(schedulingParameters_OTHER.get_scheduling_policy(), SCHED_OTHER);
    const sched_param* sched_param_OTHER = schedulingParameters_OTHER.get_scheduling_priority();
    ASSERT_NE(sched_param_OTHER, nullptr);
    EXPECT_EQ(sched_param_OTHER->sched_priority, sched_get_priority_min(SCHED_OTHER));
}

TEST_F(UTILS_ExecInstAttr, SetSched_Invalid)
{
    EXPECT_NE(true, inst_attr.set_sched(420, sched_get_priority_min(SCHED_FIFO)));
    EXPECT_NE(true, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO) - 1));
    EXPECT_NE(true, inst_attr.set_sched(SCHED_FIFO, sched_get_priority_max(SCHED_FIFO) + 1));
}

TEST_F(UTILS_ExecInstAttr, SetAndGetCredentials)
{
    inst_attr.set_credentials(123u, 456u);
    EXPECT_EQ(inst_attr.get_uid(), 123u);
    EXPECT_EQ(inst_attr.get_gid(), 456u);
}

TEST_F(UTILS_ExecInstAttr, Copying)
{
    inst_attr.set_cpumask(1u);
    inst_attr.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO));
    inst_attr.set_credentials(123u, 456u);

    utils::ExecInstanceAttr copied;

    copied.set_cpumask(inst_attr.get_cpumask());
    copied.set_sched(SCHED_FIFO, sched_get_priority_min(SCHED_FIFO));
    copied.set_credentials(123u, 456u);

    copied.get_cpumask();

    utils::SchedulingParameters schedulingParameters_copied;
    copied.get_scheduling_parameters(schedulingParameters_copied);

    EXPECT_NE(schedulingParameters_copied.is_scheduling_configured(), false);
    EXPECT_EQ(schedulingParameters_copied.get_scheduling_policy(), SCHED_FIFO);

    const sched_param* sched_param_copied = schedulingParameters_copied.get_scheduling_priority();
    ASSERT_NE(sched_param_copied, nullptr);
    EXPECT_EQ(sched_param_copied->sched_priority, sched_get_priority_min(SCHED_FIFO));

    EXPECT_EQ(copied.get_uid(), 123u);
    EXPECT_EQ(copied.get_gid(), 456u);
    EXPECT_TRUE(copied.get_qnx_secpol_type_name().empty());

    copied.set_qnx_secpol_type("foo");

    copied.get_cpumask();

    utils::SchedulingParameters schedulingParameters_copied_2;
    copied.get_scheduling_parameters(schedulingParameters_copied_2);

    ASSERT_NE(schedulingParameters_copied_2.is_scheduling_configured(), false);
    EXPECT_EQ(schedulingParameters_copied_2.get_scheduling_policy(), SCHED_FIFO);
    const sched_param* sched_param_copied_2 = schedulingParameters_copied.get_scheduling_priority();
    ASSERT_NE(sched_param_copied_2, nullptr);
    EXPECT_EQ(sched_param_copied_2->sched_priority, sched_get_priority_min(SCHED_FIFO));

    EXPECT_EQ(copied.get_uid(), 123u);
    EXPECT_EQ(copied.get_gid(), 456u);
    EXPECT_STREQ(copied.get_qnx_secpol_type_name().c_str(), "foo");

}

TEST_F(UTILS_ExecInstAttr, CopyingCredentialsExtended)
{
    uid_t uid_orig = 987;
    gid_t gid_orig = 654;
    gid_t glist_orig[5] = { 11, 22, 33, 44, 55 };
    int32_t ngroups_orig = 5;
    inst_attr.set_credentials(uid_orig, gid_orig, ngroups_orig, glist_orig);
    utils::ExecInstanceAttr copied;

    copied.set_credentials(uid_orig, gid_orig, ngroups_orig, glist_orig);

    ASSERT_EQ(copied.get_uid(), uid_orig);
    ASSERT_EQ(copied.get_gid(), gid_orig);
    const gid_t* glist_copied = copied.get_glist().data();

    for (int i = 0; i < ngroups_orig; i++)
    {
        ASSERT_EQ(glist_copied[i], glist_orig[i]);
    }
}

TEST_F(UTILS_ExecInstAttr, set_credentials_NullptrGlist)
{
    gid_t* glist_nullptr = nullptr;
    inst_attr.set_credentials(1, 2, 3, glist_nullptr);
}

TEST_F(UTILS_ExecInstAttr, GetPriorityMinInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::get_priority_min(-1), -1);
}

TEST_F(UTILS_ExecInstAttr, GetPriorityMaxInvalidParam)
{
    ASSERT_EQ(utils::SchedulingParameters::get_priority_max(-1), -1);
}

TEST_F(UTILS_ExecInstAttr, SchedulingParametersSetDefaultGetParamFailed)
{
    FailThreadGetSchedParam(1);
    utils::SchedulingParameters parameters;
    EXPECT_FALSE(parameters.set_default());
    parameters = parameters;
}

} // namespace testing
} // namespace prd
