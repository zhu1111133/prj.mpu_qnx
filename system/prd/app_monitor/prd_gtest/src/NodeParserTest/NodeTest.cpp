#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#define private public
#define protected public
#include "node_parser/node.hpp"
#undef protected
#undef private

namespace prd
{
namespace testing
{
class NodeTest : public ::testing::Test
{
public:
    NodeTest()
    : node_{}
    {
    }
    ~NodeTest() noexcept override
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
    node_parser::Node node_;
};

TEST_F(NodeTest, Contruct)
{
    node_.reset();

    {
        node_parser::Node node1;
        node_parser::Node node2 = node1;
    }
}

TEST_F(NodeTest, InitEveryDataMembers)
{
    node_.app_id = AppInstId::FIRST_VALID_ID;
    node_.component = "xx";
    node_.command = "xx";
    node_.coremask = 0;
    node_.uid = 0;
    node_.gid = 0;
    node_.secpol_type = "root_t";
    node_.oneshot = true;
    node_.prio = -1;
    node_.sched_policy = 0;
    node_.enter = 10000;
    node_.exit = 10000;
    node_.env_vars.push_back("CRAH=1");
    node_.arguments.push_back("--test");
    node_.dependencies.push_back({AppInstId::FIRST_VALID_ID, Dependency::Type::RUNNING, Dependency::State::STATELESS});
    node_.resolvers.push_back({AppInstId::FIRST_VALID_ID, Dependency::Type::RUNNING});
    node_.session_resolvers.push_back({AppInstId::FIRST_VALID_ID, Dependency::Type::RUNNING});
    node_.attempts = 10000;
    node_.limits.memory = -1;
    node_.limits.heap = -1;
    node_.limits.stack = -1;
    node_.limits.cpu = -1;
    node_.reset_level = ResetLevel::SERVICE_ONLY;
    node_.launched_by = LaunchedBy::Others;
    node_.monitored_keyword = "xx";
    node_.monitor_timeout = MonitorTimeout::MONITOR_PROCESS_DONE;
    node_.monitor_timeout_action = MonitorTimeoutAction::FOLLOW_RESET_LEVEL;

    {
        auto tmp = node_;
        tmp.reset();
    }
}

TEST_F(NodeTest, HandleUserGroupBoth)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group("root:root", uid, gid);

    EXPECT_EQ(uid, 0u);
    EXPECT_EQ(gid, 0u);
}

TEST_F(NodeTest, HandleUserGroupOnlyUid)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group("root:", uid, gid);

    EXPECT_EQ(uid, 0u);
    EXPECT_EQ(gid, 1u);
}

TEST_F(NodeTest, HandleUserGroupOnlyUid2)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group("root", uid, gid);

    EXPECT_EQ(uid, 0u);
    EXPECT_EQ(gid, 1u);
}

TEST_F(NodeTest, HandleUserGroupOnlyGid)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group(":root", uid, gid);

    EXPECT_EQ(uid, 1u);
    EXPECT_EQ(gid, 0u);
}

TEST_F(NodeTest, HandleUserGroupEmpty)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group("", uid, gid);

    EXPECT_EQ(uid, 1u);
    EXPECT_EQ(gid, 1u);
}

TEST_F(NodeTest, HandleUserGroupOnlyColon)
{
    uid_t uid{1};
    gid_t gid{1};
    node_parser::handle_user_group(":", uid, gid);

    EXPECT_EQ(uid, 1u);
    EXPECT_EQ(gid, 1u);
}

TEST_F(NodeTest, SplitString)
{
    {
        std::vector<std::string> container;
        node_parser::split_string("x,y,z", ',', container);

        std::vector<std::string> expect_result{"x", "y", "z"};

        EXPECT_EQ(container, expect_result);
    }

    {
        std::vector<std::string> container;
        node_parser::split_string("x,y,z", ':', container);
        EXPECT_EQ(container.size(), 1u);
        EXPECT_EQ(container, std::vector<std::string>{"x,y,z"});
    }

    {
        std::vector<std::string> container;
        node_parser::split_string("x,y,z,", ',', container);

        std::vector<std::string> expect_result{"x", "y", "z"};
        EXPECT_EQ(container, expect_result);
    }

    {
        std::vector<std::string> container;
        node_parser::split_string(",x,y,z,", ',', container);
        std::vector<std::string> expect_result{"x", "y", "z"};
        EXPECT_EQ(container, expect_result);
    }

    {
        std::vector<std::string> container;
        node_parser::split_string(",x,y,z,,", ',', container);
        std::vector<std::string> expect_result{"x", "y", "z"};
        EXPECT_EQ(container, expect_result);
    }

    {
        std::vector<std::string> container;
        node_parser::split_string(",,x,y,z,", ',', container);
        std::vector<std::string> expect_result{"x", "y", "z"};
        EXPECT_EQ(container, expect_result);
    }
}

TEST_F(NodeTest, SplitEnvironment)
{
    {
        std::string key;
        std::string value;
        node_parser::split_environment("key=value", key, value);
        EXPECT_EQ(key, "key");
        EXPECT_EQ(value, "value");
    }

    {
        std::string key;
        std::string value;
        node_parser::split_environment(" key=value ", key, value);
        EXPECT_EQ(key, "key");
        EXPECT_EQ(value, "value");
    }

    {
        std::string key;
        std::string value;
        node_parser::split_environment(" key= ", key, value);
        EXPECT_EQ(key, "key");
        EXPECT_TRUE(value.empty());
    }

    {
        std::string key;
        std::string value;
        node_parser::split_environment(" key ", key, value);
        EXPECT_EQ(key, "key");
        EXPECT_TRUE(value.empty());
    }
}


}
}
