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

#include <tests/mocks/mock_json_factory.h>
#include <tests/mocks/mock_json_input.h>
#include <tests/mocks/mock_json_parser.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>

#include <json/json_parser_base.cpp>
#include <json/json_parser_keywords.cpp>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class UnittestJsonParserKeywords : public testing::Test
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
        Mock::VerifyAndClearExpectations(&m_input);
    }

    template <class T>
    JsonError
    parse_test()
    {
        MockJsonStorer storer;
        MockJsonParser parser;
        T json_parser_item(parser);
        return json_parser_item.parse(m_input);
    }

    MockJsonInput m_input;
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_keywords_ut
{
/// @page JsonParserKeywordsUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserKeywords
///      :id: TS_UT_JSON_PARSER_KEYWORDS
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Tests the fllowing classes and their methods.
///
/// * JsonParserFalseItem
/// * JsonParserTrueItem
/// * JsonParserNullItem
/// 
/// @endverbatim
/// @}

/// @brief Create true with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, CreateTrueWithSuccessAndTestDefaults)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserTrueItem json_parser_true_item(parser);
    EXPECT_FALSE(json_parser_true_item.is_whitespace());
    EXPECT_FALSE(json_parser_true_item.is_string());
    EXPECT_TRUE(json_parser_true_item.is_simple_type());
    EXPECT_FALSE(json_parser_true_item.is_array());
    EXPECT_FALSE(json_parser_true_item.is_object());
    EXPECT_EQ(0, strcmp("true", json_parser_true_item.c_str()));
}

/// @brief Create false with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, CreateFalseWithSuccessAndTestDefaults)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserFalseItem json_parser_false_item(parser);
    EXPECT_FALSE(json_parser_false_item.is_whitespace());
    EXPECT_FALSE(json_parser_false_item.is_string());
    EXPECT_TRUE(json_parser_false_item.is_simple_type());
    EXPECT_FALSE(json_parser_false_item.is_array());
    EXPECT_FALSE(json_parser_false_item.is_object());
    EXPECT_EQ(0, strcmp("false", json_parser_false_item.c_str()));
}

/// @brief Create null with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, CreateNullWithSuccessAndTestDefaults)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserNullItem json_parser_null_item(parser);
    EXPECT_FALSE(json_parser_null_item.is_whitespace());
    EXPECT_FALSE(json_parser_null_item.is_string());
    EXPECT_TRUE(json_parser_null_item.is_simple_type());
    EXPECT_FALSE(json_parser_null_item.is_array());
    EXPECT_FALSE(json_parser_null_item.is_object());
    EXPECT_EQ(0, strcmp("null", json_parser_null_item.c_str()));
}

/// @brief Add true to object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddTrueToObjectSuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserTrueItem json_parser_true_item(parser);
    EXPECT_CALL(storer, AddBoolToObjectImpl(_, true)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_true_item.add_object_storer(storer, "name"));
}

/// @brief Add true to object failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddTrueToObjectFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserTrueItem json_parser_true_item(parser);
    EXPECT_CALL(storer, AddBoolToObjectImpl(_, true)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_true_item.add_object_storer(storer, "name"));
}

/// @brief Add false to object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddFalseToObjectSuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserFalseItem json_parser_false_item(parser);
    EXPECT_CALL(storer, AddBoolToObjectImpl(_, false)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_false_item.add_object_storer(storer, "name"));
}

/// @brief Add false to object failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddFalseToObjectFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserFalseItem json_parser_false_item(parser);
    EXPECT_CALL(storer, AddBoolToObjectImpl(_, false)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_false_item.add_object_storer(storer, "name"));
}

/// @brief Add null to object success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddNullToObjectSuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserNullItem json_parser_null_item(parser);
    EXPECT_CALL(storer, AddNullToObjectImpl(_)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_null_item.add_object_storer(storer, "name"));
}

/// @brief Add null to object failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddNullToObjectFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserNullItem json_parser_null_item(parser);
    EXPECT_CALL(storer, AddNullToObjectImpl(_)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_null_item.add_object_storer(storer, "name"));
}

/// @brief Add true to array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddTrueToArraySuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserTrueItem json_parser_true_item(parser);
    EXPECT_CALL(storer, AddBoolToArrayImpl(true)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_true_item.add_array_storer(storer));
}

/// @brief Add true to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddTrueToArrayFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserTrueItem json_parser_true_item(parser);
    EXPECT_CALL(storer, AddBoolToArrayImpl(true)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_true_item.add_array_storer(storer));
}

/// @brief Add false to array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddFalseToArraySuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserFalseItem json_parser_false_item(parser);
    EXPECT_CALL(storer, AddBoolToArrayImpl(false)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_false_item.add_array_storer(storer));
}

/// @brief Add false to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddFalseToArrayFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserFalseItem json_parser_false_item(parser);
    EXPECT_CALL(storer, AddBoolToArrayImpl(false)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_false_item.add_array_storer(storer));
}

/// @brief Add null to array success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddNullToArraySuccess)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserNullItem json_parser_null_item(parser);
    EXPECT_CALL(storer, AddNullToArrayImpl()).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_null_item.add_array_storer(storer));
}

/// @brief Add null to array failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, AddNullToArrayFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserNullItem json_parser_null_item(parser);
    EXPECT_CALL(storer, AddNullToArrayImpl()).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_null_item.add_array_storer(storer));
}

/// @brief Parse true success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueSuccess)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('r'))
        .WillOnce(Return('u'))
        .WillOnce(Return('e'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true wrong after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueWrongAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('r'))
        .WillOnce(Return('u'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true cut after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueCutAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('r'))
        .WillOnce(Return('u'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true wrong after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueWrongAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('r'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true cut after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueCutAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('r'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true wrong after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueWrongAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true cut after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueCutAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('t'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true wrong
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueWrong)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse true cut
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseTrueCut)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserTrueItem>());
}

/// @brief Parse false success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseSuccess)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('l'))
        .WillOnce(Return('s'))
        .WillOnce(Return('e'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false wrong after 4
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseWrongAfter4)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('l'))
        .WillOnce(Return('s'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false cut after 4
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseCutAfter4)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('l'))
        .WillOnce(Return('s'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false wrong after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseWrongAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('l'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false cut after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseCutAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('l'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false wrong after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseWrongAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false cut after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseCutAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('a'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false wrong after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseWrongAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false cut after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseCutAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('f'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false wrong
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseWrong)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse false cut
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseFalseCut)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserFalseItem>());
}

/// @brief Parse null success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullSuccess)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('u'))
        .WillOnce(Return('l'))
        .WillOnce(Return('l'));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null wrong after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullWrongAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('u'))
        .WillOnce(Return('l'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null cut after 3
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullCutAfter3)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('u'))
        .WillOnce(Return('l'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null wrong after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullWrongAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('u'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null cut after 2
///
/// **Test Result**: Mock calls are invoked correctly and Test is success

TEST_F(UnittestJsonParserKeywords, ParseNullCutAfter2)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('u'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null wrong after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullWrongAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null cut after 1
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullCutAfter1)
{
    EXPECT_CALL(m_input, GetcImplementation)
        .WillOnce(Return('n'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null wrong
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullWrong)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

/// @brief Parse null cut
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserKeywords, ParseNullCut)
{
    EXPECT_CALL(m_input, GetcImplementation).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parse_test<JsonParserNullItem>());
}

}  // namespace json_parser_keywords_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
