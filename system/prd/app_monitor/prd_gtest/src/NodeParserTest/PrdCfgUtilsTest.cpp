#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "mocks/MockNodeParser.hpp"
#include "mocks/MockNodeDepAdjuster.hpp"
#include "mocks/MockNodeChecker.hpp"
#include "mocks/MockGetOptHelper.hpp"

#define private public
#define protected public
#include "node_parser/PrdCfgUtils.hpp"
#undef protected
#undef private

namespace prd
{
namespace testing
{

class PrdCfgUtilsTest : public ::testing::Test
{
public:
    PrdCfgUtilsTest()
    : cfg_utils_{}
    {
    }
    ~PrdCfgUtilsTest() noexcept override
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
        // for re-call getopt_long()
        optind = 1;
    }

protected:
    MockNodeParser parser_;
    NiceMock<MockNodeDepAdjuster> adjuster_;
    NiceMock<MockNodeChecker> checker_;
    node_parser::PrdCfgUtils cfg_utils_;
};

TEST_F(PrdCfgUtilsTest, GetEmptyNode)
{
    auto nodes = cfg_utils_.get_nodes();
    ASSERT_TRUE(nodes.empty());
}

TEST_F(PrdCfgUtilsTest, LoadConfigurationFailedCases)
{
    // node parser init failed
    {
        EXPECT_CALL(parser_, init(_))
            .WillRepeatedly(Return(INodeParser::ErrorType::OK));       
        EXPECT_CALL(parser_, init("a"))
            .WillOnce(Return(INodeParser::ErrorType::PATH_NOT_EXIST));
        EXPECT_CALL(parser_, init(""))
            .WillOnce(Return(INodeParser::ErrorType::PATH_NOT_EXIST));                      
        EXPECT_CALL(parser_, init("b"))
            .WillOnce(Return(INodeParser::ErrorType::PATH_NOT_REGULAR_FILE));
        EXPECT_CALL(parser_, init("c"))
            .WillOnce(Return(INodeParser::ErrorType::PATH_NOT_DIRECTORY));
        EXPECT_CALL(parser_, init("d"))
            .WillOnce(Return(INodeParser::ErrorType::PARSE_FAILED));
        EXPECT_CALL(parser_, init("e"))
            .WillOnce(Return(INodeParser::ErrorType::OK));
        EXPECT_CALL(parser_, init("f"))
            .WillOnce(Return(static_cast<INodeParser::ErrorType>(-1)));
        EXPECT_CALL(parser_, init("g"))
            .WillOnce(Return(static_cast<INodeParser::ErrorType>(127)));

        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("a"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("b"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("c"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("d"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("e"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("f"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string("g"));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, std::string(""));
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, NORMAL_XML_FULL_PATH_NAME);

    }

    // node parser init failed
    {
        EXPECT_CALL(parser_, init(IsEmpty()))
            .WillOnce(Return(INodeParser::ErrorType::PATH_NOT_EXIST));
        
        std::string config_path{};
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, config_path);
    }

    // node parser parse failed
    {
        EXPECT_CALL(parser_, init)
            .WillOnce(Return(INodeParser::ErrorType::OK));

        EXPECT_CALL(parser_, Parse)
            .WillOnce(Return(INodeParser::ErrorType::PARSE_FAILED));

        std::string config_path(NORMAL_XML_FULL_PATH_NAME);
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, config_path);
    }

    // node checker check failed
    {
        EXPECT_CALL(parser_, init)
            .WillOnce(Return(INodeParser::ErrorType::OK));

        EXPECT_CALL(parser_, Parse)
            .WillOnce(Return(INodeParser::ErrorType::OK));

        EXPECT_CALL(checker_, SanityCheck)
            .WillOnce(Return(false));

        std::string config_path(NORMAL_XML_FULL_PATH_NAME);
        cfg_utils_.load_configuration(parser_, adjuster_, checker_, config_path);
    }
}

TEST_F(PrdCfgUtilsTest, LoadConfigurationParseOK)
{
    EXPECT_CALL(parser_, init)
        .WillOnce(Return(INodeParser::ErrorType::OK));

    PrdNodes nodes;
    PrdNode node1;
    node1.index = 0;
    node1.environment.envvar = "A=1 B=2";
    nodes.push_back(node1);

    PrdNode node2;
    node2.index = -1;
    nodes.push_back(node2);

    PrdNode node3;
    node3.index = 1000;
    nodes.push_back(node3);

    PrdNode node4;
    node4.index = 3;
    Dependency dependency{"xx", Dependency::Type::TERMINATED};
    dependency.index_ = -1;
    node4.dependencies.push_back(dependency);
    dependency.index_ = 1000;
    node4.dependencies.push_back(dependency);
    nodes.push_back(node4);

    EXPECT_CALL(parser_, Parse)
        .WillOnce(DoAll(::testing::SetArgReferee<0>(nodes), Return(INodeParser::ErrorType::OK)));

    EXPECT_CALL(checker_, SanityCheck)
        .WillOnce(Return(true));

    std::string config_path(NORMAL_XML_FULL_PATH_NAME);
    cfg_utils_.load_configuration(parser_, adjuster_, checker_, config_path);
    
}

TEST_F(PrdCfgUtilsTest, SanityCheckArgSizeOutOfBound)
{
    {
        // arguments oversize
        node_parser::Arguments arguments{prd::MAX_ARGUMENTS+1};
        node_parser::Node node;
        node.arguments = arguments;
        cfg_utils_.root_nodes_.push_back(node);

        EXPECT_FALSE(cfg_utils_.sanity_check());
    }
}

TEST_F(PrdCfgUtilsTest, SanityCheckEnvSizeOutOfBound)
{
    {
        // env variable oversize
        Environments env_vars{prd::MAX_ENV_VARIABLES+1};
        node_parser::Node node;
        node.env_vars = env_vars;
        cfg_utils_.root_nodes_.push_back(node);

        EXPECT_FALSE(cfg_utils_.sanity_check());
    }
}

TEST_F(PrdCfgUtilsTest, SanityCheck)
{
    // empty
    {
        EXPECT_TRUE(cfg_utils_.sanity_check());
    }


    {
        node_parser::Node node1;
        node1.arguments.push_back("aa");
        node1.env_vars.push_back("bb=1");
        cfg_utils_.root_nodes_.push_back(node1);
        EXPECT_TRUE(cfg_utils_.sanity_check());
    }
}

TEST_F(PrdCfgUtilsTest, AddCrashFlagOutOfBound)
{
    cfg_utils_.add_crash_flag(AppInstId::INVALID);
    cfg_utils_.add_crash_flag(app_inst_id::FromId(1000));
}

TEST_F(PrdCfgUtilsTest, AddCrashFlag)
{
    node_parser::Node node;
    cfg_utils_.root_nodes_.push_back(node);
    cfg_utils_.add_crash_flag(AppInstId::FIRST_VALID_ID);
}

TEST_F(PrdCfgUtilsTest, GetProcessNameOutOfBound)
{
    const char *process_name = nullptr;
    EXPECT_FALSE(cfg_utils_.get_process_name(AppInstId::INVALID, &process_name));
    EXPECT_FALSE(cfg_utils_.get_process_name(app_inst_id::FromId(1000), &process_name));
}

TEST_F(PrdCfgUtilsTest, GetProcessName)
{
    const std::string prd_process_name{"rb-prd"};
    node_parser::Node node;
    node.component = prd_process_name;
    cfg_utils_.root_nodes_.push_back(node);

    const char *process_name = nullptr;
    EXPECT_TRUE(cfg_utils_.get_process_name(AppInstId::FIRST_VALID_ID, &process_name));
    EXPECT_EQ(prd_process_name, process_name);
}

TEST_F(PrdCfgUtilsTest, GetExecAttrsOutOfBound)
{
    utils::ExecInstanceAttr attrs;
    EXPECT_FALSE(cfg_utils_.get_exec_attrs(AppInstId::INVALID, attrs));
    EXPECT_FALSE(cfg_utils_.get_exec_attrs(app_inst_id::FromId(1000), attrs));
}

TEST_F(PrdCfgUtilsTest, GetExecAttrs)
{
    node_parser::Node node;
    cfg_utils_.root_nodes_.push_back(node);

    utils::ExecInstanceAttr attrs;
    EXPECT_TRUE(cfg_utils_.get_exec_attrs(AppInstId::FIRST_VALID_ID, attrs));
}

TEST_F(PrdCfgUtilsTest, GetExecAttrsModifyDefaultValues)
{
    node_parser::Node node;
    node.prio = 5;
    node.sched_policy = 0;
    node.secpol_type = "prd_t";
    node.limits.cpu = 1;
    node.limits.heap = 1;
    node.limits.memory = 1;
    node.limits.stack = 1;
    cfg_utils_.root_nodes_.push_back(node);

    utils::ExecInstanceAttr attrs;
    EXPECT_TRUE(cfg_utils_.get_exec_attrs(AppInstId::FIRST_VALID_ID, attrs));
}

TEST_F(PrdCfgUtilsTest, GetNumberOfRestartAttemptsOutOfBound)
{
    int32_t attempts;
    EXPECT_FALSE(cfg_utils_.get_number_of_restart_attempts(AppInstId::INVALID, attempts));
    EXPECT_FALSE(cfg_utils_.get_number_of_restart_attempts(app_inst_id::FromId(1000), attempts));
}

TEST_F(PrdCfgUtilsTest, GetNumberOfRestartAttempts)
{
    node_parser::Node node;
    cfg_utils_.root_nodes_.push_back(node);

    int32_t attempts;
    EXPECT_TRUE(cfg_utils_.get_number_of_restart_attempts(AppInstId::FIRST_VALID_ID, attempts));

}

TEST_F(PrdCfgUtilsTest, GetListOfToBeStartAppidsEmpty)
{
    AppInstIds app_ids;
    cfg_utils_.get_list_of_to_be_start_appids(app_ids);
    EXPECT_EQ(app_ids.size(), 0u);
}

TEST_F(PrdCfgUtilsTest, GetListOfToBeStartAppids)
{
    node_parser::Node node;
    cfg_utils_.root_nodes_.push_back(node);
    node.launched_by = LaunchedBy::Others;
    cfg_utils_.root_nodes_.push_back(node);

    AppInstIds app_ids;
    cfg_utils_.get_list_of_to_be_start_appids(app_ids);
    EXPECT_EQ(app_ids.size(), 1u);
}

TEST_F(PrdCfgUtilsTest, IsFirstTime)
{
    cfg_utils_.is_first_time_ = false;
    EXPECT_FALSE(cfg_utils_.is_first_time());

    cfg_utils_.is_first_time_ = true;
    EXPECT_TRUE(cfg_utils_.is_first_time());
}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithNoArgs)
{
    // allow to run w/o arguments, -t is abandoned
    EXPECT_TRUE(cfg_utils_.parse_arguments(0, nullptr));
}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithHelp)
{
    const char *const argv[] = {
        "prd_gtest",
        "-h",
        nullptr
    };    
    int32_t argc = sizeof(argv) / sizeof(argv[0]) - 1;
    EXPECT_EQ(argc, 2);
    EXPECT_FALSE(cfg_utils_.parse_arguments(argc, const_cast<char* const*>(argv)));

}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithTimeArg)
{
    const char *const argv[] = {
        "prd_gtest",
        "-t",
        "1000",
        nullptr
    };      
    int32_t argc = sizeof(argv) / sizeof(argv[0]) - 1;
    EXPECT_EQ(argc, 3);
     
    EXPECT_TRUE(cfg_utils_.parse_arguments(argc, const_cast<char* const*>(argv)));
}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithAllArgs)
{   
    const char *const argv[] = {
        "prd_gtest",
        "-t",
        "1000",
        "--" LAUNCH_PARAMETER_CRASHED,
        "--" LAUNCH_PARAMETER_CONFIG_PATH "=/xx",
        nullptr
    };    
    int32_t argc = sizeof(argv) / sizeof(argv[0]) - 1;
    EXPECT_EQ(argc, 5);
    EXPECT_TRUE(cfg_utils_.parse_arguments(argc, const_cast<char* const*>(argv)));
}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithWrongLongArg)
{   
    // Not covered
    
    const char *const argv[] = {
        "prd_gtest",
        "--not-existed",
        nullptr
    };    
    int32_t argc = sizeof(argv) / sizeof(argv[0]) - 1;
    EXPECT_EQ(argc, 2);
    EXPECT_FALSE(cfg_utils_.parse_arguments(argc, const_cast<char* const*>(argv)));
}

TEST_F(PrdCfgUtilsTest, ParseArgumentsWithNonReachable)
{ 
    MockGetOptHelper *get_helper = new MockGetOptHelper();
    cfg_utils_.getopt_helper_.reset(get_helper);

    EXPECT_CALL(*get_helper, getopt_long)
        .WillOnce(DoAll(SetArgPointee<4>(2), Return(0)))
        .WillOnce(Return(-1));

    const char *const argv[] = {
        "prd_gtest",
        "--not-existed",
        nullptr
    };    
    int32_t argc = sizeof(argv) / sizeof(argv[0]) - 1;
    EXPECT_EQ(argc, 2);

    // mock getopt_long will return 0 and -1
    EXPECT_TRUE(cfg_utils_.parse_arguments(argc, const_cast<char* const*>(argv)));

}

TEST_F(PrdCfgUtilsTest, ParseArgumentsGetOptHelperNullptr)
{ 
    cfg_utils_.getopt_helper_.reset(nullptr);
    EXPECT_FALSE(cfg_utils_.parse_arguments(0, nullptr));
}


}
}
