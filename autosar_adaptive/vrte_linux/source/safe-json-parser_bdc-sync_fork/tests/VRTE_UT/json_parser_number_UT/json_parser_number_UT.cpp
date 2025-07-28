/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_json_parser.h"
#include "mock_json_parser_base.h"
#include "mock_json_storer.h"
#include "mock_json_input.h"
#include "mock_json_factory.h"
#include "json_parser_base.cpp"

#define private public  // five access to private functions for testing
#include "json_parser_number.cpp"
#undef private

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class UnittestJsonParserNumber : public testing::Test {
public:
    static constexpr const size_t MAX_STRING = 256;
    static void SetUpTestCase()
    {
    }
    static void TearDownTestCase()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserNumberItem) + MAX_STRING];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParserNumber</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, CreateWithSuccessAndTestDefaults)
{
    JsonParserNumberItem json_parser_number_item(m_parser);
    EXPECT_FALSE(json_parser_number_item.is_whitespace());
    EXPECT_FALSE(json_parser_number_item.is_string());
    EXPECT_TRUE(json_parser_number_item.is_simple_type());
    EXPECT_FALSE(json_parser_number_item.is_array());
    EXPECT_FALSE(json_parser_number_item.is_object());
    // initial number must be empty
    EXPECT_EQ(0, strcmp("", json_parser_number_item.c_str()));
}

#define CHECK_RANGE(F, c1, c2) \
    for(int i=0; i < 256; ++i) \
    { \
        MockJsonInput input; \
        EXPECT_CALL(input, GetcImplementation()) .WillOnce(Return(static_cast<char>(i))); \
        if (i >= c1 && i <= c2) \
        { \
            EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)); \
            EXPECT_EQ(JSON_NO_ERROR, F(input)); \
        } \
        else \
        { \
            EXPECT_EQ(JSON_PARSE_ERROR, F(input)); \
        } \
    } \
///<dt>Description</dt><dd>TestSimpleFunctions Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, TestSimpleFunctions)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    CHECK_RANGE(json_parser_number_item->parse_sign, '-', '-');
    CHECK_RANGE(json_parser_number_item->parse_zero, '0', '0');
    CHECK_RANGE(json_parser_number_item->parse_digit1to9, '1', '9');
    CHECK_RANGE(json_parser_number_item->parse_digit, '0', '9');
    CHECK_RANGE(json_parser_number_item->parse_dot, '.', '.');
}

//
///<dt>Description</dt><dd>ParseExponentEndOfStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentEndOfStreamSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('E')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(1) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentBigEPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentBigEPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('E')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(1) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentBigEPlusPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentBigEPlusPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('E')) .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentBigEMinusPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentBigEMinusPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('E')) .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentLittleEPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('e')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(1) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentLittleEPlusPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEPlusPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('e')) .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentLittleEMinusPrefixSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEMinusPrefixSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    MockJsonInput m_input;
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('e')) .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentLittleEMinusPrefixFirstAddExtraCharFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEMinusPrefixFirstAddExtraCharFailed)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentLittleEMinusPrefixSecondAddExtraCharFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEMinusPrefixSecondAddExtraCharFailed)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('e')) .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentStreamEnded Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentStreamEnded)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}
///<dt>Description</dt><dd>ParseExponentNoExponent Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseExponentNoExponent)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(' '));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse_exponent_prefix(m_input));
}

//
///<dt>Description</dt><dd>ParseNoDigitFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNoDigitFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse_digits(m_input));
}
///<dt>Description</dt><dd>ParseOneDigitSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseOneDigitSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_digits(m_input));
}
///<dt>Description</dt><dd>ParseTenDigitSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseTenDigitSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('1')) .WillOnce(Return('2')) .WillOnce(Return('3')) .WillOnce(Return('4'))
            .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('7')) .WillOnce(Return('8')) .WillOnce(Return('9')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(10) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse_digits(m_input));
}
///<dt>Description</dt><dd>ParseOneDigitOutOfMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseOneDigitOutOfMemoryFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse_digits(m_input));
}

//
///<dt>Description</dt><dd>ParseSimpleNumberSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseSimpleNumberSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('1')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("10", json_parser_number_item->c_str()));
}
//
///<dt>Description</dt><dd>ParseZeroSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseZeroSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(1) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("0", json_parser_number_item->c_str()));
}
///<dt>Description</dt><dd>ParseNumberZeroWithExponentSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberZeroWithExponentSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-')) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('E')) .WillOnce(Return('+')) .WillOnce(Return('8')) .WillOnce(Return('9')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(10) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("-0.432E+89", json_parser_number_item->c_str()));
}
///<dt>Description</dt><dd>ParseNumberNonZeroWithExponentSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNonZeroWithExponentSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('-')) .WillOnce(Return('8')) .WillOnce(Return('9')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(10) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("56.432e-89", json_parser_number_item->c_str()));
}
///<dt>Description</dt><dd>ParseWithExponentTwiceLittleEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceLittleEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(7) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentTwiceLittleEWithBigEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceLittleEWithBigEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(7) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentTwiceBigEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceBigEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('E')) .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(7) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentTwiceBigEWithLittleEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceBigEWithLittleEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('E')) .WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(7) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentTwicePlusFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwicePlusFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('+')) .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(8) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentTwiceMinusFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceMinusFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('-')) .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(8) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentPlusMinusFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentPlusMinusFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('+')) .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(8) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithExponentMinusPlusFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseWithExponentMinusPlusFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('5')) .WillOnce(Return('6')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('e')) .WillOnce(Return('-')) .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(8) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberExponentBrokenFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberExponentBrokenFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-')) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('4')) .WillOnce(Return('3'))
            .WillOnce(Return('2')) .WillOnce(Return('4')) .WillOnce(Return('6')) .WillOnce(Return('8')) .WillOnce(Return('E')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(10) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNoNumberFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNoNumberFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNegativeOutOfMemory Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNegativeOutOfMemory)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumber0OutOfMemoryZero Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryZero)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumber0OutOfMemoryDot Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryDot)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('.'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumber0OutOfMemoryDigitAfterDot Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryDigitAfterDot)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNone0OutOfMemoryDigit Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryDigit)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNone0OutOfMemorySecondDigit Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemorySecondDigit)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNone0OutOfMemoryDot Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryDot)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('.'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberNone0OutOfMemoryAfterDot Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryAfterDot)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('.')) .WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNumberOutOfMemoryExponentPrefix Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberOutOfMemoryExponentPrefix)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

//
///<dt>Description</dt><dd>ParseNumberAndGetDouble Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndGetDouble)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(4) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(40.5, json_parser_number_item->get_double_value());
}
///<dt>Description</dt><dd>ParseNumberAndGetInt Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndGetInt)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(4) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(40, json_parser_number_item->get_int_value());
}


//
///<dt>Description</dt><dd>ParseNumberAndCheckIntSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntNegativeSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntNegativeSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-')) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntTooMuchDigitsFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntTooMuchDigitsFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
            .WillOnce(Return('1')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5'))
            .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5'))
            .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckNegativeIntTooMuchDigitsFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckNegativeIntTooMuchDigitsFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-'))
            .WillOnce(Return('1')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5'))
            .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5'))
            .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('5')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntLimitReachedSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntLimitReachedSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
            .WillOnce(Return('2')) .WillOnce(Return('1')) .WillOnce(Return('4')) .WillOnce(Return('7'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return('3')) .WillOnce(Return('6'))
            .WillOnce(Return('4')) .WillOnce(Return('7')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntOverLimitReachedFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntOverLimitReachedFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
            .WillOnce(Return('2')) .WillOnce(Return('1')) .WillOnce(Return('4')) .WillOnce(Return('7'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return('3')) .WillOnce(Return('6'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckNegativeIntLimitReachedSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckNegativeIntLimitReachedSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-'))
            .WillOnce(Return('2')) .WillOnce(Return('1')) .WillOnce(Return('4')) .WillOnce(Return('7'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return('3')) .WillOnce(Return('6'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckNegativeIntOverLimitReachedFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckNegativeIntOverLimitReachedFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('-'))
            .WillOnce(Return('2')) .WillOnce(Return('1')) .WillOnce(Return('4')) .WillOnce(Return('7'))
            .WillOnce(Return('4')) .WillOnce(Return('8')) .WillOnce(Return('3')) .WillOnce(Return('6'))
            .WillOnce(Return('4')) .WillOnce(Return('9')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntDotFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntDotFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('.')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntBigEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntBigEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('E')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}
///<dt>Description</dt><dd>ParseNumberAndCheckIntLittleEFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntLittleEFailure)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('e')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

//
///<dt>Description</dt><dd>ParseNumberAndAddObjectIntToStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectIntToStorerSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToObjectImpl(_, 400)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>ParseNumberAndAddObjectIntToStorerFailureByStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectIntToStorerFailureByStorer)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToObjectImpl(_, 400)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>ParseNumberAndAddObjectDoubleToStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectDoubleToStorerSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('E')) .WillOnce(Return('2')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToObjectImpl(_, 400.0)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>ParseNumberAndAddObjectDoubleToStorerFailureByStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectDoubleToStorerFailureByStorer)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('E')) .WillOnce(Return('2')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToObjectImpl(_, 400.0)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_object_storer(m_storer, "name"));
}

//
///<dt>Description</dt><dd>ParseNumberAndAddArrayIntToStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayIntToStorerSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToArrayImpl(400)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_array_storer(m_storer));
}
///<dt>Description</dt><dd>ParseNumberAndAddArrayIntToStorerFailureByStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayIntToStorerFailureByStorer)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToArrayImpl(400)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_array_storer(m_storer));
}
///<dt>Description</dt><dd>ParseNumberAndAddArrayDoubleToStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayDoubleToStorerSuccess)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('E')) .WillOnce(Return('2')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToArrayImpl(400.0)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_array_storer(m_storer));
}
///<dt>Description</dt><dd>ParseNumberAndAddArrayDoubleToStorerFailureByStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayDoubleToStorerFailureByStorer)
{
    JsonParserNumberItem *json_parser_number_item = new(m_memory)JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('E')) .WillOnce(Return('2')) .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToArrayImpl(400.0)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_array_storer(m_storer));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
