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
#define private public
#include "mock_json_parser.h"
#include "mock_json_parser_base.h"
#include "mock_json_storer.h"
#include "mock_json_input.h"
#include "mock_json_factory.h"
#include "json_parser_base.cpp"
#include "json_parser_object.cpp"
#undef private

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem *mock_item;

class UnittestJsonParserObject : public testing::Test {
public:
    static void SetUpTestCase()
    {
        MockJsonParserBaseItem::m_parser = new bosch::vrte::json::MockJsonParser();
        mock_item = new MockJsonParserBaseItem();
        MockJsonParser_storer = new MockJsonStorer();
    }
    static void TearDownTestCase()
    {
        delete mock_item;
        mock_item = nullptr;
        delete MockJsonParserBaseItem::m_parser;
        MockJsonParserBaseItem::m_parser = nullptr;
        delete MockJsonParser_storer;
        MockJsonParser_storer = nullptr;
    }
    void SetUp() override
    {
        m_input.m_block_forever = false;
        m_input.m_get_called_before = false;
        m_input.m_take_lastchar = false;
    }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
        Mock::VerifyAndClearExpectations(MockJsonParserBaseItem::m_parser);
    }
    static JsonError eat_char(JsonInputInterface &interface)
    {
        char c;
        (void)interface.get(c);
        return JSON_NO_ERROR;
    }
    template <char T> static JsonError get_first_char_after_whiterspace_value(JsonInputInterface &, char &c) {
        c = T;
        return JSON_NO_ERROR;
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserObjectItem)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParserObject</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, CreateWithSuccessAndTestDefaults)
{
    JsonParserObjectItem json_parser_object_item(m_parser);
    EXPECT_FALSE(json_parser_object_item.is_whitespace());
    EXPECT_FALSE(json_parser_object_item.is_string());
    EXPECT_FALSE(json_parser_object_item.is_simple_type());
    EXPECT_FALSE(json_parser_object_item.is_array());
    EXPECT_TRUE(json_parser_object_item.is_object());
    EXPECT_EQ(0, strcmp("OBJECT", json_parser_object_item.c_str()));
}

//
///<dt>Description</dt><dd>AddObjectStorerAlwaysFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, AddObjectStorerAlwaysFails)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_FALSE(json_parser_object_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>AddArrayStorerAlwaysFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, AddArrayStorerAlwaysFails)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_FALSE(json_parser_object_item->add_array_storer(m_storer));
}

//
///<dt>Description</dt><dd>FinishArraySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, FinishArraySuccess)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_object_item->finish_object());
}
///<dt>Description</dt><dd>FinishArrayCloseAndLeaveFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, FinishArrayCloseAndLeaveFailure)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(false));
    EXPECT_EQ(JSON_STORER_ERROR, json_parser_object_item->finish_object());
}
///<dt>Description</dt><dd>FinishArrayDecrementCallerFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, FinishArrayDecrementCallerFails)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_object_item->finish_object());
}

//
///<dt>Description</dt><dd>ParseEmptySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseEmptySuccess)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'}'>));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseEmptyFinishFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseEmptyFinishFailure)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'}'>));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseIncrementCallDeepnessFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseIncrementCallDeepnessFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWrongCharAtBeginning Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseWrongCharAtBeginning)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseGetCharAfterWhitespaceFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseGetCharAfterWhitespaceFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Return(JSON_MEMORY_ERROR));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input)); // JSON_MEMORY_ERROR from "GetFirstCharAfterWhiterspace"
}

///<dt>Description</dt><dd>ParseGetCharAfterWhitespaceFailedOhterValue Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseGetCharAfterWhitespaceFailedOhterValue)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input)); // JSON_PARSE_ERROR from "GetFirstCharAfterWhiterspace"
}
///<dt>Description</dt><dd>ParseStringItemCreationFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseStringItemCreationFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(nullptr));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStringItemWrongType Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseStringItemWrongType)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(false));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStringItemParseError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseStringItemParseError)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));  // JSON_PARSE_ERROR from "ParseImpl"
}
///<dt>Description</dt><dd>ParseStringItemParseErrorOtherValue Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseStringItemParseErrorOtherValue)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_OUT_OF_MEMORY));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));  // JSON_OUT_OF_MEMORY from "ParseImpl"
}
///<dt>Description</dt><dd>ParseSecondWhitespaceError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseSecondWhitespaceError)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));  // JSON_PARSE_ERROR from second "get_first_char_after_whiterspace_value" call
}
///<dt>Description</dt><dd>ParseSecondWhitespaceErrorOtherValue Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseSecondWhitespaceErrorOtherValue)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Return(JSON_OUT_OF_MEMORY));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));  // JSON_MEMORY_ERROR from second "get_first_char_after_whiterspace_value" call
}
///<dt>Description</dt><dd>ParseNoColonSecondWhitespaceError Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseNoColonSecondWhitespaceError)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseValueItemCreationFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseValueItemCreationFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseValueItemParseFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseValueItemParseFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));   // return value from second "ParseImpl"
}
///<dt>Description</dt><dd>ParseValueItemParseFailedOtherValue Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseValueItemParseFailedOtherValue)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_MEMORY_ERROR));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input));   // return value from second "ParseImpl"
}
///<dt>Description</dt><dd>ParseValueItemDestroyFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseValueItemDestroyFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStringItemDestroyFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseStringItemDestroyFailed)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseNoCharAfterStringItem Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseNoCharAfterStringItem)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWrongCharAfterStringItem Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseWrongCharAfterStringItem)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{')) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseCloseBrackedAfterStringItemSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseCloseBrackedAfterStringItemSuccess)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{')) .WillOnce(Return('}'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str) .Times(1);
    EXPECT_CALL(*mock_item, SetName) .Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));

    EXPECT_EQ(JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseTwoloopsSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserObject, ParseTwoloopsSuccess)
{
    JsonParserObjectItem *json_parser_object_item = new(m_memory)JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('{')) .WillOnce(Return(',')) .WillOnce(Return('}'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>))
                .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>)) .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str) .Times(2);
    EXPECT_CALL(*mock_item, SetName) .Times(2);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(true));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));

    EXPECT_EQ(JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
