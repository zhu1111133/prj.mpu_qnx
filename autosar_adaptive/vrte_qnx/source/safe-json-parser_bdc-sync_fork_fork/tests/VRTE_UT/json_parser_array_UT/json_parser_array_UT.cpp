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
#define private public
#include <tests/mocks/mock_json_parser.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>
#include <tests/mocks/mock_json_input.h>
#include <tests/mocks/mock_json_factory.h>
#include <json/json_parser_base.cpp>
#include <json/json_parser_array.cpp>
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem* mock_item;

class UnittestJsonParserArray : public testing::Test
{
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
    static JsonError eat_char(JsonInputInterface& interface)
    {
        char c;
        (void)interface.get(c);
        return JsonError::JSON_NO_ERROR;
    }
    template <char T>
    static JsonError get_first_char_after_whiterspace_value(JsonInputInterface&, char& c)
    {
        c = T;
        return JsonError::JSON_NO_ERROR;
    }
    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserArrayItem)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_array_ut
{
/// @page JsonParserArrayUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserArray
///      :id: TS_UT_JSON_PARSER_ARRAY
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserArrayItem class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success and test defaults
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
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


/// @brief Add object storer always fails
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, AddObjectStorerAlwaysFails)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_FALSE(json_parser_array_item->add_object_storer(m_storer, "name"));
}
/// @brief Add array storer always fails
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, AddArrayStorerAlwaysFails)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_FALSE(json_parser_array_item->add_array_storer(m_storer));
}


/// @brief Finish array success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, FinishArraySuccess)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_array_item->finish_array());
}
/// @brief Finish array close and leave failure
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, FinishArrayCloseAndLeaveFailure)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_STORER_ERROR, json_parser_array_item->finish_array());
}
/// @brief Finish array decrement caller fails
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, FinishArrayDecrementCallerFails)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_CALL_ERROR, json_parser_array_item->finish_array());
}


/// @brief Parse empty success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseEmptySuccess)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<']'>));

    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse empty finish failure
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseEmptyFinishFailure)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<']'>));

    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_CALL_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse increment call deepness failed
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseIncrementCallDeepnessFailed)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_CALL_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse wrong char at beginning
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseWrongCharAtBeginning)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse get char after whitespace failed
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseGetCharAfterWhitespaceFailed)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Return(JsonError::JSON_MEMORY_ERROR));
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR,
              json_parser_array_item->parse(m_input)); // JSON_MEMORY_ERROR from "GetFirstCharAfterWhiterspace"
}
/// @brief Parse get char after whitespace failed other return value
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseGetCharAfterWhitespaceFailedOtherReturnValue)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_array_item->parse(m_input)); // JSON_PARSE_ERROR from "GetFirstCharAfterWhiterspace"
}
/// @brief Parse item creation failed
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseItemCreationFailed)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(nullptr));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, json_parser_array_item->parse(m_input));
}
/// @brief Parse sub item failed
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseSubItemFailed)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_MEMORY_ERROR));
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR, json_parser_array_item->parse(m_input)); // return value from "ParseImpl"
}
/// @brief Parse sub item fails other return value
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseSubItemFailsOtherReturnValue)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_array_item->parse(m_input)); // return value from "ParseImpl"
}
/// @brief Parse sub item destroy failure
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseSubItemDestroyFailure)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('['));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse stream ends after sub item failure
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseStreamEndsAfterSubItemFailure)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('[')).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse wrong char after sub item
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseWrongCharAfterSubItem)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('[')).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse after sub item success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseAfterSubItemSuccess)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('[')).WillOnce(Return(']'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory).WillOnce(Return(true));
    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}
/// @brief Parse twice success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserArray, ParseTwiceSuccess)
{
    JsonParserArrayItem* json_parser_array_item = new (m_memory) JsonParserArrayItem(m_parser);
    EXPECT_CALL(m_parser, IncrementCallerDeepness).WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('[')).WillOnce(Return(',')).WillOnce(Return(']'));
    EXPECT_CALL(m_parser, GetFirstCharAfterWhiterspace).WillOnce(Invoke(get_first_char_after_whiterspace_value<'x'>));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item)).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char)).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory).WillOnce(Return(true)).WillOnce(Return(true));
    //  FinishArraySuccess sequence
    EXPECT_CALL(*MockJsonParser_storer, CloseArrayAndLeaveSubnodeImpl).WillOnce(Return(true));
    EXPECT_CALL(m_parser, DecrementCallerDeepness).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_array_item->parse(m_input));
}

} // namespace json_parser_array_ut

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
