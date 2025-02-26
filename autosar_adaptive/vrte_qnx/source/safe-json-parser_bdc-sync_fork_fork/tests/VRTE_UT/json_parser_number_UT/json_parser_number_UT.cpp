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

#define private public  // five access to private functions for testing
#include <json/json_parser_number.cpp>
#undef private

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class UnittestJsonParserNumber : public testing::Test
{
public:
    static constexpr const size_t MAX_STRING = 256;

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
    char m_memory[sizeof(JsonParserNumberItem) + MAX_STRING];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;

namespace json_parser_number_ut
{
/// @page JsonParserNumberUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserNumber
///      :id: TS_UT_JSON_PARSER_NUMBER
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserNumberItem class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success and test defaults
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
///
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserNumber_CreateWithSuccessAndTestDefaults
///      :tags: test_boundary
/// @endverbatim
TEST_F(UnittestJsonParserNumber, CreateWithSuccessAndTestDefaults)
{
    JsonParserNumberItem json_parser_number_item(m_parser);
    EXPECT_FALSE(json_parser_number_item.is_whitespace());
    EXPECT_FALSE(json_parser_number_item.is_string());
    EXPECT_TRUE(json_parser_number_item.is_simple_type());
    EXPECT_FALSE(json_parser_number_item.is_array());
    EXPECT_FALSE(json_parser_number_item.is_object());
    // initial number must be empty
    EXPECT_EQ(0, strcmp("", json_parser_number_item.c_str()));
}

#define CHECK_RANGE(F, c1, c2)                                            \
    for (int i = 0; i < 256; ++i)                                         \
    {                                                                     \
        MockJsonInput input;                                              \
        EXPECT_CALL(input, GetcImplementation())                          \
            .WillOnce(Return(static_cast<char>(i)));                      \
        if (i >= c1 && i <= c2)                                           \
        {                                                                 \
            EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true)); \
            EXPECT_EQ(JsonError::JSON_NO_ERROR, F(input));                \
        }                                                                 \
        else                                                              \
        {                                                                 \
            EXPECT_EQ(JsonError::JSON_PARSE_ERROR, F(input));             \
        }                                                                 \
    }

/// @brief Test simple functions
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserNumber_TestSimpleFunctions
///      :tags: test_boundary
/// @endverbatim
TEST_F(UnittestJsonParserNumber, TestSimpleFunctions)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    CHECK_RANGE(json_parser_number_item->parse_sign, '-', '-');
    CHECK_RANGE(json_parser_number_item->parse_zero, '0', '0');
    CHECK_RANGE(json_parser_number_item->parse_digit1to9, '1', '9');
    CHECK_RANGE(json_parser_number_item->parse_digit, '0', '9');
    CHECK_RANGE(json_parser_number_item->parse_dot, '.', '.');
}

/// @brief Parse exponent end of stream success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentEndOfStreamSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('E'))
        .WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(1).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent big e prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentBigEPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('E'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(1).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent big e plus prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentBigEPlusPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('E'))
        .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent big e minus prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentBigEMinusPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('E'))
        .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent little e prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('e'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(1).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent little e plus prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEPlusPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('e'))
        .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent little e minus prefix success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentLittleEMinusPrefixSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    MockJsonInput m_input;
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('e'))
        .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent little e minus prefix first add extra char failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseExponentLittleEMinusPrefixFirstAddExtraCharFailed)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent little e minus prefix second add extra char failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseExponentLittleEMinusPrefixSecondAddExtraCharFailed)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('e'))
        .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent stream ended
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentStreamEnded)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse exponent no exponent
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseExponentNoExponent)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(' '));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_number_item->parse_exponent_prefix(m_input));
}

/// @brief Parse no digit failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNoDigitFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              json_parser_number_item->parse_digits(m_input));
}

/// @brief Parse one digit success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseOneDigitSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_digits(m_input));
}

/// @brief Parse ten digit success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseTenDigitSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('1'))
        .WillOnce(Return('2'))
        .WillOnce(Return('3'))
        .WillOnce(Return('4'))
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('7'))
        .WillOnce(Return('8'))
        .WillOnce(Return('9'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(10).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              json_parser_number_item->parse_digits(m_input));
}

/// @brief Parse one digit out of memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseOneDigitOutOfMemoryFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              json_parser_number_item->parse_digits(m_input));
}

/// @brief Parse simple number success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseSimpleNumberSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('1'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(2).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("10", json_parser_number_item->c_str()));
}

/// @brief Parse zero success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseZeroSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(1).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("0", json_parser_number_item->c_str()));
}

/// @brief Parse number zero with exponent success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberZeroWithExponentSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('E'))
        .WillOnce(Return('+'))
        .WillOnce(Return('8'))
        .WillOnce(Return('9'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(10).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("-0.432E+89", json_parser_number_item->c_str()));
}

/// @brief Parse number non zero with exponent success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNonZeroWithExponentSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('-'))
        .WillOnce(Return('8'))
        .WillOnce(Return('9'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(10).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(0, strcmp("56.432e-89", json_parser_number_item->c_str()));
}

/// @brief Parse with exponent twice little e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceLittleEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(7).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent twice little e with big e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceLittleEWithBigEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(7).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent twice big e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceBigEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('E'))
        .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(7).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent twice big e with little e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceBigEWithLittleEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('E'))
        .WillOnce(Return('e'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(7).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent twice plus failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwicePlusFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('+'))
        .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(8).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent twice minus failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentTwiceMinusFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('-'))
        .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(8).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent plus minus failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentPlusMinusFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('+'))
        .WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(8).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse with exponent minus plus failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseWithExponentMinusPlusFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('5'))
        .WillOnce(Return('6'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('e'))
        .WillOnce(Return('-'))
        .WillOnce(Return('+'));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(8).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse number exponent broken failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberExponentBrokenFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'))
        .WillOnce(Return('3'))
        .WillOnce(Return('2'))
        .WillOnce(Return('4'))
        .WillOnce(Return('6'))
        .WillOnce(Return('8'))
        .WillOnce(Return('E'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(10).WillRepeatedly(Return(true));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse number no number failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNoNumberFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('x'));
    EXPECT_EQ(
        JsonError::JSON_PARSE_ERROR, json_parser_number_item->parse(m_input));
}

/// @brief Parse number negative out of memory
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNegativeOutOfMemory)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('-'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number0 out of memory zero
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryZero)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number0 out of memory dot
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryDot)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('.'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number0 out of memory digit after dot
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumber0OutOfMemoryDigitAfterDot)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('0'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number none0 out of memory digit
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryDigit)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar()).WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number none0 out of memory second digit
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemorySecondDigit)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number none0 out of memory dot
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryDot)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('.'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number none0 out of memory after dot
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberNone0OutOfMemoryAfterDot)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('.'))
        .WillOnce(Return('4'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number out of memory exponent prefix
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberOutOfMemoryExponentPrefix)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('E'));
    EXPECT_CALL(m_parser, AddExtraChar())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    EXPECT_EQ(
        JsonError::JSON_OUT_OF_MEMORY, json_parser_number_item->parse(m_input));
}

/// @brief Parse number and get double
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndGetDouble)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(4).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(40.5, json_parser_number_item->get_double_value());
}

/// @brief Parse number and get int
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndGetInt)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).Times(4).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_EQ(40, json_parser_number_item->get_int_value());
}

/// @brief Parse number and check int success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int negative success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntNegativeSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int too much digits failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntTooMuchDigitsFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('1'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check negative int too much digits failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseNumberAndCheckNegativeIntTooMuchDigitsFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('1'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('8'))
        .WillOnce(Return('5'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int limit reached success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntLimitReachedSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('2'))
        .WillOnce(Return('1'))
        .WillOnce(Return('4'))
        .WillOnce(Return('7'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return('3'))
        .WillOnce(Return('6'))
        .WillOnce(Return('4'))
        .WillOnce(Return('7'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int over limit reached failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntOverLimitReachedFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('2'))
        .WillOnce(Return('1'))
        .WillOnce(Return('4'))
        .WillOnce(Return('7'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return('3'))
        .WillOnce(Return('6'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check negative int limit reached success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckNegativeIntLimitReachedSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('2'))
        .WillOnce(Return('1'))
        .WillOnce(Return('4'))
        .WillOnce(Return('7'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return('3'))
        .WillOnce(Return('6'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_TRUE(json_parser_number_item->check_int());
}

/// @brief Parse number and check negative int over limit reached failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseNumberAndCheckNegativeIntOverLimitReachedFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('-'))
        .WillOnce(Return('2'))
        .WillOnce(Return('1'))
        .WillOnce(Return('4'))
        .WillOnce(Return('7'))
        .WillOnce(Return('4'))
        .WillOnce(Return('8'))
        .WillOnce(Return('3'))
        .WillOnce(Return('6'))
        .WillOnce(Return('4'))
        .WillOnce(Return('9'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int dot failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntDotFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('.'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int big e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntBigEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('E'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and check int little e failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndCheckIntLittleEFailure)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('e'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_FALSE(json_parser_number_item->check_int());
}

/// @brief Parse number and add object int to storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectIntToStorerSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToObjectImpl(_, 400)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_object_storer(m_storer, "name"));
}

/// @brief Parse number and add object int to storer failure by storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectIntToStorerFailureByStorer)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToObjectImpl(_, 400)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_object_storer(m_storer, "name"));
}

/// @brief Parse number and add object double to storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddObjectDoubleToStorerSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('E'))
        .WillOnce(Return('2'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToObjectImpl(_, 400.0)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_object_storer(m_storer, "name"));
}

/// @brief Parse number and add object double to storer failure by storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseNumberAndAddObjectDoubleToStorerFailureByStorer)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('E'))
        .WillOnce(Return('2'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToObjectImpl(_, 400.0)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_object_storer(m_storer, "name"));
}

/// @brief Parse number and add array int to storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayIntToStorerSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToArrayImpl(400)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_array_storer(m_storer));
}

/// @brief Parse number and add array int to storer failure by storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayIntToStorerFailureByStorer)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('0'))
        .WillOnce(Return('0'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddInt32ToArrayImpl(400)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_array_storer(m_storer));
}

/// @brief Parse number and add array double to storer success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber, ParseNumberAndAddArrayDoubleToStorerSuccess)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('E'))
        .WillOnce(Return('2'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToArrayImpl(400.0)).WillOnce(Return(true));
    EXPECT_TRUE(json_parser_number_item->add_array_storer(m_storer));
}

/// @brief Parse number and add array double to storer failure by storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParserNumber,
       ParseNumberAndAddArrayDoubleToStorerFailureByStorer)
{
    JsonParserNumberItem* json_parser_number_item = new (m_memory)
        JsonParserNumberItem(m_parser);
    EXPECT_CALL(m_input, GetcImplementation())
        .WillOnce(Return('4'))
        .WillOnce(Return('E'))
        .WillOnce(Return('2'))
        .WillOnce(Return(' '));
    EXPECT_CALL(m_parser, AddExtraChar()).WillRepeatedly(Return(true));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, json_parser_number_item->parse(m_input));
    EXPECT_CALL(m_storer, AddDoubleToArrayImpl(400.0)).WillOnce(Return(false));
    EXPECT_FALSE(json_parser_number_item->add_array_storer(m_storer));
}

}  // namespace json_parser_number_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
