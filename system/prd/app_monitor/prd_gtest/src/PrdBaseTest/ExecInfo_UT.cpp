#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define protected public
#define private public
#include "pm_base/ExecInfo.hpp"
#undef private
#undef protected
#include "node_parser/PrdCfgUtils.hpp"

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{

namespace testing
{

class T_ExecInfo: public ::testing::Test
{
public:

    T_ExecInfo()
    {
    }
    ~T_ExecInfo() noexcept override
    {
    }

    virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }


    pm::ExecInfo  execInfo;
};

TEST_F(T_ExecInfo, get_appid_LOCKFails)
{
    pid_t pid = 0;

    AppInstId rv = execInfo.get_appid(pid);
    ASSERT_EQ(rv, AppInstId::INVALID);
}

TEST_F(T_ExecInfo, Failget_appidWhenPidDoesNotExistButLotsOfOthersDo)
{
    pid_t pid = 0;

    // We want to exhaust all the slots here, but never insert anything with a
    // pid with the value 0.
    for (uint32_t i = 0U; i < 100; i++)
    {
        execInfo.set_pid(
            app_inst_id::FromId(static_cast<int32_t>(i)), static_cast<pid_t>(i + 1));
    }

    AppInstId rv = execInfo.get_appid(pid);
    EXPECT_EQ(rv, AppInstId::INVALID);
}

TEST_F(T_ExecInfo, FailSetPidUnsafeOnResourceExhaustion)
{
    for (uint32_t i = 0U; i < 100; i++)
    {
        execInfo.set_pid(
            app_inst_id::FromId(static_cast<int32_t>(i + 1)), static_cast<pid_t>(i + 1));
    }
    EXPECT_ERR(execInfo.set_pid(app_inst_id::FromId(0), static_cast<pid_t>(0)));
}

TEST_F(T_ExecInfo, PidPrvGetPidWorks)
{
    pm::ExecInfo::PidPrv pidPrv(AppInstId::INVALID);
    pidPrv.is_valid_ = false;

    pidPrv.get_pid();
    pidPrv.is_valid_ = true;
    pidPrv.get_pid();
    pidPrv.app_id_ = AppInstId::FIRST_VALID_ID;
    pidPrv.get_pid();
    pidPrv.is_valid_ = false;
    pidPrv.get_pid();
}

TEST_F(T_ExecInfo, getPid_app_idInvalid)
{
    AppInstId app_id = AppInstId::INVALID;
    execInfo.get_pid(app_id);
}

TEST_F(T_ExecInfo, getPid_LOCKFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    execInfo.get_pid(app_id);
}

TEST_F(T_ExecInfo, getPid_pidprvNullptr)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    pid_t pid = execInfo.get_pid(app_id);
    ASSERT_EQ(pid, -1);
}

TEST_F(T_ExecInfo, set_pid_unsafe_instances_GetOrCreateFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    pid_t pid = 0;

    execInfo.set_pid(app_id, pid);
}

TEST_F(T_ExecInfo, reset_pid_app_idInvalid)
{
    AppInstId app_id = AppInstId::INVALID;

    bool rv = execInfo.reset_pid(app_id);
    ASSERT_EQ(rv, false);
}

TEST_F(T_ExecInfo, reset_pid_LOCKFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    bool rv = execInfo.reset_pid(app_id);
    ASSERT_EQ(rv, false);
}

TEST_F(T_ExecInfo, reset_pid_instances_GetFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    bool rv = execInfo.reset_pid(app_id);
    ASSERT_EQ(rv, false);
}

TEST_F(T_ExecInfo, reset_pid_pidprvNullptr)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    bool rv = execInfo.reset_pid(app_id);
    ASSERT_EQ(rv, false);
}

TEST_F(T_ExecInfo, initOK)
{
    bool rv = execInfo.init(g_prd_cfg_utils.get_nodes());
    EXPECT_TRUE(rv);
}

TEST_F(T_ExecInfo, get_appidOK)
{
    bool rv = execInfo.init(g_prd_cfg_utils.get_nodes());
    EXPECT_TRUE(rv);

    constexpr pid_t specified_pid = 1212;
    constexpr auto specified_appid = AppInstId::FIRST_VALID_ID;
    execInfo.set_pid(specified_appid, specified_pid);
    auto app_id = execInfo.get_appid(specified_pid);
    EXPECT_EQ(app_id, specified_appid);

}

TEST_F(T_ExecInfo, get_pidOK)
{
    bool rv = execInfo.init(g_prd_cfg_utils.get_nodes());
    EXPECT_TRUE(rv);

    constexpr auto specified_appid = AppInstId::FIRST_VALID_ID;
    constexpr pid_t specified_pid = 1212;
    execInfo.set_pid(specified_appid, specified_pid);
    auto pid = execInfo.get_pid(specified_appid);
    EXPECT_EQ(pid, specified_pid);
    
}

TEST_F(T_ExecInfo, reset_pidOK)
{
    bool rv = execInfo.init(g_prd_cfg_utils.get_nodes());
    EXPECT_TRUE(rv);

    constexpr auto specified_appid = AppInstId::FIRST_VALID_ID;
    auto result = execInfo.reset_pid(specified_appid);
    EXPECT_TRUE(result);
    
}

}   // testing
}   // prd
