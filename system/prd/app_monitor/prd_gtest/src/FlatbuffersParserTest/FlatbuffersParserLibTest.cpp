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
#include "FlatbuffersParser.hpp"

#undef protected
#undef private
#include "mocks/MockStdifstream.hpp"
#include "function_replacement/Glob.hpp"

namespace prd
{
namespace testing
{
    
class FlatbuffersParserLibTest : public ::testing::Test
{
public:
    FlatbuffersParserLibTest()
    {
    }
    ~FlatbuffersParserLibTest() noexcept override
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

TEST_F(FlatbuffersParserLibTest, loadFailedWithWrongFilename)
{
    MockStdifstream ifstream;
    EXPECT_CALL(ifstream, is_open)
        .WillOnce(Return(false));
    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    auto data = parser.load("/not-existed-path", ifstream);
    EXPECT_EQ(data.get(), nullptr);
}

TEST_F(FlatbuffersParserLibTest, loadFailedWithEmptyFile)
{
    MockStdifstream ifstream;
    EXPECT_CALL(ifstream, is_open)
        .WillOnce(Return(true));
    EXPECT_CALL(ifstream, tellg)
        .WillOnce(Return(0));            
    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    auto data = parser.load(NORMAL_EMPTY_FILE_FULL_PATH_NAME, ifstream);
    EXPECT_EQ(data.get(), nullptr);
}

TEST_F(FlatbuffersParserLibTest, loadFailedWithBadbit)
{
    MockStdifstream ifstream;
    EXPECT_CALL(ifstream, is_open)
        .WillOnce(Return(true));
    EXPECT_CALL(ifstream, tellg)
        .WillOnce(Return(-1));
    EXPECT_CALL(ifstream, bad)
        .WillOnce(Return(true));

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    auto data = parser.load(NORMAL_EMPTY_FILE_FULL_PATH_NAME, ifstream);
    EXPECT_EQ(data.get(), nullptr);
}

TEST_F(FlatbuffersParserLibTest, loadFailedWithSeekgFailed)
{
    MockStdifstream ifstream;
    EXPECT_CALL(ifstream, open)
        .Times(1);

    EXPECT_CALL(ifstream, is_open)
        .WillOnce(Return(true));

    EXPECT_CALL(ifstream, tellg)
        .WillOnce(Return(10));

    int tmp = 0;
    EXPECT_CALL(ifstream, seekg)
        .Times(1)
        .WillOnce(ReturnRef(tmp));

    EXPECT_CALL(ifstream, bad)
        .WillOnce(Return(false))
        .WillOnce(Return(true));

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    auto data = parser.load(NORMAL_EMPTY_FILE_FULL_PATH_NAME, ifstream);
    // EXPECT_EQ(data.get(), nullptr);
}

TEST_F(FlatbuffersParserLibTest, get_config_filesDirNameMatchGlob)
{
    std::vector<std::string> file_list;

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    // directory name is prd_ThisIsADirectory_flatcfg.bin
    parser.get_config_files(file_list);
}

TEST_F(FlatbuffersParserLibTest, get_config_filesglobNoMatch)
{
    std::vector<std::string> file_list;

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    FailGlobIn(1, GLOB_NOMATCH);
    // directory name is prd_ThisIsADirectory_flatcfg.bin
    parser.get_config_files(file_list);
}

TEST_F(FlatbuffersParserLibTest, get_config_filesglobFailed)
{
    std::vector<std::string> file_list;

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    FailGlobIn(1, -3);
    // directory name is prd_ThisIsADirectory_flatcfg.bin
    parser.get_config_files(file_list);
}

TEST_F(FlatbuffersParserLibTest, get_config_filesRegexNotMatched)
{
    std::vector<std::string> file_list;

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR, "prd_(.*)_flatcfg\\.binary"};
    // directory name is prd_ThisIsADirectory_flatcfg.bin
    parser.get_config_files(file_list);
}

TEST_F(FlatbuffersParserLibTest, get_config_filesModuleNameEmpty)
{
    std::vector<std::string> file_list;

    fbs::FlatbuffersParser parser{NORMAL_XML_DIR};
    // prd__flatcfg.bin
    parser.get_config_files(file_list);
}



} /* namespace testing */
} /* namespace prd */
