#include <glob.h>
#include <regex>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "prd_node.hpp"

#define private public
#define protected public
#include "prd/PrdNodeHandlerHelper.hpp"
#include "prd_xml_string.hpp"
#include "FlatbuffersParserHelper.hpp"

#undef protected
#undef private
#include "mocks/MockStdifstream.hpp"
#include "mocks/MockFlatbuffersParser.hpp"
#include "function_replacement/Glob.hpp"

namespace prd
{
namespace testing
{
    
class FlatbuffersParserHelperTest : public ::testing::Test
{
public:
    FlatbuffersParserHelperTest()
    {
    }
    ~FlatbuffersParserHelperTest() noexcept override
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

TEST_F(FlatbuffersParserHelperTest, parseAllFailed)
{
    PrdNodes nodes;
    fbs::FlatbuffersParserHelper<MockFlatbuffersParser> helper{NORMAL_XML_DIR, nodes};

    auto& mocked_parser = helper.parser_;

    std::vector<std::string> file_list;
    file_list.push_back("a");
    EXPECT_CALL(mocked_parser, get_config_files(_))
        .WillOnce(SetArgReferee<0>(file_list));

    EXPECT_CALL(mocked_parser, load)
        .WillRepeatedly([] ()
        {
            return nullptr;
        });

    std::unique_ptr<char[]> data = mocked_parser.load("a");
    ASSERT_EQ(data.get(), nullptr);
    auto result = helper.parse();
    EXPECT_FALSE(result);
}

// TEST_F(FlatbuffersParserHelperTest, parseGetPrdCfgNullptr)
// {
//     char buf[1024];
//     memset(buf, 0, sizeof(buf));
//     auto prd_cfg = PrdFlatBuffer::GetPrdCfg(buf);
//     std::cout << "prd_cfg:" << prd_cfg << std::endl;
// }




} /* namespace testing */
} /* namespace prd */
