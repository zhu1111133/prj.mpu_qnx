#include <glob.h>
#include <regex>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "prd_node.hpp"

#define private public
#define protected public
#include "flatbuffers_parser/Parser.hpp"
#include "prd_xml_string.hpp"
#undef protected
#undef private

namespace prd
{
namespace testing
{
    
class FlatbuffersParserTest : public ::testing::Test
{
public:
    FlatbuffersParserTest()
    {
    }
    ~FlatbuffersParserTest() noexcept override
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

TEST_F(FlatbuffersParserTest, ParseAllFailed)
{
    node_parser::FlatBuffersParser parser;
    ASSERT_EQ(parser.init("non_existed_path"), INodeParser::ErrorType::PATH_NOT_EXIST);

    PrdNodes prd_nodes;
    EXPECT_EQ(parser.Parse(prd_nodes), INodeParser::ErrorType::PARSE_FAILED);
}



} /* namespace testing */
} /* namespace prd */
