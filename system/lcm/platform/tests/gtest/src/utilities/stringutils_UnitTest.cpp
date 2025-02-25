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

TEST(StringUtils_Test, splitString_emptyString_emptyVec)
{
    EXPECT_EQ(SplitString("", ',').size(), 0U);
}

TEST(StringUtils_Test, ToLower_emptyString_emptyString)
{
    EXPECT_STREQ("", ToLower("").c_str());
}


TEST(StringUtils_Test, ToLower_mixedCase_lowerCase)
{
    EXPECT_STREQ("abcd efg", ToLower("aBcD EfG").c_str());
}


TEST(StringUtils_Test, InList_emptyList_false)
{
    EXPECT_FALSE(InList("foo", {}));
}

TEST(StringUtils_Test, InList_listContainingElement_true)
{
    EXPECT_TRUE(InList("foo", {"foo", "bar"}));
    EXPECT_TRUE(InList("foo", {"bar", "foo"}));
}

TEST(StringUtils_Test, ToUint16)
{
    uint16_t val;

    // Invalid values
    EXPECT_FALSE(ToUint16("", val));
    EXPECT_FALSE(ToUint16("x1", val));
}

TEST(StringUtils_Test, ToUint32)
{
    uint32_t val;

    // Invalid values
    EXPECT_FALSE(ToUint32("", val));
    EXPECT_FALSE(ToUint32("x1", val));
    EXPECT_FALSE(ToUint32("1,5", val));
    EXPECT_FALSE(ToUint32("1.5", val));
}


TEST(StringUtils_Test, ToUint64)
{
    uint64_t val;

    // Invalid values
    EXPECT_FALSE(ToUint64("", val));
    EXPECT_FALSE(ToUint64("x1", val));
    EXPECT_FALSE(ToUint64("1,5", val));
}

}
}
