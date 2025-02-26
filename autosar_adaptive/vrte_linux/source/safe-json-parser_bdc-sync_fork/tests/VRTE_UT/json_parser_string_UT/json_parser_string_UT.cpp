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
#include <cstdlib>  // include this before

static bool own_strtoul_failure = false;

static unsigned long int own_strtoul (const char* str, char** endptr, int base)
{
    if (own_strtoul_failure)
    {
        // no character consumed
        *endptr = (char *)str;
        return 0;
    }
    else
    {
        return strtoul(str, endptr, base);
    }
}

#define private public  // five access to private functions for testing
#define strtoul own_strtoul
#include "json_parser_string.cpp"
#undef strtoul
#undef private

MATCHER_P(StrPointerMatch, expected, "")
{
    return (0==strcmp(arg, expected));
}

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class UnittestJsonParserString : public testing::Test {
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
        own_strtoul_failure = false;
    }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
    }
    void ParseEscapeCharacterFromStreamSuccess(const char c, const char c2)
    {
        JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
        EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(c));
        EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true));
        EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse_escaped(m_input));
        EXPECT_EQ(c2, json_parser_string_item->c_str()[0]);
        EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
    }
    void ParseEscapeCharacterFromStreamMemoryFailure(const char c)
    {
        JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
        EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(c));
        EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
        EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_escaped(m_input));
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserStringItem) + MAX_STRING];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParserString</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, CreateWithSuccessAndTestDefaults)
{
    JsonParserStringItem json_parser_string_item(m_parser);
    EXPECT_FALSE(json_parser_string_item.is_whitespace());
    EXPECT_TRUE(json_parser_string_item.is_string());
    EXPECT_TRUE(json_parser_string_item.is_simple_type());
    EXPECT_FALSE(json_parser_string_item.is_array());
    EXPECT_FALSE(json_parser_string_item.is_object());
    // initial string must be empty
    EXPECT_EQ(0, strcmp("", json_parser_string_item.c_str()));
}

//
///<dt>Description</dt><dd>Parse4Hex1ByteValueSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex1ByteValueSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('A'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(1) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0x3a), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
}
///<dt>Description</dt><dd>Parse4Hex2ByteValueSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('b'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(2) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0xc2), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(static_cast<char>(0x8b), json_parser_string_item->c_str()[1]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[2]);
}
///<dt>Description</dt><dd>Parse4Hex3ByteValueSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex3ByteValueSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('8')) .WillOnce(Return('0')) .WillOnce(Return('8')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .Times(3) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0xe8), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(static_cast<char>(0x82), json_parser_string_item->c_str()[1]);
    EXPECT_EQ(static_cast<char>(0x80), json_parser_string_item->c_str()[2]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[3]);
}
///<dt>Description</dt><dd>Parse4Hex1ByteValueOutOfMemory Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex1ByteValueOutOfMemory)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4Hex2ByteValueOutOfMemoryFirstByte Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueOutOfMemoryFirstByte)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('1')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4Hex2ByteValueOutOfMemorySecondByte Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueOutOfMemorySecondByte)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('1')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4Hex3ByteValueOutOfMemoryFirstByte Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex3ByteValueOutOfMemoryFirstByte)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('1')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4Hex4ByteValueOutOfMemorySecondByte Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex4ByteValueOutOfMemorySecondByte)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('1')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4Hex4ByteValueOutOfMemoreThirdByte Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4Hex4ByteValueOutOfMemoreThirdByte)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('4')) .WillOnce(Return('1')) .WillOnce(Return('3')) .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4HexStrtoulFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4HexStrtoulFailed)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('A'));
    own_strtoul_failure = true;
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4HexTooShortStreamFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4HexTooShortStreamFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4HexWrongCharInStreamFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4HexWrongCharInStreamFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4HexLowCharInStreamFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4HexLowCharInStreamFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('0'-1));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
///<dt>Description</dt><dd>Parse4HexWrongCapitalCharInStreamFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, Parse4HexWrongCapitalCharInStreamFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('0')) .WillOnce(Return('0')) .WillOnce(Return('3')) .WillOnce(Return('A'-1));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}

//
///<dt>Description</dt><dd>ParseEscapeNoCharacterFromStream Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeNoCharacterFromStream)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse_escaped(m_input));
}
///<dt>Description</dt><dd>ParseEscapeQuoteCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeQuoteCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('"', '"');
}
///<dt>Description</dt><dd>ParseEscapeQuoteCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeQuoteCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('"');
}
///<dt>Description</dt><dd>ParseEscapeBackSlashCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeBackSlashCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('\\', '\\');
}
///<dt>Description</dt><dd>ParseEscapeBackSlashCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeBackSlashCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('\\');
}
///<dt>Description</dt><dd>ParseEscapeSlashCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeSlashCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('/', '/');
}
///<dt>Description</dt><dd>ParseEscapeSlashCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeSlashCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('/');
}
///<dt>Description</dt><dd>ParseEscapeBackspaceCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeBackspaceCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('b', '\b');
}
///<dt>Description</dt><dd>ParseEscapeBackspaceCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeBackspaceCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('b');
}
///<dt>Description</dt><dd>ParseEscapeFormfeedCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeFormfeedCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('f', '\f');
}
///<dt>Description</dt><dd>ParseEscapeFormfeedCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeFormfeedCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('f');
}
///<dt>Description</dt><dd>ParseEscapeLinefeedCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeLinefeedCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('n', '\n');
}
///<dt>Description</dt><dd>ParseEscapeLinefeedCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeLinefeedCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('n');
}
///<dt>Description</dt><dd>ParseEscapeReturnCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeReturnCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('r', '\r');
}
///<dt>Description</dt><dd>ParseEscapeReturnCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeReturnCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('r');
}
///<dt>Description</dt><dd>ParseEscapeTabCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeTabCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('t', '\t');
}
///<dt>Description</dt><dd>ParseEscapeTabCharacterFromStreamMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeTabCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('t');
}
///<dt>Description</dt><dd>ParseEscapeUnicodeCharacterFromStreamSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeUnicodeCharacterFromStreamSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('u')) .WillOnce(Return('0'))
            .WillOnce(Return('0')) .WillOnce(Return('4')) .WillOnce(Return('d'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse_escaped(m_input));
    EXPECT_EQ(static_cast<char>(0x4d), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
}
///<dt>Description</dt><dd>ParseEscapeUnicodeCharacterFromStreammMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapeUnicodeCharacterFromStreammMemoryFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('u')) .WillOnce(Return('0'))
            .WillOnce(Return('0')) .WillOnce(Return('4')) .WillOnce(Return('d'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse_escaped(m_input));
}

//
///<dt>Description</dt><dd>ParseEmptyStringSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEmptyStringSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('"'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
///<dt>Description</dt><dd>ParseSimpleStringSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseSimpleStringSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("hello", json_parser_string_item->c_str()));
}
///<dt>Description</dt><dd>ParseMissingFirstQuoteFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseMissingFirstQuoteFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('a'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
///<dt>Description</dt><dd>ParseMissingSecondQuoteFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseMissingSecondQuoteFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
///<dt>Description</dt><dd>ParseMissingSecondQuoteFailureAfterChar Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseMissingSecondQuoteFailureAfterChar)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('a')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseEscapedStringSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapedStringSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('\\')) .WillOnce(Return('t')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("\thello", json_parser_string_item->c_str()));
}
///<dt>Description</dt><dd>ParseEscapedStringParseError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapedStringParseError)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('\\')) .WillOnce(Return('u')) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNormalStringMemoryError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseNormalStringMemoryError)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('t'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseEscapedStringMemoryError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseEscapedStringMemoryError)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('\\')) .WillOnce(Return('t'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_string_item->parse(m_input));
}

//
///<dt>Description</dt><dd>ParseAndAddObjectStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseAndAddObjectStorerSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToObjectImpl(StrPointerMatch("name"), StrPointerMatch("hello"))) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_string_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>ParseAndAddObjectStorerFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseAndAddObjectStorerFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToObjectImpl(StrPointerMatch("name"), StrPointerMatch("hello"))) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_string_item->add_object_storer(m_storer, "name"));
}

//
///<dt>Description</dt><dd>ParseAndAddArrayStorerSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseAndAddArrayStorerSuccess)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToArrayImpl(StrPointerMatch("hello"))) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_string_item->add_array_storer(m_storer));
}
///<dt>Description</dt><dd>ParseAndAddArrayStorerFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserString, ParseAndAddArrayStorerFailure)
{
    JsonParserStringItem *json_parser_string_item = new(m_memory)JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('"')) .WillOnce(Return('h')) .WillOnce(Return('e'))
            .WillOnce(Return('l')) .WillOnce(Return('l')) .WillOnce(Return('o')) .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillRepeatedly(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToArrayImpl(StrPointerMatch("hello"))) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_string_item->add_array_storer(m_storer));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
