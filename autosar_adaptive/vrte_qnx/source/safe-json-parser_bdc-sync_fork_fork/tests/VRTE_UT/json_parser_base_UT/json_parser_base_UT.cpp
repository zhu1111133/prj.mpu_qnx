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
#include <tests/mocks/mock_json_storer.h>
#include <tests/mocks/mock_json_input.h>

#include <json/json_parser_base.cpp>

using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class JsonParserBaseItemWithStringTest : public JsonParserBaseItemWithString
{
public:
    JsonParserBaseItemWithStringTest(JsonParserInterface& parser)
        : JsonParserBaseItemWithString(parser)
    { }

    virtual JsonError
    parse(JsonInputInterface&) noexcept override
    {
        return JsonError::JSON_NO_ERROR;
    }

    virtual bool
    add_object_storer(JsonStorerInterface&, const char*) noexcept override
    {
        return false;
    };

    virtual bool
    add_array_storer(JsonStorerInterface&) noexcept override
    {
        return false;
    };

    using JsonParserBaseItemWithString::push_back;
};

class UnittestJsonParserBase : public testing::Test
{
public:
    static void
    SetUpTestCase()
    { }

    static void
    TearDownTestCase()
    { }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        Mock::VerifyAndClearExpectations(&m_storer);
        Mock::VerifyAndClearExpectations(&m_parser);
        Mock::VerifyAndClearExpectations(&m_input);
    }

    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[2 + sizeof(JsonParserBaseItemWithStringTest)];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_invalid_item_ut
{
/// @page JsonParserInvalidItemUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserInvalidItem
///      :id: TS_UT_JSON_PARSER_INVALID_ITEM
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserInvalidItem class together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief Create invalid with success and test default
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, CreateInvalidWithSuccessAndTestDefaults)
{
    JsonParserInvalidItem json_parser_invalid_item(m_parser);
    EXPECT_FALSE(json_parser_invalid_item.is_whitespace());
    EXPECT_FALSE(json_parser_invalid_item.is_string());
    EXPECT_FALSE(json_parser_invalid_item.is_simple_type());
    EXPECT_FALSE(json_parser_invalid_item.is_array());
    EXPECT_FALSE(json_parser_invalid_item.is_object());
}

/// @brief Parse invalid failur
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, ParseInvalidFailure)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_invalid_item->parse(m_input));
}

/// @brief Invalid c str chec
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidCStrCheck)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_EQ(0, strcmp("INVALID", json_parser_invalid_item->c_str()));
}

/// @brief Invalid set nam
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidSetName)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_NO_THROW(json_parser_invalid_item->set_name("name"));
}

/// @brief Invalid add object store
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidAddObjectStorer)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_FALSE(json_parser_invalid_item->add_object_storer(m_storer, "name"));
}

/// @brief Invalid add array store
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidAddArrayStorer)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_FALSE(json_parser_invalid_item->add_array_storer(m_storer));
}

/// @brief Invalid destroy succes
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidDestroySuccess)
{
    char m_memory_wrong[sizeof(JsonParserInvalidItem)];

    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory_wrong)
        JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_parser, SetOldMemory(m_memory_wrong)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_invalid_item->destroy());
}

/// @brief Invalid destroy failur
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidDestroyFailure)
{
    char m_memory_wrong[sizeof(JsonParserInvalidItem)];

    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory_wrong)
        JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_parser, SetOldMemory(m_memory_wrong)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_invalid_item->destroy());
}

/// @brief Invalid parse char no store succes
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreSuccess)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}

/// @brief Invalid parse char no store wrong char failur
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreWrongCharFailure)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('y'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}

/// @brief Invalid parse char no store stream empty failur
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, InvalidParseCharNoStoreStreamEmptyFailure)
{
    JsonParserInvalidItem* json_parser_invalid_item = new (m_memory)
        JsonParserInvalidItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_invalid_item->parse_char_no_store<'x'>(m_input));
}

} // namespace json_parser_invalid_item_ut

namespace json_parser_base_item_with_string_ut
{
/// @page JsonParserBaseItemWithStringUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserBaseItemWithString
///      :id: TS_UT_JSON_PARSER_BASE_ITEM_WITH_STRING
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserBaseItemWithString class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create base item with string with success and test defaults
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, CreateBaseItemWithStringWithSuccessAndTestDefaults)
{
    JsonParserBaseItemWithStringTest json_parser_base_item(m_parser);
    EXPECT_FALSE(json_parser_base_item.is_whitespace());
    EXPECT_FALSE(json_parser_base_item.is_string());
    EXPECT_TRUE(json_parser_base_item.is_simple_type());
    EXPECT_FALSE(json_parser_base_item.is_array());
    EXPECT_FALSE(json_parser_base_item.is_object());
}

/// @brief Base item with string push back success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackSuccess)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_base_item->push_back('a'));
    EXPECT_EQ(0, strcmp("a", json_parser_base_item->c_str()));
}

/// @brief Base item with string push back twice success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackTwiceSuccess)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(true)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_base_item->push_back('a'));
    EXPECT_TRUE(json_parser_base_item->push_back('b'));
    EXPECT_EQ(0, strcmp("ab", json_parser_base_item->c_str()));
}

/// @brief Base item with string push back fails
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringPushBackFails)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_base_item->push_back('a'));
}

/// @brief Base item with string parse char with store success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreSuccess)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_base_item->parse_char<'x'>(m_input));
}

/// @brief Base item with string parse char with store wrong char
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreWrongChar)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('y'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_base_item->parse_char<'x'>(m_input));
}

/// @brief Base item with string parse char with store stream empty
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreStreamEmpty)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_base_item->parse_char<'x'>(m_input));
}

/// @brief Base item with string parse char with store out of memory
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharWithStoreOutOfMemory)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              json_parser_base_item->parse_char<'x'>(m_input));
}

/// @brief Base item with string parse char range with store success
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreSuccess)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

/// @brief Base item with string parse char range with store success upper bound
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase,
       BaseItemWithStringParseCharRangeWithStoreSuccessUpperBound)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('y'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

/// @brief Base item with string parse char range with store too low char
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase, BaseItemWithStringParseCharRangeWithStoreTooLowChar)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('w'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

/// @brief Base item with string parse char range with store too high char
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase,
       BaseItemWithStringParseCharRangeWithStoreTooHighChar)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('z'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

/// @brief Base item with string parse char range with store stream empty
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase,
       BaseItemWithStringParseCharRangeWithStoreStreamEmpty)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

/// @brief Base item with string parse char range with store out of memory
///
/// **Test Result**: Expected calls set on Mock is satisfied and Test passed
TEST_F(UnittestJsonParserBase,
       BaseItemWithStringParseCharRangeWithStoreOutOfMemory)
{
    JsonParserBaseItemWithStringTest* json_parser_base_item = new (m_memory)
        JsonParserBaseItemWithStringTest(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, AddExtraChar).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              (json_parser_base_item->parse_char<'x', 'y'>)(m_input));
}

}  // namespace json_parser_base_item_with_string_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
