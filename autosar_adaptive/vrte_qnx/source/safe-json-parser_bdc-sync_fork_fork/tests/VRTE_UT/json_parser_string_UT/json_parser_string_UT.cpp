/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.

// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <tests/mocks/mock_json_parser.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>
#include <tests/mocks/mock_json_input.h>
#include <tests/mocks/mock_json_factory.h>
#include <json/json_parser_base.cpp>
#include <cstdlib> // include this before

static bool own_strtoul_failure = false;

static unsigned long int own_strtoul(const char* str, char** endptr, int base)
{
    if (own_strtoul_failure)
    {
        // no character consumed
        *endptr = (char*)str;
        return 0;
    }
    else
    {
        return strtoul(str, endptr, base);
    }
}

#define private public // five access to private functions for testing
#define strtoul own_strtoul
#include <json/json_parser_string.cpp>
#undef strtoul
#undef private

MATCHER_P(StrPointerMatch, expected, "") { return (0 == strcmp(arg, expected)); }

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class UnittestJsonParserString : public testing::Test
{
public:
    static constexpr const size_t MAX_STRING = 256;
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
    void SetUp() override { own_strtoul_failure = false; }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
    }
    void ParseEscapeCharacterFromStreamSuccess(const char c, const char c2)
    {
        JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
        EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(c));
        EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true));
        EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse_escaped(m_input));
        EXPECT_EQ(c2, json_parser_string_item->c_str()[0]);
        EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
    }
    void ParseEscapeCharacterFromStreamMemoryFailure(const char c)
    {
        JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
        EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(c));
        EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
        EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_escaped(m_input));
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserStringItem) + MAX_STRING];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_string_ut
{
/// @page JsonParserStringUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserString
///      :id: TS_UT_JSON_PARSER_STRING
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserStringItem class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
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

/// @brief Parse 4 hex 1 byte value success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex1ByteValueSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('A'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(1).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0x3a), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
}
/// @brief Parse 4 hex 2 byte value success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('b'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0xc2), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(static_cast<char>(0x8b), json_parser_string_item->c_str()[1]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[2]);
}
/// @brief Parse 4 hex 3 byte value success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex3ByteValueSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('8'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(3).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse_4hex(m_input));
    EXPECT_EQ(static_cast<char>(0xe8), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(static_cast<char>(0x82), json_parser_string_item->c_str()[1]);
    EXPECT_EQ(static_cast<char>(0x80), json_parser_string_item->c_str()[2]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[3]);
}
/// @brief Parse 4 hex 1 byte value out of memory
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex1ByteValueOutOfMemory)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex 2 byte value out of memory first byte
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueOutOfMemoryFirstByte)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('1'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex 2 byte value out of memory second byte
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex2ByteValueOutOfMemorySecondByte)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('1'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex 3 byte value out of memory first byte
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex3ByteValueOutOfMemoryFirstByte)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('1'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex 4 byte value out of memory second byte
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex4ByteValueOutOfMemorySecondByte)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('1'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex 4 byte value out of memore third byte
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4Hex4ByteValueOutOfMemoreThirdByte)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('1'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true)).WillOnce(Return(true)).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex strtoul failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4HexStrtoulFailed)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('A'));
    own_strtoul_failure = true;
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex too short stream failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4HexTooShortStreamFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex wrong char in stream failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4HexWrongCharInStreamFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex low char in stream failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4HexLowCharInStreamFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('0' - 1));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}
/// @brief Parse 4 hex wrong capital char in stream failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, Parse4HexWrongCapitalCharInStreamFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('3'))
        .WillOnce(Return('A' - 1));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_4hex(m_input));
}

/// @brief Parse escape no character from stream
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeNoCharacterFromStream)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse_escaped(m_input));
}
/// @brief Parse escape quote character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeQuoteCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('"', '"');
}
/// @brief Parse escape quote character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeQuoteCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('"');
}
/// @brief Parse escape back slash character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeBackSlashCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('\\', '\\');
}
/// @brief Parse escape back slash character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeBackSlashCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('\\');
}
/// @brief Parse escape slash character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeSlashCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('/', '/');
}
/// @brief Parse escape slash character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeSlashCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('/');
}
/// @brief Parse escape backspace character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeBackspaceCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('b', '\b');
}
/// @brief Parse escape backspace character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeBackspaceCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('b');
}
/// @brief Parse escape formfeed character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeFormfeedCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('f', '\f');
}
/// @brief Parse escape formfeed character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeFormfeedCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('f');
}
/// @brief Parse escape linefeed character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeLinefeedCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('n', '\n');
}
/// @brief Parse escape linefeed character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeLinefeedCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('n');
}
/// @brief Parse escape return character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeReturnCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('r', '\r');
}
/// @brief Parse escape return character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeReturnCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('r');
}
/// @brief Parse escape tab character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeTabCharacterFromStreamSuccess)
{
    ParseEscapeCharacterFromStreamSuccess('t', '\t');
}
/// @brief Parse escape tab character from stream memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeTabCharacterFromStreamMemoryFailure)
{
    ParseEscapeCharacterFromStreamMemoryFailure('t');
}
/// @brief Parse escape unicode character from stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeUnicodeCharacterFromStreamSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('u'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('4'))
        .WillOnce(Return('d'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse_escaped(m_input));
    EXPECT_EQ(static_cast<char>(0x4d), json_parser_string_item->c_str()[0]);
    EXPECT_EQ(0, json_parser_string_item->c_str()[1]);
}
/// @brief Parse escape unicode character from streamm memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapeUnicodeCharacterFromStreammMemoryFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('u'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return('4'))
        .WillOnce(Return('d'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse_escaped(m_input));
}

/// @brief Parse empty string success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEmptyStringSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('"')).WillOnce(Return('"'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
/// @brief Parse simple string success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseSimpleStringSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("hello", json_parser_string_item->c_str()));
}
/// @brief Parse missing first quote failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseMissingFirstQuoteFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('a'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
/// @brief Parse missing second quote failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseMissingSecondQuoteFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('"')).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("", json_parser_string_item->c_str()));
}
/// @brief Parse missing second quote failure after char
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseMissingSecondQuoteFailureAfterChar)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('a'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
}
/// @brief Parse escaped string success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapedStringSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('\\'))
        .WillOnce(Return('t'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_EQ(0, strcmp("\thello", json_parser_string_item->c_str()));
}
/// @brief Parse escaped string parse error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapedStringParseError)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('\\'))
        .WillOnce(Return('u'))
        .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_string_item->parse(m_input));
}
/// @brief Parse normal string memory error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseNormalStringMemoryError)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('"')).WillOnce(Return('t'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse(m_input));
}
/// @brief Parse escaped string memory error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseEscapedStringMemoryError)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('"')).WillOnce(Return('\\')).WillOnce(Return('t'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_string_item->parse(m_input));
}

/// @brief Parse and add object storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseAndAddObjectStorerSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToObjectImpl(StrPointerMatch("name"), StrPointerMatch("hello")))
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_string_item->add_object_storer(m_storer, "name"));
}
/// @brief Parse and add object storer failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseAndAddObjectStorerFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToObjectImpl(StrPointerMatch("name"), StrPointerMatch("hello")))
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_string_item->add_object_storer(m_storer, "name"));
}

/// @brief Parse and add array storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseAndAddArrayStorerSuccess)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToArrayImpl(StrPointerMatch("hello"))).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_string_item->add_array_storer(m_storer));
}
/// @brief Parse and add array storer failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserString, ParseAndAddArrayStorerFailure)
{
    JsonParserStringItem* json_parser_string_item = new (m_memory) JsonParserStringItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('"'))
        .WillOnce(Return('h'))
        .WillOnce(Return('e'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'))
        .WillOnce(Return('o'))
        .WillOnce(Return('"'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_string_item->parse(m_input));
    EXPECT_CALL(m_storer, AddStringToArrayImpl(StrPointerMatch("hello"))).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_string_item->add_array_storer(m_storer));
}

} // namespace json_parser_string_ut

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
