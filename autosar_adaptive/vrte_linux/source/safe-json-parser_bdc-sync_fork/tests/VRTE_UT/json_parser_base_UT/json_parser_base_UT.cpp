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

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class JsonParserBaseItemWithStringTest : public JsonParserBaseItemWithString {
public:
    JsonParserBaseItemWithStringTest(JsonParserInterface &parser) : JsonParserBaseItemWithString(parser) {}
    virtual JsonError parse(JsonInputInterface &) noexcept override { return JSON_NO_ERROR ;}
    virtual bool add_object_storer(JsonStorerInterface &, const char *) noexcept override { return false; };
    virtual bool add_array_storer(JsonStorerInterface &) noexcept override { return false; };
    using JsonParserBaseItemWithString::push_back;
};

class UnittestJsonParserBase : public testing::Test {
public:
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
    char m_memory[2+sizeof(JsonParserBaseItemWithStringTest)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of JsonParserBase class</ts_dd><ttd>

///<dt>Description</dt><dd>CreateInvalidWithSuccessAndTestDefaults test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, CreateInvalidWithSuccessAndTestDefaults)
{
    JsonParserInvalidItem json_parser_invalid_item(m_parser);
    EXPECT_FALSE(json_parser_invalid_item.is_whitespace());
    EXPECT_FALSE(json_parser_invalid_item.is_string());
    EXPECT_FALSE(json_parser_invalid_item.is_simple_type());
    EXPECT_FALSE(json_parser_invalid_item.is_array());
    EXPECT_FALSE(json_parser_invalid_item.is_object());
}

///<dt>Description</dt><dd>ParseInvalidFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, ParseInvalidFailure)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_invalid_item->parse(m_input));
}
///<dt>Description</dt><dd>InvalidCStrCheck test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidCStrCheck)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_EQ(0, strcmp("INVALID", json_parser_invalid_item->c_str()));
}

///<dt>Description</dt><dd>InvalidSetName test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidSetName)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_NO_THROW(json_parser_invalid_item->set_name("name"));
}
///<dt>Description</dt><dd>InvalidAddObjectStorer test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidAddObjectStorer)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_FALSE(json_parser_invalid_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>InvalidAddArrayStorer test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidAddArrayStorer)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_FALSE(json_parser_invalid_item->add_array_storer(m_storer));
}
///<dt>Description</dt><dd>InvalidDestroySuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidDestroySuccess)
{
    char m_memory_wrong[sizeof(JsonParserInvalidItem)];

    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory_wrong)JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_parser, SetOldMemory(m_memory_wrong)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_invalid_item->destroy());
}
///<dt>Description</dt><dd>InvalidDestroyFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidDestroyFailure)
{
    char m_memory_wrong[sizeof(JsonParserInvalidItem)];

    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory_wrong)JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_parser, SetOldMemory(m_memory_wrong)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_invalid_item->destroy());
}
///<dt>Description</dt><dd>InvalidParseCharNoStoreSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreSuccess)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}
///<dt>Description</dt><dd>InvalidParseCharNoStoreWrongCharFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreWrongCharFailure)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('y'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}
///<dt>Description</dt><dd>InvalidParseCharNoStoreStreamEmptyFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreStreamEmptyFailure)
{
    JsonParserInvalidItem *json_parser_invalid_item = new(m_memory)JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}
///<dt>Description</dt><dd>CreateBaseItemWithStringWithSuccessAndTestDefaults test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, CreateBaseItemWithStringWithSuccessAndTestDefaults)
{
    JsonParserBaseItemWithStringTest json_parser_base_item(m_parser);
    EXPECT_FALSE(json_parser_base_item.is_whitespace());
    EXPECT_FALSE(json_parser_base_item.is_string());
    EXPECT_TRUE(json_parser_base_item.is_simple_type());
    EXPECT_FALSE(json_parser_base_item.is_array());
    EXPECT_FALSE(json_parser_base_item.is_object());
}
///<dt>Description</dt><dd>BaseItemWithStringPushBackSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackSuccess)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_base_item->push_back('a'));
    EXPECT_EQ(0, strcmp("a", json_parser_base_item->c_str()));
}
///<dt>Description</dt><dd>BaseItemWithStringPushBackTwiceSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackTwiceSuccess)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_base_item->push_back('a'));
    EXPECT_TRUE(json_parser_base_item->push_back('b'));
    EXPECT_EQ(0, strcmp("ab", json_parser_base_item->c_str()));
}
///<dt>Description</dt><dd>BaseItemWithStringPushBackFails test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackFails)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_base_item->push_back('a'));
}

//
///<dt>Description</dt><dd>BaseItemWithStringParseCharWithStoreSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreSuccess)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_base_item->parse_char<'x'>(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharWithStoreWrongChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreWrongChar)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('y'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_base_item->parse_char<'x'>(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharWithStoreStreamEmpty test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreStreamEmpty)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_base_item->parse_char<'x'>(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharWithStoreOutOfMemory test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreOutOfMemory)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_base_item->parse_char<'x'>(m_input));
}

//
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreSuccess)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreSuccessUpperBound test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreSuccessUpperBound)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, AddExtraChar()) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreTooLowChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreTooLowChar)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('w'));
    EXPECT_EQ(JSON_PARSE_ERROR, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreTooHighChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreTooHighChar)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('z'));
    EXPECT_EQ(JSON_PARSE_ERROR, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreStreamEmpty test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreStreamEmpty)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}
///<dt>Description</dt><dd>BaseItemWithStringParseCharRangeWithStoreOutOfMemory test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreOutOfMemory)
{
    JsonParserBaseItemWithStringTest *json_parser_base_item = new(m_memory)JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar) .WillOnce(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, (json_parser_base_item->parse_char<'x','y'>)(m_input));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
