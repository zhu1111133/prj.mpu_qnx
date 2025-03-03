#include <libxml/tree.h>
#include <typeinfo>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "prd_node.hpp"

#include "mocks/MockPrdNodeHandler.hpp"
#include "mocks/MockXml2Proxy.hpp"
#include "mocks/MockNodeParser.hpp"
#define private public
#define protected public
#include "PrdEntityXmlParser.hpp"
#include "prd/PrdNodeHandlerHelper.hpp"
#include "prd/PrdEntityXmlParserHelper.hpp"
#include "prd_xml_string.hpp"
#include "prd/xml2_proxy/Xml2ProxyImpl.hpp"

#undef protected
#undef private

namespace prd
{
namespace testing
{
class PrdEntityXmlParserTest : public ::testing::Test
{
public:
    PrdEntityXmlParserTest()
    : proxy_{}
    , handler_{}
    , mocked_parser_{handler_, "any_path", "any_path", proxy_}
    {
    }
    ~PrdEntityXmlParserTest() noexcept override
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
    MockNodeParser parser_;
    MockXml2Proxy proxy_;
    MockPrdNodeHandler handler_;
    xml::PrdEntityXmlParser mocked_parser_;

};

TEST_F(PrdEntityXmlParserTest, RealXml2Proxy)
{
    xml::Xml2ProxyImpl proxy;
    PrdNodes nodes;
    xml::PrdEntityXmlParserHelper parser{NORMAL_XML_DIR, nodes, proxy};
    EXPECT_TRUE(parser.ParseDocEntity(NORMAL_XML_FILENAME));
}

TEST_F(PrdEntityXmlParserTest, ParseDocEntityReadFileFailed)
{
    MockXml2Proxy proxy;
    MockPrdNodeHandler handler;
    xml::PrdEntityXmlParser mocked_parser{handler, "any_path", "any_path", proxy};
    EXPECT_CALL(proxy, read_file);

    EXPECT_FALSE(mocked_parser.ParseDocEntity("prd.xml"));
}

TEST_F(PrdEntityXmlParserTest, handleRootnodeRootNullptr)
{
    mocked_parser_.handleRootnode("PRD_xx.xml", nullptr);
}

TEST_F(PrdEntityXmlParserTest, handleRootnodeRootCreateNodeFailed)
{
    xml::Xml2ProxyImpl proxy;
    MockPrdNodeHandler handler;
    EXPECT_CALL(handler, createNode)
        .WillOnce(Return(false))
        .WillRepeatedly(Return(true));

    EXPECT_CALL(handler, buildNode)
        .WillOnce(Return(false))
        .WillRepeatedly(Return(true));

    EXPECT_CALL(handler, finishNode)
        .WillOnce(Return(false))
        .WillRepeatedly(Return(true));

    xml::PrdEntityXmlParser parser{handler, NORMAL_XML_DIR, NORMAL_XML_DIR, proxy};
    parser.ParseDocEntity(NORMAL_XML_FILENAME);
}

TEST_F(PrdEntityXmlParserTest, buildNodeNullptr)
{
    PrdNodes nodes;
    MockXml2Proxy proxy;
    xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
    EXPECT_FALSE(helper.buildNode(nullptr));
}

TEST_F(PrdEntityXmlParserTest, buildNode)
{
    PrdNodes nodes;

    xmlNode root;
    xmlNode children;
    root.children = &children;

    // pointer ref
    const char *&root_name = reinterpret_cast<const char*&>(root.name);
    char *&children_content = reinterpret_cast<char*&>(children.content);

    // large enough
    char value[1024];
    MockXml2Proxy proxy;
    // runmask
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = RUNMASK;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.runmask, 4u);
    }

    // priority
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = PRIORITY;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.priority, 4);
    }

    // policy
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = POLICY_SCHED;
        memcpy(&value, POLICY_SCHED_FIFO, sizeof(POLICY_SCHED_FIFO));
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.sched_policy, SCHED_FIFO);
    }

    // enter
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = ENTER;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.enter, 4);
    }

    // exit
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = EXIT;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.exit, 4);
    }

    // memory
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = MEMORY;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.limits.memory, 4);
    }

    // heap
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = HEAP;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.limits.heap, 4);
    }

    // stack
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = STACK;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.limits.stack, 4);
    }

    // cpu
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        root_name = CPU;
        char value[] = "4";
        children_content = value;
        EXPECT_TRUE(helper.buildNode(&root));
        EXPECT_EQ(helper.tmp_node_.limits.cpu, 4);
    }

    // illegal tag
    {
        xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
        char NON_EXISTED_TAG[] = "non_existed_tag";
        root_name = NON_EXISTED_TAG;
        char value[] = "4";
        children_content = value;
        EXPECT_FALSE(helper.buildNode(&root));
    }
}

TEST_F(PrdEntityXmlParserTest, finishNode)
{
    PrdNodes nodes;
    MockXml2Proxy proxy;
    xml::PrdEntityXmlParserHelper helper{"fake_dir", nodes, proxy};
    EXPECT_FALSE(helper.finishNode());
}

TEST_F(PrdEntityXmlParserTest, PrdNodeHandlerHelperHandle)
{
    {
        std::string value;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_string(nullptr, value));
    }

    {
        int64_t value;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_int64_t(nullptr, value));
    }

    {
        uint32_t value;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_uint32_t(nullptr, value));
    }

    {
        int32_t value;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_int32_t(nullptr, value));
    }

    {
        bool value;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_bool(nullptr, value));
    }

    {
        ResetLevel reset_level;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_reset_level(nullptr, reset_level));

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_reset_level(children_content, reset_level));

        {
            char value[] = "non_existed_reset_level";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_reset_level(children_content, reset_level));
        }

        // large enough
        char value[1024]{0};
        memcpy(&value, RESET_LEVEL_SOC, sizeof(RESET_LEVEL_SOC));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_reset_level(children_content, reset_level));
        EXPECT_EQ(reset_level, ResetLevel::SOC);

        memcpy(&value, RESET_LEVEL_SERVICE_ONLY, sizeof(RESET_LEVEL_SERVICE_ONLY));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_reset_level(children_content, reset_level));
        EXPECT_EQ(reset_level, ResetLevel::SERVICE_ONLY);

        memcpy(&value, RESET_LEVEL_NO_RST, sizeof(RESET_LEVEL_NO_RST));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_reset_level(children_content, reset_level));
        EXPECT_EQ(reset_level, ResetLevel::NO_RST);

    }

    {
        int32_t sched_policy;    
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_sched_policy(nullptr, sched_policy));

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_sched_policy(children_content, sched_policy));

        {
            char value[] = "non_existed_sched_policy";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_sched_policy(children_content, sched_policy));
        }

        // large enough
        char value[1024]{0};

        memcpy(&value, POLICY_SCHED_FIFO, sizeof(POLICY_SCHED_FIFO));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_sched_policy(children_content, sched_policy));
        EXPECT_EQ(sched_policy, SCHED_FIFO);

        memcpy(&value, POLICY_SCHED_RR, sizeof(POLICY_SCHED_RR));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_sched_policy(children_content, sched_policy));
        EXPECT_EQ(sched_policy, SCHED_RR);

        memcpy(&value, POLICY_SCHED_OTHER, sizeof(POLICY_SCHED_OTHER));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_sched_policy(children_content, sched_policy));
        EXPECT_EQ(sched_policy, SCHED_OTHER);
    }

    {
        LaunchedBy launched_by;   
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_launchedby(nullptr, launched_by));

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_launchedby(children_content, launched_by));

        {
            char value[] = "non_existed_launched_by";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_launchedby(children_content, launched_by));
        }

        // large enough
        char value[1024]{0};

        memcpy(&value, LAUNCHEDBY_EM, sizeof(LAUNCHEDBY_EM));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_launchedby(children_content, launched_by));
        EXPECT_EQ(launched_by, LaunchedBy::EM);

        memcpy(&value, LAUNCHEDBY_Others, sizeof(LAUNCHEDBY_Others));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_launchedby(children_content, launched_by));
        EXPECT_EQ(launched_by, LaunchedBy::Others);
    }

    {
        MonitorTimeoutAction action;
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_monitor_timeout_action(nullptr, action));

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_monitor_timeout_action(children_content, action));

        {
            char value[] = "non_existed_launched_by";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_monitor_timeout_action(children_content, action));
        }

        // large enough
        char value[1024]{0};

        memcpy(&value, MONITOR_TIMEOUT_ACTION_NO_ACTION, sizeof(MONITOR_TIMEOUT_ACTION_NO_ACTION));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_monitor_timeout_action(children_content, action));
        EXPECT_EQ(action, MonitorTimeoutAction::NO_ACTION);

        memcpy(&value, MONITOR_TIMEOUT_ACTION_FOLLOW_RESET_LEVEL, sizeof(MONITOR_TIMEOUT_ACTION_FOLLOW_RESET_LEVEL));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_monitor_timeout_action(children_content, action));
        EXPECT_EQ(action, MonitorTimeoutAction::FOLLOW_RESET_LEVEL);       
    }

    {
        Dependencies dependencies;

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_dependencies(children_content, nullptr, nullptr, dependencies));

        {
            char value[] = "non_existed_dependency";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_dependencies(children_content, nullptr, nullptr, dependencies));
        }

        // large enough
        char value[1024]{0};

        memcpy(&value, DEP_TYPE_RUNNING, sizeof(DEP_TYPE_RUNNING));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_dependencies(children_content, nullptr, "app1", dependencies));
        EXPECT_EQ(dependencies.back().type_, Dependency::Type::RUNNING);
        EXPECT_EQ(dependencies.back().component_, "app1");

        memcpy(&value, DEP_TYPE_TERMINATED, sizeof(DEP_TYPE_TERMINATED));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_dependencies(children_content, nullptr, "app2", dependencies));
        EXPECT_EQ(dependencies.back().type_, Dependency::Type::TERMINATED);
        EXPECT_EQ(dependencies.back().component_, "app2");

        // content nullptr
        memcpy(&value, DEP_TYPE_TERMINATED, sizeof(DEP_TYPE_TERMINATED));
        children_content = value;
        EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_dependencies(children_content, nullptr, nullptr, dependencies));
    }

    {
        Environment environment;

        xmlNode children;
        char *&children_content = reinterpret_cast<char*&>(children.content);

        children_content = nullptr;

        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_environment(children_content, nullptr, environment));

        {
            char value[] = "non_existed_dependency";
            children_content = value;
            EXPECT_FALSE(xml::PrdNodeHandlerHelper::handle_environment(children_content, nullptr, environment));
        }

        // large enough
        char value[1024]{0};

        memcpy(&value, ENVVAR_ATTR_CLEAR_ALL, sizeof(ENVVAR_ATTR_CLEAR_ALL));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_environment(children_content, nullptr, environment));
        EXPECT_TRUE(environment.envvar.empty());
        EXPECT_EQ(environment.clear, Environment::Clear::ALL);

        memcpy(&value, ENVVAR_ATTR_CLEAR_NONE, sizeof(ENVVAR_ATTR_CLEAR_NONE));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_environment(children_content, nullptr, environment));
        EXPECT_TRUE(environment.envvar.empty());
        EXPECT_EQ(environment.clear, Environment::Clear::NONE);

        // content NOT nullptr
        memcpy(&value, ENVVAR_ATTR_CLEAR_NONE, sizeof(ENVVAR_ATTR_CLEAR_NONE));
        children_content = value;
        EXPECT_TRUE(xml::PrdNodeHandlerHelper::handle_environment(children_content, "prd_crash=1", environment));
        EXPECT_EQ(environment.envvar, "prd_crash=1");
        EXPECT_EQ(environment.clear, Environment::Clear::NONE);        
    }
}

TEST_F(PrdEntityXmlParserTest, GetEntitiesInfoThatNoSystemID)
{
    int doc = 1;
    EXPECT_CALL(proxy_, read_file)
        .WillOnce(Return(&doc));

    xmlNode root;
    xmlNode children;
    root.children = &children;
    children.next = nullptr;
    children.type = XML_ENTITY_REF_NODE;
    children.name = reinterpret_cast<const xmlChar*>("app1");

    EXPECT_CALL(proxy_, get_root_element_from)
        .WillOnce(Return(&root));

    xmlEntity xml_entity;
    xml_entity.SystemID = nullptr;
    EXPECT_CALL(proxy_, get_doc_entity)
        .WillOnce(Return(&xml_entity));

    xml::Entities entities;
    mocked_parser_.GetEntitiesInfo("unused", entities);
}

TEST_F(PrdEntityXmlParserTest, handleEntityXmlFileDocNullptr)
{
    EXPECT_CALL(proxy_, parse_entity)
        .WillOnce(Return(nullptr));

    mocked_parser_.handleEntityXmlFile("unused");
}

TEST_F(PrdEntityXmlParserTest, handleEntityXmlFileRootNullptr)
{
    int doc = 1;

    EXPECT_CALL(proxy_, parse_entity)
        .WillOnce(Return(&doc));

    EXPECT_CALL(proxy_, get_root_element_from)
        .WillOnce(Return(nullptr));

    mocked_parser_.handleEntityXmlFile("unused");
}


} /* namespace testing */
} /* namespace prd */
