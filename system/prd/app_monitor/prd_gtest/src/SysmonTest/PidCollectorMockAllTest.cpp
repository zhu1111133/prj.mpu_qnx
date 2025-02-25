#include <sys/types.h>
#include <dirent.h>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "lr/Launcher.hpp"

#define private public
#define protected public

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
#include "mocks/MockFileOperationHelper.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"

using ::testing::Return;
using ::testing::NiceMock;

namespace prd
{
namespace testing
{
static node_parser::PrdCfgUtils cfg_utils;

class PidCollectorMockAllTest : public ::testing::Test{
public:
    PidCollectorMockAllTest()
    : progressor_{}
    , collect_notificator_{}
    , iprocfd_{}
    , file_op_helper_{}
    , collector_{file_op_helper_, cfg_utils, progressor_, collect_notificator_, iprocfd_}
    {

    }
    ~PidCollectorMockAllTest() noexcept override
    {
    }    
    virtual void SetUp() override
    {
        prd::TestHelper helper;
        helper.load_configuration(cfg_utils);
    }

    virtual void TearDown() override
    {
    }
protected:
    NiceMock<MockPidCollectProgressor> progressor_;
    NiceMock<MockPidCollectNotificator> collect_notificator_;
    NiceMock<Mock_IProcessFd> iprocfd_;
    MockFileOperationHelper file_op_helper_;
    sm::PidCollector collector_;
};

TEST_F(PidCollectorMockAllTest, collect_pidsOpenDirFailed)
{
    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(nullptr));
    
    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pids_not_first_round)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillRepeatedly(Return(nullptr));

    collector_.is_first_ = false;
    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pidsSyncStateFailed)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));
    
    struct dirent entry;
    char pid[]{"1212"};
    auto n = sizeof(pid);
    memcpy(entry.d_name, pid, n);
    entry.d_name[n] = '\0';

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillOnce(Return(&entry))
        .WillRepeatedly(Return(nullptr));
    
    EXPECT_CALL(file_op_helper_, sync_stat(_, _, _))
        .WillOnce(Return(-1));
        
    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pidsNotDir)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));
    
    struct dirent entry;
    char pid[]{"1212"};
    auto n = sizeof(pid);
    memcpy(entry.d_name, pid, n);
    entry.d_name[n] = '\0';

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillOnce(Return(&entry))
        .WillRepeatedly(Return(nullptr));
    
    auto set_mode = [] (Unused, Unused, struct stat *statp)
    {
        statp->st_mode = S_IFREG;
    };
    EXPECT_CALL(file_op_helper_, sync_stat(_, _, _))
        .WillOnce(DoAll(set_mode, Return(0)));

    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pidsOpenFailed)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));
    
    struct dirent entry;
    char pid[]{"1212"};
    auto n = sizeof(pid);
    memcpy(entry.d_name, pid, n);
    entry.d_name[n] = '\0';

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillOnce(Return(&entry))
        .WillRepeatedly(Return(nullptr));
    
    auto set_mode = [] (Unused, Unused, struct stat *statp)
    {
        statp->st_mode = S_IFDIR;
    };
    EXPECT_CALL(file_op_helper_, sync_stat(_, _, _))
        .WillOnce(DoAll(set_mode, Return(0)));


    EXPECT_CALL(file_op_helper_, open(_, _))
        .WillOnce(Return(-1));

    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pidsReadFailed)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));
    
    struct dirent entry;
    char pid[]{"1212"};
    auto n = sizeof(pid);
    memcpy(entry.d_name, pid, n);
    entry.d_name[n] = '\0';

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillOnce(Return(&entry))
        .WillRepeatedly(Return(nullptr));
    
    auto set_mode = [] (Unused, Unused, struct stat *statp)
    {
        statp->st_mode = S_IFDIR;
    };
    EXPECT_CALL(file_op_helper_, sync_stat(_, _, _))
        .WillOnce(DoAll(set_mode, Return(0)));

    EXPECT_CALL(file_op_helper_, open(_, _))
        .WillOnce(Return(1));

    EXPECT_CALL(file_op_helper_, read)
        .WillOnce(Return(-1));

    EXPECT_FALSE(collector_.collect_pids());
}

TEST_F(PidCollectorMockAllTest, collect_pidsProcessInfoLengthExceed)
{
    // Force to initialize to not nullptr value
    DIR* dp = reinterpret_cast<DIR*>(0x1);

    EXPECT_CALL(file_op_helper_, opendir(_))
        .WillOnce(Return(dp));
    
    struct dirent entry;
    char pid[]{"1212"};
    auto n = sizeof(pid);
    memcpy(entry.d_name, pid, n);
    entry.d_name[n] = '\0';

    EXPECT_CALL(file_op_helper_, readdir(dp))
        .WillOnce(Return(&entry))
        .WillRepeatedly(Return(nullptr));
    
    auto set_mode = [] (Unused, Unused, struct stat *statp)
    {
        statp->st_mode = S_IFDIR;
    };
    EXPECT_CALL(file_op_helper_, sync_stat(_, _, _))
        .WillOnce(DoAll(set_mode, Return(0)));

    EXPECT_CALL(file_op_helper_, open(_, _))
        .WillOnce(Return(1));

    EXPECT_CALL(file_op_helper_, read)
        .WillOnce(DoAll([] (Unused, void* buf, Unused)
            {
                static_cast<char*>(buf)[PROCESS_INFO_MAX_LENGTH-1] = '1';
            },
            Return(PROCESS_INFO_MAX_LENGTH)));

    EXPECT_FALSE(collector_.collect_pids());
}



}
}
