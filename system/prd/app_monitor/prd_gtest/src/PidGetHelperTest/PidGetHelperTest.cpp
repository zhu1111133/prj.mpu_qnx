#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "prd_node.hpp"
#include "get_pid/get_process_id.hpp"
#define protected public
#define private public
#include "get_pid/PidGetHelper.hpp"
#undef private
#undef protected
#include "get_pid/FileOperationHelper.hpp"

#include "mocks/MockFileOperationHelper.hpp"
#include "mocks/MockPidCollectNotificator.hpp"
namespace prd
{
namespace testing
{
class PidGetHelperTest : public ::testing::Test
{
public:
    PidGetHelperTest()
    {
    }
    ~PidGetHelperTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }

protected:
};

TEST(PidGetHelperTest, keywordSearch)
{
    MockFileOperationHelper file_op_helper;
    MockPidCollectNotificator notificator;
    std::string key_name{"/usr/bin/dbus-daemon"};

    bool strip_path = true;

    auto keyword_matcher = [] (const std::string& search_info, const std::string& process_info)
    {
        return process_info.find(search_info) != std::string::npos;
    };

    PidGetHelper pid_get_helper{file_op_helper, notificator, key_name, strip_path, keyword_matcher};
    EXPECT_EQ(pid_get_helper.handle_process_info(key_name, 1212), IPidCollector::ProcessResult::DONE);

}

TEST(PidGetHelperTest, fullNameSearch)
{
    MockFileOperationHelper file_op_helper;
    MockPidCollectNotificator notificator;
    std::string full_name{"/usr/bin/dbus-daemon --system --address=systemd: --nofork --nopidfile --systemd-activation --syslog-only"};

    bool strip_path = true;

    auto fullname_matcher = [] (const std::string& search_info, const std::string& process_info)
    {
        return process_info == search_info;
    };

    PidGetHelper pid_get_helper{file_op_helper, notificator, full_name, strip_path, fullname_matcher};
    EXPECT_EQ(pid_get_helper.handle_process_info(full_name, 1212), IPidCollector::ProcessResult::DONE);
    std::string wrong_full_name{"/usr/bin/dbus-daemon --system --address=systemd: --nopidfile"};

    EXPECT_EQ(pid_get_helper.handle_process_info(wrong_full_name, 1212), IPidCollector::ProcessResult::CONTINUE);
}



}
}
