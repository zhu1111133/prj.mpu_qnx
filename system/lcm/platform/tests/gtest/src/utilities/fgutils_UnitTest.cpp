#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include <vector>
#include <string>
#include "fgutils.hpp"
#include "stringutils.hpp"

namespace stm
{
namespace testing
{

TEST(FgUtilities_Test, CreateFGRequestData_emptyVecAndEmptyString_onlySeparator)
{
    std::string result{FUNCTION_GROUP_STATE_ADD_DELIMITER};
    EXPECT_STREQ(CreateFGRequestData({}, std::string("")).c_str(), result.c_str());
}

TEST(FgUtilities_Test, CreateFGRequestData_fullVecAndState_joinedString)
{
    std::string result =
        std::string("Fg1") + FUNCTION_GROUP_LIST_DELIMITER + "FG2" + FUNCTION_GROUP_STATE_ADD_DELIMITER + "State";
    EXPECT_STREQ(CreateFGRequestData({"Fg1", "FG2"}, "State").c_str(), result.c_str());
}


TEST(FgUtilities_Test, ParseFGRequestData_emptyString_false)
{
    std::vector<std::string> fgNames;
    std::string         state;
    EXPECT_FALSE(ParseFGRequestData(std::string(""), fgNames, state));
}


TEST(FgUtilities_Test, CreateFGRequestString_true)
{
    std::string         fgState{"State"};
    std::string         fgName{"Fg1"};
    std::string result = {"Fg1;State"};
    EXPECT_EQ(CreateFGRequestString(fgName,fgState), result);
}

TEST(FgUtilities_Test, ParseFGRequestData_oneFg_success)
{
    std::vector<std::string> fgNames;
    std::string         state;
    EXPECT_TRUE(ParseFGRequestData(std::string("FG1") + FUNCTION_GROUP_STATE_ADD_DELIMITER + "State", fgNames, state));
    EXPECT_EQ(fgNames.size(), 1);
    EXPECT_STREQ(fgNames[0].c_str(), "FG1");
    EXPECT_STREQ(state.c_str(), "State");
}

TEST(SharedPtrTest, BasicCreation) {
    auto ptr = stm_make_shared<int>(42);
    ASSERT_NE(ptr, nullptr);
    EXPECT_EQ(*ptr, 42);
}

TEST(UniquePtrTest, BasicCreation) {
    auto ptr = stm_make_unique<std::string>("Hello");
    ASSERT_NE(ptr, nullptr);
    EXPECT_STREQ(ptr->c_str(), "Hello");
}

}
}
