/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.

// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#define private public
#include <tests/mocks/mock_json_factory.h>
#include <tests/mocks/mock_json_input.h>
#include <tests/mocks/mock_json_parser.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>

#include <json/json_parser_base.cpp>
#include <json/json_parser_object.cpp>
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem* mock_item;

class UnittestJsonParserObject : public testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        MockJsonParserBaseItem::m_parser =
            new bosch::vrte::json::MockJsonParser();
        mock_item = new MockJsonParserBaseItem();
        MockJsonParser_storer = new MockJsonStorer();
    }

    static void
    TearDownTestCase()
    {
        delete mock_item;
        mock_item = nullptr;
        delete MockJsonParserBaseItem::m_parser;
        MockJsonParserBaseItem::m_parser = nullptr;
        delete MockJsonParser_storer;
        MockJsonParser_storer = nullptr;
    }

    void
    SetUp() override
    {
        m_input.m_block_forever = false;
        m_input.m_get_called_before = false;
        m_input.m_take_lastchar = false;
    }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
        Mock::VerifyAndClearExpectations(MockJsonParserBaseItem::m_parser);
    }

    static JsonError
    eat_char(JsonInputInterface& interface)
    {
        char c;
        (void)interface.get(c);
        return JsonError::JSON_NO_ERROR;
    }

    template <char T>
    static JsonError
    get_first_char_after_whiterspace_value(JsonInputInterface&, char& c)
    {
        c = T;
        return JsonError::JSON_NO_ERROR;
    }

    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserObjectItem)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_object_ut
{
/// @page JsonParserObjectUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserObject
///      :id: TS_UT_JSON_PARSER_OBJECT
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserObjectItem class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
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

/// @brief Add object storer always fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, AddObjectStorerAlwaysFails)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_FALSE(json_parser_object_item->add_object_storer(m_storer, "name"));
}

/// @brief Add array storer always fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, AddArrayStorerAlwaysFails)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_FALSE(json_parser_object_item->add_array_storer(m_storer));
}

/// @brief Finish array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, FinishArraySuccess)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_object_item->finish_object());
}

/// @brief Finish array close and leave failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, FinishArrayCloseAndLeaveFailure)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_STORER_ERROR, json_parser_object_item->finish_object());
}

/// @brief Finish array decrement caller fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, FinishArrayDecrementCallerFails)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_CALL_ERROR, json_parser_object_item->finish_object());
}

/// @brief Parse empty success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseEmptySuccess)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'}'>));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse empty finish failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseEmptyFinishFailure)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'}'>));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_CALL_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse increment call deepness failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseIncrementCallDeepnessFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_CALL_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse wrong char at beginning
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseWrongCharAtBeginning)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse get char after whitespace failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseGetCharAfterWhitespaceFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Return(JsonError::JSON_MEMORY_ERROR));
    EXPECT_EQ(
        JsonError::JSON_MEMORY_ERROR,
        json_parser_object_item->parse(
            m_input));  // JSON_MEMORY_ERROR from "GetFirstCharAfterWhiterspace"
}

/// @brief Parse get char after whitespace failed ohter value
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseGetCharAfterWhitespaceFailedOhterValue)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_object_item->parse(
                  m_input));  // JSON_PARSE_ERROR from "GetFirstCharAfterWhiterspace"
}

/// @brief Parse string item creation failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseStringItemCreationFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(nullptr));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));
}

/// @brief Parse string item wrong type
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseStringItemWrongType)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse string item parse error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseStringItemParseError)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_object_item->parse(
                  m_input));  // JSON_PARSE_ERROR from "ParseImpl"
}

/// @brief Parse string item parse error other value
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseStringItemParseErrorOtherValue)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_OUT_OF_MEMORY));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              json_parser_object_item->parse(
                  m_input));  // JSON_OUT_OF_MEMORY from "ParseImpl"
}

/// @brief Parse second whitespace error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseSecondWhitespaceError)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR,
        json_parser_object_item->parse(
            m_input));  // JSON_PARSE_ERROR from second "get_first_char_after_whiterspace_value" call
}

/// @brief Parse second whitespace error other value
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseSecondWhitespaceErrorOtherValue)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Return(JsonError::JSON_OUT_OF_MEMORY));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY,
        json_parser_object_item->parse(
            m_input));  // JSON_MEMORY_ERROR from second "get_first_char_after_whiterspace_value" call
}

/// @brief Parse no colon second whitespace error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseNoColonSecondWhitespaceError)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse value item creation failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseValueItemCreationFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_object_item->parse(m_input));
}

/// @brief Parse value item parse failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseValueItemParseFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_object_item->parse(
                  m_input));  // return value from second "ParseImpl"
}

/// @brief Parse value item parse failed other value
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseValueItemParseFailedOtherValue)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_MEMORY_ERROR));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR,
              json_parser_object_item->parse(
                  m_input));  // return value from second "ParseImpl"
}

/// @brief Parse value item destroy failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseValueItemDestroyFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse string item destroy failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseStringItemDestroyFailed)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('{'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_MEMORY_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse no char after string item
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseNoCharAfterStringItem)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('{'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse wrong char after string item
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseWrongCharAfterStringItem)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('{'))
        .WillOnce(Return('x'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse close bracked after string item success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseCloseBrackedAfterStringItemSuccess)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('{'))
        .WillOnce(Return('}'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str).Times(1);
    EXPECT_CALL(*mock_item, SetName).Times(1);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));

    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}

/// @brief Parse two loops success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserObject, ParseTwoloopsSuccess)
{
    JsonParserObjectItem* json_parser_object_item = new (m_memory)
        JsonParserObjectItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('{'))
        .WillOnce(Return(','))
        .WillOnce(Return('}'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace)
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>))
        .WillOnce(Invoke(get_first_char_after_whiterspace_value<':'>));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsString).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Invoke(eat_char))
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Invoke(eat_char));
    EXPECT_CALL(*mock_item, C_Str).Times(2);
    EXPECT_CALL(*mock_item, SetName).Times(2);
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true));

    //  FinishObjectSuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseObjectAndLeaveSubnodeImpl)
        .WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));

    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_object_item->parse(m_input));
}

}  // namespace json_parser_object_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
