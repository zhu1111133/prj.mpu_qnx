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
#include <json/json_parser_value.cpp>
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

static MockJsonParserBaseItem* mock_item;

class UnittestJsonParserValue : public testing::Test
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

    static JsonError
    eat_char_error(JsonInputInterface& interface)
    {
        char c;
        (void)interface.get(c);
        return JsonError::JSON_PARSE_ERROR;
    }

    MockJsonStorer m_storer;
    MockJsonParser m_parser;
    MockJsonInput m_input;
    char m_memory[sizeof(JsonParserValueItem)];
};

MATCHER_P(StrPointerMatch, expected, "")
{
    return (0 == strcmp(arg, expected));
}

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_value_ut
{
/// @page JsonParserValueUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserValue
///      :id: TS_UT_JSON_PARSER_VALUE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserValueItem class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success and test defaults 
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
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

/// @brief Add object storer always fails 
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, AddObjectStorerAlwaysFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_FALSE(json_parser_value_item->add_object_storer(m_storer, "name"));
}

/// @brief Add array storer always fails 
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, AddArrayStorerAlwaysFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_FALSE(json_parser_value_item->add_array_storer(m_storer));
}

/// @brief Store complex value is object to array success 
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToArraySuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl())
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is object to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToArrayFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl())
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is object to object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToObjectSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test");
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer,
                CreateAndEnterSubnodeObjectToObjectImpl(StrPointerMatch("tes"
                                                                        "t")))
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is object to object failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsObjectToObjectFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test");
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer,
                CreateAndEnterSubnodeObjectToObjectImpl(StrPointerMatch("tes"
                                                                        "t")))
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is array to array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToArraySuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToArrayImpl())
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is array to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToArrayFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeArrayToArrayImpl())
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is array to object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToObjectSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer,
                CreateAndEnterSubnodeArrayToObjectImpl(StrPointerMatch("test"
                                                                       "2")))
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value is array to object failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueIsArrayToObjectFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()).WillOnce(Return(true));
    EXPECT_CALL(*MockJsonParser_storer,
                CreateAndEnterSubnodeArrayToObjectImpl(StrPointerMatch("test"
                                                                       "2")))
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store complex value no array object do nothing success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreComplexValueNoArrayObjectDoNothingSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test2");
    EXPECT_CALL(json_parser_item, IsObject()).WillOnce(Return(false));
    EXPECT_CALL(json_parser_item, IsArray()).WillOnce(Return(false));
    EXPECT_TRUE(json_parser_value_item->store_complex_value(json_parser_item));
}

/// @brief Store simple value is simple to array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleToArraySuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()).WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddArrayStorer(_)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(json_parser_item));
}

/// @brief Store simple value is simple to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleToArrayFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()).WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddArrayStorer(_)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_simple_value(json_parser_item));
}

/// @brief Store simple value is simple named success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleNamedSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test3");
    EXPECT_CALL(json_parser_item, IsSimpleType()).WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddObjectStorer(_, StrPointerMatch("test3")))
        .WillOnce(Return(true));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(json_parser_item));
}

/// @brief Store simple value is simple named failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreSimpleValueIsSimpleNamedFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    json_parser_value_item->set_name("test3");
    EXPECT_CALL(json_parser_item, IsSimpleType()).WillOnce(Return(true));
    EXPECT_CALL(json_parser_item, AddObjectStorer(_, StrPointerMatch("test3")))
        .WillOnce(Return(false));
    EXPECT_FALSE(json_parser_value_item->store_simple_value(json_parser_item));
}

/// @brief Store simple value no simple success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, StoreSimpleValueNoSimpleSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    MockJsonParserBaseItem json_parser_item;
    EXPECT_CALL(json_parser_item, IsSimpleType()).WillOnce(Return(false));
    EXPECT_TRUE(json_parser_value_item->store_simple_value(json_parser_item));
}

/// @brief Parse without whitespace simple object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseWithoutWhitespaceSimpleObjectSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(false))
        .WillOnce(Return(false))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, IsSimpleType).WillOnce(Return(false));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse with whitespaces simple object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseWithWhitespacesSimpleObjectSuccess)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_NO_ERROR))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*mock_item, IsSimpleType).WillOnce(Return(false));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse stream ended failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseStreamEndedFailure)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse first creation of item fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseFirstCreationOfItemFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(nullptr));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}

/// @brief Parse whitespace destroy fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseWhitespaceDestroyFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_MEMORY_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse stream ended after whitespace fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseStreamEndedAfterWhitespaceFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, Create).WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace()).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse after whitespace create fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseAfterWhitespaceCreateFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsWhiteSpace()).WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}

/// @brief Parse after whitespace next is whitespace fails
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseAfterWhitespaceNextIsWhitespaceFails)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse store complex failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseStoreComplexFailed)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl).WillOnce(Invoke(eat_char));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(true));
    EXPECT_CALL(*MockJsonParser_storer, CreateAndEnterSubnodeObjectToArrayImpl)
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_STORER_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse store simple failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseStoreSimpleFailed)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Invoke(eat_char))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsSimpleType).WillRepeatedly(Return(true));
    EXPECT_CALL(*mock_item, AddArrayStorer).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_STORER_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse second detry failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseSecondDetryFailed)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Invoke(eat_char))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_EQ(
        JsonError::JSON_MEMORY_ERROR, json_parser_value_item->parse(m_input));
}

/// @brief Parse return early result
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseReturnEarlyResult)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Invoke(eat_char))
        .WillOnce(Invoke(eat_char_error));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_value_item->parse(
                  m_input));  // JSON_PARSE_ERROR from "eat_char_error"
}

/// @brief Parse third create failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseThirdCreateFailed)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item))
        .WillOnce(Return(nullptr));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Invoke(eat_char))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_value_item->parse(m_input));
}

/// @brief Parse white space end end destroy failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserValue, ParseWhiteSpaceEndEndDestroyFailed)
{
    JsonParserValueItem* json_parser_value_item = new (m_memory)
        JsonParserValueItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('x'))
        .WillOnce(Return('y'));
    EXPECT_CALL(m_parser, Create)
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item))
        .WillOnce(Return(mock_item));
    EXPECT_CALL(*mock_item, IsWhiteSpace())
        .WillOnce(Return(true))
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    EXPECT_CALL(*mock_item, ParseImpl)
        .WillOnce(Invoke(eat_char))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR))
        .WillOnce(Return(JsonError::JSON_PARSE_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory)
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_CALL(*mock_item, IsObject).WillRepeatedly(Return(false));
    EXPECT_CALL(*mock_item, IsArray).WillRepeatedly(Return(false));
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR,
              json_parser_value_item->parse(
                  m_input));  // JSON_PARSE_ERROR from last mock_item.ParseImpl
}

}  // namespace json_parser_value_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
