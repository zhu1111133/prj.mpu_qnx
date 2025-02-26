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

#define protected public
#define private public
#include "mock_json_parser_base.h"
#include "mock_json_storer.h"
#include "mock_json_input.h"
#include "mock_json_factory.h"
#undef protected
#include "json_parser.cpp"
#include "json_parser_base.cpp"

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class UnittestJsonParser : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockJsonParserBaseItem::m_parser = new bosch::vrte::json::MockJsonParser();
        mockJsonParserBaseItem = new bosch::vrte::json::MockJsonParserBaseItem();
    }
    static void TearDownTestCase()
    {
        delete mockJsonParserBaseItem;
        mockJsonParserBaseItem = nullptr;
        delete MockJsonParserBaseItem::m_parser;
        MockJsonParserBaseItem::m_parser = nullptr;
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
        EXPECT_FALSE(m_input.m_take_lastchar);
        EXPECT_FALSE(m_input.m_block_forever);
        EXPECT_FALSE(m_input.m_get_called_before);
        EXPECT_EQ(0U, m_input.m_pos);
        EXPECT_EQ(1U, m_input.m_line);
        EXPECT_EQ(0U, m_input.m_linepos);
        Mock::VerifyAndClearExpectations(mockJsonParserBaseItem);
        Mock::VerifyAndClearExpectations(&MockJsonParserBaseItem::m_parser);
    }
    MockJsonInput m_input;
};
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParser</ts_dd><ttd>

///<dt>Description</dt><dd>createAndDestroyJsonParser Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createAndDestroyJsonParser)
{
    char memory[1024];
    MockJsonStorer storer;
    EXPECT_NO_THROW(JsonParser(sizeof(memory), reinterpret_cast<void *>(memory), storer));
}
///<dt>Description</dt><dd>createBaseItemSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createBaseItemSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_NE(nullptr, parser.create(' '));
}
///<dt>Description</dt><dd>createBaseItemFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createBaseItemFailed)
{
    char memory[sizeof(MockJsonParserBaseItem)-1];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_EQ(nullptr, parser.create(' '));
}
///<dt>Description</dt><dd>AddExtraCharSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, AddExtraCharSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
}
///<dt>Description</dt><dd>AddExtraCharFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, AddExtraCharFailed)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
    EXPECT_FALSE(parser.add_extra_char());
}
///<dt>Description</dt><dd>SetoldMemorySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, SetoldMemorySuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
    EXPECT_TRUE(parser.set_old_memory(memory));
}
///<dt>Description</dt><dd>SetoldMemoryFailerTooHigh Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, SetoldMemoryFailerTooHigh)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_FALSE(parser.set_old_memory(memory));
}
///<dt>Description</dt><dd>IncrementCallerDeepnessSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, IncrementCallerDeepnessSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
}
///<dt>Description</dt><dd>IncrementCallerDeepnessFailertooDeep Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, IncrementCallerDeepnessFailertooDeep)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
    EXPECT_FALSE(parser.increment_caller_deepness());
}
///<dt>Description</dt><dd>ParseNormalStringMemoryError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, DecrementCallerDeepnessSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
    EXPECT_TRUE(parser.decrement_caller_deepness());
}
///<dt>Description</dt><dd>DecrementCallerDeepnessFailedTooLow Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, DecrementCallerDeepnessFailedTooLow)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void *>(memory), storer);
    EXPECT_FALSE(parser.decrement_caller_deepness());
}
///<dt>Description</dt><dd>ParseSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, ParseSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(' '));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_EQ(JSON_NO_ERROR, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position =0x9abcU;
    EXPECT_EQ(false, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(0x1234U, pos);            // because of no newline returned by "m_input"
    EXPECT_EQ(0x5678U, line);
    EXPECT_EQ(0x9abcU, line_position);
}
///<dt>Description</dt><dd>ParseNoCharacter Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, ParseNoCharacter)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, parser.parse(m_input, 1));
}
///<dt>Description</dt><dd>ParseFailureOutOfMemory Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, ParseFailureOutOfMemory)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(0, reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(' '));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position =0x9abcU;
    EXPECT_EQ(true, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(1U, pos);
    EXPECT_EQ(1U, line);
    EXPECT_EQ(1U, line_position);       // because of no newline returned by "m_input"
}
///<dt>Description</dt><dd>ParseFailureNoObject Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, ParseFailureNoObject)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('\n'));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()) .WillOnce(Return(false));
    EXPECT_EQ(JSON_PARSE_ERROR, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position =0x9abcU;
    EXPECT_EQ(true, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(1U, pos);
    EXPECT_EQ(2U, line);                // because of newline returned by "m_input"
    EXPECT_EQ(0U, line_position);
}
///<dt>Description</dt><dd>ParseFailureObjectParseFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, ParseFailureObjectParseFailed)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(' '));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_)) .WillOnce(Return(JSON_STORER_ERROR));
    EXPECT_EQ(JSON_STORER_ERROR, parser.parse(m_input, 1));
}
///<dt>Description</dt><dd>GetErrorTextNoError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextNoError)
{
    EXPECT_EQ(0, strcmp("no error", JsonParserInterface::get_error_text(JSON_NO_ERROR)));
}
///<dt>Description</dt><dd>GetErrorTextOutOfMemory Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextOutOfMemory)
{
    EXPECT_EQ(0, strcmp("internal memory exhausted", JsonParserInterface::get_error_text(JSON_OUT_OF_MEMORY)));
}
///<dt>Description</dt><dd>GetErrorTexParse Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTexParse)
{
    EXPECT_EQ(0, strcmp("parse error", JsonParserInterface::get_error_text(JSON_PARSE_ERROR)));
}
///<dt>Description</dt><dd>GetErrorTextCallDeepness Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextCallDeepness)
{
    EXPECT_EQ(0, strcmp("maximum caller deepness reached", JsonParserInterface::get_error_text(JSON_CALL_ERROR)));
}
///<dt>Description</dt><dd>GetErrorTextStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextStorer)
{
    EXPECT_EQ(0, strcmp("storer object reports an error", JsonParserInterface::get_error_text(JSON_STORER_ERROR)));
}
///<dt>Description</dt><dd>GetErrorTextMemory Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextMemory)
{
    EXPECT_EQ(0, strcmp("internal memory error", JsonParserInterface::get_error_text(JSON_MEMORY_ERROR)));
}
///<dt>Description</dt><dd>GetErrorTextUnknown Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetErrorTextUnknown)
{
    EXPECT_EQ(0, strcmp("unknown error", JsonParserInterface::get_error_text((JsonError)(-1))));
}
///<dt>Description</dt><dd>createParserSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createParserSuccess)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(sizeof(memory), memory, storer);
    EXPECT_NE(nullptr, result);
    EXPECT_EQ(memory, reinterpret_cast<void *>(result));
}
///<dt>Description</dt><dd>createParserFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createParserFailure)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(sizeof(memory)-1, memory, storer);
    EXPECT_EQ(nullptr, result);
}

///<dt>Description</dt><dd>createParserFailureNullptr Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createParserFailureNullptr)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(sizeof(memory), nullptr, storer);
    EXPECT_EQ(nullptr, result);
}

///<dt>Description</dt><dd>createParserFailureAlignment Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createParserFailureAlignment)
{
    char memory[sizeof(JsonParser)+1];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(sizeof(memory), memory+1, storer);
    EXPECT_EQ(nullptr, result);
}
///<dt>Description</dt><dd>createParserGetStorer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, createParserGetStorer)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(sizeof(memory), memory, storer);
    EXPECT_NE(nullptr, result);
    EXPECT_EQ(memory, reinterpret_cast<void *>(result));
    EXPECT_EQ(&storer, &(result->get_json_storer()));
}

///<dt>Description</dt><dd>GetFirstCharAfterWhiterspaceSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('a'));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_)) .WillOnce(Return(true));
    char c;
    EXPECT_EQ(JSON_NO_ERROR, parser.get_first_char_after_whiterspace(m_input, c));
    EXPECT_EQ('a', c);
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}
///<dt>Description</dt><dd>GetFirstCharAfterWhiterspaceOutOfMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceOutOfMemoryFailure)
{
    MockJsonStorer storer;
    JsonParser parser(0, nullptr, storer);
    char c;
    EXPECT_EQ(JSON_OUT_OF_MEMORY, parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}
///<dt>Description</dt><dd>GetFirstCharAfterWhiterspaceNoCharacterLeft Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceNoCharacterLeft)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_)) .WillOnce(Return(true));
    char c;
    EXPECT_EQ(JSON_PARSE_ERROR, parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}
///<dt>Description</dt><dd>GetFirstCharAfterWhiterspaceMemoryFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceMemoryFailure)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void *>(memory), storer);
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_)) .WillOnce(Return(false));
    char c;
    EXPECT_EQ(JSON_MEMORY_ERROR, parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
