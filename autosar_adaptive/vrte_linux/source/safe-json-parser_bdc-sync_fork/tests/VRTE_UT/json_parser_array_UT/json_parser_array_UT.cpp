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
#include "json_parser_array.cpp"
#undef private

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem *mock_item;

class UnittestJsonParserArray : public testing::Test {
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
    char m_memory[sizeof(JsonParserArrayItem)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of JsonParserArray class</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, CreateWithSuccessAndTestDefaults)
{
    JsonParserArrayItem json_parser_array_item(m_parser);
    EXPECT_FALSE(json_parser_array_item.is_whitespace());
    EXPECT_FALSE(json_parser_array_item.is_string());
    EXPECT_FALSE(json_parser_array_item.is_simple_type());
    EXPECT_TRUE(json_parser_array_item.is_array());
    EXPECT_FALSE(json_parser_array_item.is_object());
    EXPECT_EQ(0, strcmp("ARRAY", json_parser_array_item.c_str()));
}

//
///<dt>Description</dt><dd>AddObjectStorerAlwaysFails test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, AddObjectStorerAlwaysFails)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_FALSE(json_parser_array_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>AddArrayStorerAlwaysFails test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, AddArrayStorerAlwaysFails)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_FALSE(json_parser_array_item->add_array_storer(m_storer));
}

//
///<dt>Description</dt><dd>FinishArraySuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, FinishArraySuccess)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_array_item->finish_array());
}
///<dt>Description</dt><dd>FinishArrayCloseAndLeaveFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, FinishArrayCloseAndLeaveFailure)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(false));
    EXPECT_EQ(JSON_STORER_ERROR, json_parser_array_item->finish_array());
}
///<dt>Description</dt><dd>FinishArrayDecrementCallerFails test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, FinishArrayDecrementCallerFails)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_array_item->finish_array());
}

//
///<dt>Description</dt><dd>ParseEmptySuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseEmptySuccess)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<']'>));

    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseEmptyFinishFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseEmptyFinishFailure)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<']'>));

    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseIncrementCallDeepnessFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseIncrementCallDeepnessFailed)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(false));
    EXPECT_EQ(JSON_CALL_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWrongCharAtBeginning test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseWrongCharAtBeginning)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseGetCharAfterWhitespaceFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseGetCharAfterWhitespaceFailed)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Return(JSON_MEMORY_ERROR));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_array_item->parse(m_input)); // JSON_MEMORY_ERROR from "GetFirstCharAfterWhiterspace"
}
///<dt>Description</dt><dd>ParseGetCharAfterWhitespaceFailedOtherReturnValue test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseGetCharAfterWhitespaceFailedOtherReturnValue)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_array_item->parse(m_input)); // JSON_PARSE_ERROR from "GetFirstCharAfterWhiterspace"
}
///<dt>Description</dt><dd>ParseItemCreationFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseItemCreationFailed)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(nullptr));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseSubItemFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseSubItemFailed)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_MEMORY_ERROR));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_array_item->parse(m_input)); // return value from "ParseImpl"
}
///<dt>Description</dt><dd>ParseSubItemFailsOtherReturnValue test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseSubItemFailsOtherReturnValue)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_array_item->parse(m_input)); // return value from "ParseImpl"
}
///<dt>Description</dt><dd>ParseSubItemDestroyFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseSubItemDestroyFailure)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStreamEndsAfterSubItemFailure test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseStreamEndsAfterSubItemFailure)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['))  .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWrongCharAfterSubItem test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseWrongCharAfterSubItem)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['))  .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseAfterSubItemSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseAfterSubItemSuccess)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['))  .WillOnce(Return(']'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseTwiceSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonParserArray, ParseTwiceSuccess)
{
    JsonParserArrayItem *json_parser_array_item = new(m_memory)JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('['))  .WillOnce(Return(',')) .WillOnce(Return(']'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace) .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));
    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl) .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness) .WillOnce(Return(true));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
