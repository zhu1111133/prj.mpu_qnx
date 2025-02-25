#include <sys/types.h>
#include <dirent.h>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "lr/Launcher.hpp"
#include "fds/ProcessFd.hpp"

#define private public
#define protected public
#include "get_pid/PidGetHelper.hpp"
#include "sm/PidCollector.hpp"
#undef protected
#undef private
#include "utils/PrdFdbus.h"
#include "apl/ApplicationLauncher.hpp"
#include "get_pid/FileOperationHelper.hpp"
#include "get_pid/get_process_id.hpp"
#include "mocks/MockPidCollectNotificator.hpp"
#include "mocks/MockPidCollectProgressor.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Mutex.hpp"

using ::testing::Return;
using ::testing::NiceMock;

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{

class PidCollectorTest : public ::testing::Test
{
public:
    PidCollectorTest()
    : progressor_{}
    , collect_notificator_{}
    , iprocfd_{}
    , file_op_helper_{}
    , collector_{file_op_helper_, g_prd_cfg_utils, progressor_, collect_notificator_, iprocfd_}
    {

    }
    ~PidCollectorTest() noexcept override
    {
    }      
    virtual void SetUp() override
    {

    }

    virtual void TearDown() override
    {
        collector_.stop();
    }
protected:
    NiceMock<MockPidCollectProgressor> progressor_;
    NiceMock<MockPidCollectNotificator> collect_notificator_;
    NiceMock<Mock_IProcessFd> iprocfd_;
    fileop::FileOperationHelper file_op_helper_;
    sm::PidCollector collector_;
};

TEST_F(PidCollectorTest, SuspendAndResume)
{
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.start(collect_items);

    collector_.suspend();
    collector_.resume();
}

TEST_F(PidCollectorTest, StartAfterCrash)
{
    g_prd_cfg_utils.is_first_time_ = false;
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }

    collector_.start(collect_items);

    // restore as it's a global var
    g_prd_cfg_utils.is_first_time_ = true;

}

TEST_F(PidCollectorTest, PriorityTestInStart1)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }

    FailThreadGetSchedParam(1, -1);
    collector_.start(collect_items);
}

TEST_F(PidCollectorTest, PriorityTestInStart2)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }

    FailThreadGetSchedParam(1, 1);
    collector_.start(collect_items);
}

TEST_F(PidCollectorTest, PriorityTestInStart3)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }


    FailThreadGetSchedParam(1, 20);
    collector_.start(collect_items);
}


TEST_F(PidCollectorTest, PriorityTestInStart4)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }


    FailThreadGetSchedParam(1, 100);
    collector_.start(collect_items);
}

TEST_F(PidCollectorTest, CheckDone)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.start(collect_items);
}

TEST_F(PidCollectorTest, AttemptZero)
{
     EXPECT_CALL(iprocfd_, lock_fds)
        .WillRepeatedly(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillRepeatedly(Return(true));
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.start(collect_items);
}

TEST_F(PidCollectorTest, HandleProcessInfoOUtOfBound)
{
    sm::CollectItems collect_items{
        {AppInstId::INVALID, false},
        {app_inst_id::FromId(1000), false}
    };
    collector_.collect_items_ = collect_items;
    collector_.handle_process_info("xx", 1212);
}

TEST_F(PidCollectorTest, HandleProcessInfoNotFound)
{
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.collect_items_ = collect_items;
    collector_.handle_process_info("not_existed_app", 1212);
}

TEST_F(PidCollectorTest, HandleProcessInfoFoundAppLaunchedByOnCmd)
{
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.collect_items_ = collect_items;
    collector_.handle_process_info("/usr/bin/susd_controller", 1212);
}

TEST_F(PidCollectorTest, HandleProcessInfoFoundAppWithKeyword)
{
    sm::CollectItems collect_items;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            sm::CollectItem collect_item{node.app_id, false};
            collect_items.push_back(collect_item);
        }
    }
    collector_.collect_items_ = collect_items;
    collector_.handle_process_info("with_keyword_app", 1212);
}

TEST_F(PidCollectorTest, HandleProcessInfoStartWithEmpty)
{
    collector_.start({});
}

TEST_F(PidCollectorTest, HandleProcessInfoStopDirectly)
{
    collector_.started_ = true;
    collector_.stop();
}

TEST_F(PidCollectorTest, SuspendAndResumeWithoutTimer)
{
    AppInstIds app_ids;
    for (auto& node : g_prd_cfg_utils.get_nodes()) {
        if (node.launched_by == LaunchedBy::Others) {
            app_ids.push_back(node.app_id);
        }
    }
    collector_.worker_.start();

    collector_.done_ = false;
    collector_.suspend();
    collector_.resume();

    collector_.worker_.exit(1);
    collector_.worker_.join();
}

bool gtest_FileOperationHelper(const std::string&, const std::string&)
{
    return true;
}

TEST_F(PidCollectorTest, FileOperationHelper)
{
    fileop::FileOperationHelper file_op_helper;
    Notificator notificator;
    PidGetHelper helper{file_op_helper, notificator, "", "", std::move(gtest_FileOperationHelper)};

    helper.strip_path_ = false;
    helper.handle_process_info("", 0);
}

TEST_F(PidCollectorTest, fd_operation)
{
    EXPECT_CALL(iprocfd_, lock_fds)
        .WillOnce(Return(true));
    EXPECT_CALL(iprocfd_, unlock_fds)
        .WillOnce(Return(true));

    collector_.lock_fd_operation();
    collector_.unlock_fd_operation();
}

TEST(ProcessFdTest, fd_operation)
{
    fds::ProcessFd fd;

    FailLockingIn(1);
    fd.lock_fds();

    FailUnlockingIn(1);
    fd.unlock_fds();

}

TEST(ProcessFdTest, fd_operation_lock)
{
    fds::ProcessFd fd;
    fd.lock_fds();
    fd.unlock_fds();

}


}
}