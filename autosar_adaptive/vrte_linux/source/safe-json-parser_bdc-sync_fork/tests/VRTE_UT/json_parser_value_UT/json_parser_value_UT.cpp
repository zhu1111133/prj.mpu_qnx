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
#include "json_parser_value.cpp"
#undef private

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem *mock_item;

class UnittestJsonParserValue : public testing::Test {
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
    static JsonError eat_char_error(JsonInputInterface &interface)
    {
        char c;
        (void)interface.get(c);
        return JSON_PARSE_ERROR;
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserValueItem)];
};

MATCHER_P(StrPointerMatch, expected, "")
{
    return (0==strcmp(arg, expected));
}

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParserValue</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, CreateWithSuccessAndTestDefaults)
{
    JsonParserValueItem json_parser_value_item(m_parser);
    EXPECT_FALSE(json_parser_value_item.is_whitespace());
    EXPECT_FALSE(json_parser_value_item.is_string());
    EXPECT_FALSE(json_parser_value_item.is_simple_type());
    EXPECT_FALSE(json_parser_value_item.is_array());
    EXPECT_FALSE(json_parser_value_item.is_object());
    EXPECT_EQ(0, strcmp("VALUE", json_parser_value_item.c_str()));
}

//
///<dt>Description</dt><dd>AddObjectStorerAlwaysFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, AddObjectStorerAlwaysFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_FALSE(json_parser_value_item->add_object_storer(m_storer, "name"));
}
///<dt>Description</dt><dd>AddArrayStorerAlwaysFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, AddArrayStorerAlwaysFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_FALSE(json_parser_value_item->add_array_storer(m_storer));
}

//
///<dt>Description</dt><dd>StoreComplexValueIsObjectToArraySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToArraySuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl()) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsObjectToArrayFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToArrayFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl()) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsObjectToObjectSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToObjectSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test");
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToObjectImpl(StrPointerMatch("test"))) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsObjectToObjectFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToObjectFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test");
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToObjectImpl(StrPointerMatch("test"))) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsArrayToArraySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToArraySuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToArrayImpl()) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsArrayToArrayFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToArrayFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToArrayImpl()) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsArrayToObjectSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToObjectSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToObjectImpl(StrPointerMatch("test2"))) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueIsArrayToObjectFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToObjectFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()) .WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToObjectImpl(StrPointerMatch("test2"))) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreComplexValueNoArrayObjectDoNothingSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreComplexValueNoArrayObjectDoNothingSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()) .WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()) .WillOnce(Return(false));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(&json_parser_item));
}

//
///<dt>Description</dt><dd>StoreSimpleValueIsSimpleToArraySuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleToArraySuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()) .WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddArrayStorer(_)) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreSimpleValueIsSimpleToArrayFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleToArrayFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()) .WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddArrayStorer(_)) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_simple_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreSimpleValueIsSimpleNamedSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleNamedSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test3");
    EXPECT_CALL(json_parser_item, IsSimpleType()) .WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddObjectStorer(_, StrPointerMatch("test3"))) .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreSimpleValueIsSimpleNamedFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleNamedFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test3");
    EXPECT_CALL(json_parser_item, IsSimpleType()) .WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddObjectStorer(_, StrPointerMatch("test3"))) .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_simple_value(&json_parser_item));
}
///<dt>Description</dt><dd>StoreSimpleValueNoSimpleSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, StoreSimpleValueNoSimpleSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()) .WillOnce(Return(false));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(&json_parser_item));
}

//
///<dt>Description</dt><dd>ParseWithoutWhitespaceSimpleObjectSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseWithoutWhitespaceSimpleObjectSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(false)) .WillOnce(Return(false)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, IsSimpleType) .WillOnce(Return(false));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWithWhitespacesSimpleObjectSuccess Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseWithWhitespacesSimpleObjectSuccess)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false)) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_NO_ERROR)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, IsSimpleType) .WillOnce(Return(false));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStreamEndedFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseStreamEndedFailure)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseFirstCreationOfItemFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseFirstCreationOfItemFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(nullptr));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWhitespaceDestroyFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseWhitespaceDestroyFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStreamEndedAfterWhitespaceFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseStreamEndedAfterWhitespaceFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseAfterWhitespaceCreateFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseAfterWhitespaceCreateFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseAfterWhitespaceNextIsWhitespaceFails Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseAfterWhitespaceNextIsWhitespaceFails)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStoreComplexFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseStoreComplexFailed)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl) .WillOnce(Return(false));
    EXPECT_EQ(JSON_STORER_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseStoreSimpleFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseStoreSimpleFailed)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsSimpleType) .WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_item, AddArrayStorer) .WillOnce(Return(false));
    EXPECT_EQ(JSON_STORER_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseSecondDetryFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseSecondDetryFailed)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseReturnEarlyResult Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseReturnEarlyResult)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y')) .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Invoke(eat_char_error));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_EQ(JSON_PARSE_ERROR, json_parser_value_item->parse(m_input)); // JSON_PARSE_ERROR from "eat_char_error"
}
///<dt>Description</dt><dd>ParseThirdCreateFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseThirdCreateFailed)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item)) .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_EQ(JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}
///<dt>Description</dt><dd>ParseWhiteSpaceEndEndDestroyFailed Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserValue, ParseWhiteSpaceEndEndDestroyFailed)
{
    JsonParserValueItem *json_parser_value_item = new(m_memory)JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation) .WillOnce(Return('x')) .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item)) .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()) .WillOnce(Return(true)) .WillOnce(Return(false))  .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl) .WillOnce(Invoke(eat_char)) .WillOnce(Return(JSON_PARSE_ERROR)) .WillOnce(Return(JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory) .WillOnce(Return(true)) .WillOnce(Return(true)) .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject) .WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray) .WillRepeatedly(Return(false));
    EXPECT_EQ(JSON_MEMORY_ERROR, json_parser_value_item->parse(m_input)); // JSON_PARSE_ERROR from last mock_item.ParseImpl
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
