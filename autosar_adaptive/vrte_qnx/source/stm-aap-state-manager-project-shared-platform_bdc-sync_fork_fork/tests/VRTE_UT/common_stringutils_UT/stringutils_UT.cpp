//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_stringutils_UT/stringutils_UT.cpp
/// @brief     Unit tests for stringutils.cpp
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for stringutils.cpp.</ts_dd>

#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include <gtest/gtest.h>

#include <limits>
#include <string>

using namespace bosch::vrte::stm;

/// <dt>Description</dt><dd>Check that empty string returns empty vec.</dd>
/// <dt>Expected result</dt><dd>Returns empty vector.</dd>
TEST(StringUtils_Test, splitString_emptyString_emptyVec)
{
    EXPECT_EQ(bosch::vrte::stm::SplitString("", ',').size(), 0U);
}

/// <dt>Description</dt><dd>Check a string without the delimter.</dd>
/// <dt>Expected result</dt><dd>Returns a vector of size one with the input as the first element.</dd>
TEST(StringUtils_Test, splitString_noDelim_oneElementVec)
{
    const String str{"Hello World"};
    auto         vec = bosch::vrte::stm::SplitString(str, ',');

    EXPECT_EQ(vec.size(), 1U);
    EXPECT_EQ(*vec.begin(), str);
}

/// <dt>Description</dt><dd>Check a string with two delimiters.</dd>
/// <dt>Expected result</dt><dd>Returns a vector of size three with the correct three elements.</dd>
TEST(StringUtils_Test, splitString_twoDelimiters_threeElementVec)
{
    auto vec = bosch::vrte::stm::SplitString("abc;some;123", ';');

    EXPECT_EQ(vec.size(), 3U);
    EXPECT_STREQ(vec[0].c_str(), "abc");
    EXPECT_STREQ(vec[1].c_str(), "some");
    EXPECT_STREQ(vec[2].c_str(), "123");
}

/// <dt>Description</dt><dd>Check a string only a delimiter.</dd>
/// <dt>Expected result</dt><dd>Returns a vector of size two with two empty strings.</dd>
TEST(StringUtils_Test, splitString_onlyDelim_twoElementVec)
{
    auto vec = bosch::vrte::stm::SplitString("#", '#');

    EXPECT_EQ(vec.size(), 2U);
    EXPECT_TRUE(vec[0].empty());
    EXPECT_TRUE(vec[1].empty());
}

/// <dt>Description</dt><dd>Test empty vector.</dd>
/// <dt>Expected result</dt><dd>Empty string.</dd>
TEST(StringUtils_Test, joinStrings_emptyVec_emptyString)
{
    EXPECT_EQ(bosch::vrte::stm::JoinStrings({}, ',').size(), 0U);
}

/// <dt>Description</dt><dd>Test one element vector.</dd>
/// <dt>Expected result</dt><dd>String without delimiter.</dd>
TEST(StringUtils_Test, joinStrings_oneElementVec_stringWithoutDelimiter)
{
    EXPECT_STREQ(bosch::vrte::stm::JoinStrings({"foo"}, ',').c_str(), "foo");
}

/// <dt>Description</dt><dd>Test two element vector.</dd>
/// <dt>Expected result</dt><dd>String with one delimiter.</dd>
TEST(StringUtils_Test, joinStrings_twoElementVec_stringWithOneDelimiter)
{
    EXPECT_STREQ(bosch::vrte::stm::JoinStrings({"foo", "bar"}, ',').c_str(), "foo,bar");
}

bool splitAndJoin(const String& input)
{
    const char delim = ';';
    auto       vec   = bosch::vrte::stm::SplitString(input, delim);
    return input == bosch::vrte::stm::JoinStrings(vec, delim);
}

/// <dt>Description</dt><dd>Test SplitString and JoinStrings even each other out.</dd>
/// <dt>Expected result</dt><dd>The input of JoinString equals the output of SplitString.</dd>
TEST(StringUtils_Test, joinStringsAndSplitStrings__SplitAndJoinEventOut)
{
    EXPECT_TRUE(splitAndJoin(""));
    EXPECT_TRUE(splitAndJoin("foo"));
    EXPECT_TRUE(splitAndJoin("foo;"));
    EXPECT_TRUE(splitAndJoin(";foo"));
    EXPECT_TRUE(splitAndJoin(";foo;"));
    EXPECT_TRUE(splitAndJoin("foo;bar"));
    EXPECT_TRUE(splitAndJoin("foo;bar;"));
    EXPECT_TRUE(splitAndJoin(";foo;bar"));
    EXPECT_TRUE(splitAndJoin(";foo;bar;"));
    EXPECT_TRUE(splitAndJoin("foo;bar;baz"));
    EXPECT_TRUE(splitAndJoin("foo;bar;baz;"));
}

/// <dt>Description</dt><dd>Test ToLower with an empty input string.</dd>
/// <dt>Expected result</dt><dd>The output of ToLower is an empty string.</dd>
TEST(StringUtils_Test, ToLower_emptyString_emptyString)
{
    EXPECT_STREQ("", bosch::vrte::stm::ToLower("").c_str());
}

/// <dt>Description</dt><dd>Test ToLower with a mixed case input string.</dd>
/// <dt>Expected result</dt><dd>The output of ToLower is a lower case string.</dd>
TEST(StringUtils_Test, ToLower_mixedCase_lowerCase)
{
    EXPECT_STREQ("abcd efg", bosch::vrte::stm::ToLower("aBcD EfG").c_str());
}

/// <dt>Description</dt><dd>Test InList with an empty list.</dd>
/// <dt>Expected result</dt><dd>Result is false.</dd>
TEST(StringUtils_Test, InList_emptyList_false)
{
    EXPECT_FALSE(bosch::vrte::stm::InList("foo", {}));
}

/// <dt>Description</dt><dd>Test InList with an empty list.</dd>
/// <dt>Expected result</dt><dd>Result is true.</dd>
TEST(StringUtils_Test, InList_listContainingElement_true)
{
    EXPECT_TRUE(bosch::vrte::stm::InList("foo", {"foo", "bar"}));
    EXPECT_TRUE(bosch::vrte::stm::InList("foo", {"bar", "foo"}));
}

/// <dt>Description</dt><dd>Test RemoveFromList with an element that is not in list.</dd>
/// <dt>Expected result</dt><dd>Result is false and list is unchanged.</dd>
TEST(StringUtils_Test, RemoveFromList_elementNotInList_false)
{
    Vector<String> list = {"foo", "bar", "baz"};

    EXPECT_FALSE(bosch::vrte::stm::RemoveFromList("abc", list));

    EXPECT_EQ(list.size(), 3U);
    EXPECT_STREQ(list[0].c_str(), "foo");
    EXPECT_STREQ(list[1].c_str(), "bar");
    EXPECT_STREQ(list[2].c_str(), "baz");
}

/// <dt>Description</dt><dd>Test RemoveFromList with an element that is in list.</dd>
/// <dt>Expected result</dt><dd>Result is true and list is updated.</dd>
TEST(StringUtils_Test, RemoveFromList_elementInList_true)
{
    Vector<String> list = {"foo", "bar", "baz"};

    EXPECT_TRUE(bosch::vrte::stm::RemoveFromList("bar", list));

    EXPECT_EQ(list.size(), 2U);
    EXPECT_STREQ(list[0].c_str(), "foo");
    EXPECT_STREQ(list[1].c_str(), "baz");
}

/// <dt>Description</dt><dd>Test RemoveFromList with an element that is in list.</dd>
/// <dt>Expected result</dt><dd>Result is true and list is updated.</dd>
TEST(StringUtils_Test, RemoveFromList_elementInListTwice_true)
{
    Vector<String> list = {"foo", "bar", "bar", "baz"};

    EXPECT_TRUE(bosch::vrte::stm::RemoveFromList("bar", list));

    EXPECT_EQ(list.size(), 2U);
    EXPECT_STREQ(list[0].c_str(), "foo");
    EXPECT_STREQ(list[1].c_str(), "baz");
}

/// <dt>Description</dt><dd>Test convert string to uint16</dd>
/// <dt>Expected result</dt><dd>Result is true if converted successully and false for other cases</dd>
TEST(StringUtils_Test, ToUint16)
{
    uint16_t val;

    // Invalid values
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("x1", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("1,5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("1.5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("abc", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16(String(), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16("12 !", val));

    // Value too big
    uint32_t tooBig = static_cast<uint32_t>(std::numeric_limits<uint16_t>::max()) + 1U;
    EXPECT_FALSE(bosch::vrte::stm::ToUint16(String(std::to_string(tooBig)), val));
    int32_t tooBignegative = static_cast<int32_t>(std::numeric_limits<int16_t>::min()) - 1;
    EXPECT_FALSE(bosch::vrte::stm::ToUint16(String(std::to_string(tooBignegative)), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint16(String("99999999999999999999999999999999999"), val));

    // Allowed values
    EXPECT_TRUE(bosch::vrte::stm::ToUint16("0", val));
    EXPECT_EQ(val, 0);
    EXPECT_TRUE(bosch::vrte::stm::ToUint16("1", val));
    EXPECT_EQ(val, 1);
    EXPECT_TRUE(bosch::vrte::stm::ToUint16("42", val));
    EXPECT_EQ(val, 42);
    EXPECT_TRUE(bosch::vrte::stm::ToUint16(String(std::to_string(std::numeric_limits<uint16_t>::max())), val));
    EXPECT_EQ(val, std::numeric_limits<uint16_t>::max());

    // Value negative
    EXPECT_TRUE(bosch::vrte::stm::ToUint16("-1", val));
    EXPECT_EQ(val, 65535);
    EXPECT_TRUE(bosch::vrte::stm::ToUint16("-42", val));
    EXPECT_EQ(val, 65494);
}

/// <dt>Description</dt><dd>Test convert string to uint32</dd>
/// <dt>Expected result</dt><dd>Result is true if converted successully and false for other cases</dd>
TEST(StringUtils_Test, ToUint32)
{
    uint32_t val;

    // Invalid values
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("x1", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("1,5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("1.5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("abc", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32(String(), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32("12 !", val));

    // Value too big
    uint64_t tooBig = static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) + 1;
    EXPECT_FALSE(bosch::vrte::stm::ToUint32(String(std::to_string(tooBig)), val));
    int64_t tooBignegative = static_cast<int64_t>(std::numeric_limits<int32_t>::min()) - 1;
    EXPECT_FALSE(bosch::vrte::stm::ToUint32(String(std::to_string(tooBignegative)), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint32(String("99999999999999999999999999999999999"), val));

    // Allowed values
    EXPECT_TRUE(bosch::vrte::stm::ToUint32("0", val));
    EXPECT_EQ(val, 0U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint32("1", val));
    EXPECT_EQ(val, 1U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint32("42", val));
    EXPECT_EQ(val, 42U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint32(String(std::to_string(std::numeric_limits<uint32_t>::max())), val));
    EXPECT_EQ(val, std::numeric_limits<uint32_t>::max());

    // Value negative
    EXPECT_TRUE(bosch::vrte::stm::ToUint32("-1", val));
    EXPECT_EQ(val, 4294967295);
    EXPECT_TRUE(bosch::vrte::stm::ToUint32("-42", val));
    EXPECT_EQ(val, 4294967254);
}

/// <dt>Description</dt><dd>Test convert string to uint64</dd>
/// <dt>Expected result</dt><dd>Result is true if converted successully and false for other cases</dd>
TEST(StringUtils_Test, ToUint64)
{
    uint64_t val;

    // Invalid values
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("x1", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("1,5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("1.5", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("abc", val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64(String(), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64("12 !", val));

    // Value too big
    uint64_t tooBig = static_cast<uint64_t>(std::numeric_limits<uint64_t>::max()) + 1;
    EXPECT_TRUE(bosch::vrte::stm::ToUint64(String(std::to_string(tooBig)), val));
    EXPECT_FALSE(bosch::vrte::stm::ToUint64(String("99999999999999999999999999999999999"), val));

    // Allowed values
    EXPECT_TRUE(bosch::vrte::stm::ToUint64("0", val));
    EXPECT_EQ(val, 0U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint64("1", val));
    EXPECT_EQ(val, 1U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint64("42", val));
    EXPECT_EQ(val, 42U);
    EXPECT_TRUE(bosch::vrte::stm::ToUint64(String(std::to_string(std::numeric_limits<uint64_t>::max())), val));
    EXPECT_EQ(val, std::numeric_limits<uint64_t>::max());

    // Value negative
    EXPECT_TRUE(bosch::vrte::stm::ToUint64("-1", val));
    EXPECT_EQ(val, tooBig - 1);
    EXPECT_TRUE(bosch::vrte::stm::ToUint64("-42", val));
    EXPECT_EQ(val, tooBig - 42);
}

/// <dt>Description</dt><dd>Verify string equally</dd>
/// <dt>Expected result</dt><dd>Returns true of they are equal.</dd>
TEST(StringUtils_Test, CheckStringEqual)
{
    auto str1 = String("test");
    auto str2 = String("test");

    EXPECT_EQ(str1, str2);
}

/// <dt>Description</dt><dd>Check that empty string returns empty string.</dd>
/// <dt>Expected result</dt><dd>Returns empty String.</dd>
TEST(StringUtils_Test, splitStringAndGetLast_emptyString_emptyString)
{
    EXPECT_EQ(bosch::vrte::stm::SplitStringAndGetLast("", '/'), "");
}

/// <dt>Description</dt><dd>Check a string without the delimter.</dd>
/// <dt>Expected result</dt><dd>Returns a String same as Input</dd>
TEST(StringUtils_Test, splitStringAndGetLast_noDelim_sameInput)
{
    const String str{"MachineFG"};
    EXPECT_EQ(bosch::vrte::stm::SplitStringAndGetLast(str, '/'), str);
}

/// <dt>Description</dt><dd>Check a string with two delimiters.</dd>
/// <dt>Expected result</dt><dd>Returns the last element.</dd>
TEST(StringUtils_Test, splitStringAndGetLast_twoDelimiters_theLastElement)
{
    const String str{"/root/MachineFG"};
    EXPECT_EQ(bosch::vrte::stm::SplitStringAndGetLast(str, '/'), "MachineFG");
}

/// <dt>Description</dt><dd>Check a string only a delimiter.</dd>
/// <dt>Expected result</dt><dd>Returns a empty tring</dd>
TEST(StringUtils_Test, splitStringAndGetLast_onlyDelim_emptyString)
{
    EXPECT_EQ(bosch::vrte::stm::SplitStringAndGetLast("/", '/'), "");
}
