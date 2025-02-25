#include <memory>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "xml_parser/Parser.hpp"

#define private public
#define protected public
#include "ParserFactory.hpp"
#undef protected
#undef private

namespace prd
{
namespace testing
{
class XmlParserTest : public ::testing::Test
{
public:
    XmlParserTest()
    : parser_{}
    {
    }
    ~XmlParserTest() noexcept override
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
    std::unique_ptr<INodeParser> parser_;
};

TEST_F(XmlParserTest, InitFailedCases)
{
    parser_.reset(NodeParserFactory::Create());
    // with non-existed path
    {
        auto result = parser_->init("not_existed_path");
        ASSERT_EQ(result, INodeParser::ErrorType::PATH_NOT_EXIST);
    }

    // with directory
    {
        auto result = parser_->init(NORMAL_XML_DIR);
        ASSERT_EQ(result, INodeParser::ErrorType::PATH_NOT_REGULAR_FILE);
    }
}

TEST_F(XmlParserTest, Init)
{
    parser_.reset(NodeParserFactory::Create());
    auto result = parser_->init(PROCESS_NAME);
    EXPECT_EQ(result, INodeParser::ErrorType::OK);
}

TEST_F(XmlParserTest, NoProxy)
{
    node_parser::XmlParser xml_parser{nullptr};
    PrdNodes prd_nodes;
    EXPECT_EQ(xml_parser.Parse(prd_nodes), INodeParser::ErrorType::PROXY_CREATION_FAILED);
}


}
}
