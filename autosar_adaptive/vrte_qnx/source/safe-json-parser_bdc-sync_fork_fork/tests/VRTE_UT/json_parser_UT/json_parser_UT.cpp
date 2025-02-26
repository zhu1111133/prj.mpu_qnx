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

#define protected public
#define private public
#include <tests/mocks/mock_json_factory.h>
#include <tests/mocks/mock_json_input.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>
#undef protected
#include <json/json_parser.cpp>
#include <json/json_parser_base.cpp>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class UnittestJsonParser : public testing::Test
{
public:
    static void
    SetUpTestCase()
    {
        MockJsonParserBaseItem::m_parser =
            new bosch::vrte::json::MockJsonParser();
        mockJsonParserBaseItem = new bosch::vrte::json::MockJsonParserBaseItem();
    }

    static void
    TearDownTestCase()
    {
        delete mockJsonParserBaseItem;
        mockJsonParserBaseItem = nullptr;
        delete MockJsonParserBaseItem::m_parser;
        MockJsonParserBaseItem::m_parser = nullptr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        EXPECT_FALSE(m_input.m_take_lastchar);
        EXPECT_FALSE(m_input.m_block_forever);
        EXPECT_FALSE(m_input.m_get_called_before);
        EXPECT_EQ(0U, m_input.m_pos);
        EXPECT_EQ(1U, m_input.m_line);
        EXPECT_EQ(0U, m_input.m_linepos);
        Mock::VerifyAndClearExpectations(mockJsonParserBaseItem);
        Mock::VerifyAndClearExpectations(&MockJsonParserBaseItem::m_parser);
    }

    MockJsonInput m_input;
};

namespace json_parser_ut
{
/// @page JsonParserUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParser
///      :id: TS_UT_JSON_Parser
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParser class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create and destroy json parser
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createAndDestroyJsonParser)
{
    char memory[1024];
    MockJsonStorer storer;
    EXPECT_NO_THROW(
        JsonParser(sizeof(memory), reinterpret_cast<void*>(memory), storer));
}

/// @brief Create base item success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createBaseItemSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_NE(nullptr, parser.create(' '));
}

/// @brief Create base item failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createBaseItemFailed)
{
    char memory[sizeof(MockJsonParserBaseItem) - 1];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_EQ(nullptr, parser.create(' '));
}

/// @brief Add extra char success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, AddExtraCharSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
}

/// @brief Add extra char failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, AddExtraCharFailed)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
    EXPECT_FALSE(parser.add_extra_char());
}

/// @brief Setold memory success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, SetoldMemorySuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.add_extra_char());
    EXPECT_TRUE(parser.set_old_memory(memory));
}

/// @brief Setold memory failer too high
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, SetoldMemoryFailerTooHigh)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_FALSE(parser.set_old_memory(memory));
}

/// @brief Increment caller deepness success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, IncrementCallerDeepnessSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
}

/// @brief Increment caller deepness failertoo deep
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, IncrementCallerDeepnessFailertooDeep)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
    EXPECT_FALSE(parser.increment_caller_deepness());
}

/// @brief Parse normal string memory error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, DecrementCallerDeepnessSuccess)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_TRUE(parser.increment_caller_deepness());
    EXPECT_TRUE(parser.decrement_caller_deepness());
}

/// @brief Increment caller deepness failer maximum deep
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, IncrementCallerDeepnessFailerMaximumDeep)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    parser.m_current_call_deepness = std::numeric_limits<uint32_t>::max();
    EXPECT_FALSE(parser.increment_caller_deepness());
}

/// @brief Decrement caller deepness failed too low
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, DecrementCallerDeepnessFailedTooLow)
{
    uint64_t memory[1];
    MockJsonStorer storer;
    JsonParser parser(1, reinterpret_cast<void*>(memory), storer);
    EXPECT_FALSE(parser.decrement_caller_deepness());
}

/// @brief Parse success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, ParseSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(' '));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_EQ(JsonError::JSON_NO_ERROR, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position = 0x9abcU;
    EXPECT_EQ(false, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(0x1234U, pos);  // because of no newline returned by "m_input"
    EXPECT_EQ(0x5678U, line);
    EXPECT_EQ(0x9abcU, line_position);
}

/// @brief Parse no character
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, ParseNoCharacter)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parser.parse(m_input, 1));
}

/// @brief Parse failure out of memory
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, ParseFailureOutOfMemory)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(0, reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(' '));
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position = 0x9abcU;
    EXPECT_EQ(true, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(1U, pos);
    EXPECT_EQ(1U, line);
    EXPECT_EQ(1U, line_position);  // because of no newline returned by "m_input"
}

/// @brief Parse failure no object
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, ParseFailureNoObject)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('\n'));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()).WillOnce(Return(false));
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR, parser.parse(m_input, 1));
    uint32_t pos = 0x1234U;
    uint32_t line = 0x5678U;
    uint32_t line_position = 0x9abcU;
    EXPECT_EQ(true, parser.get_error_position(pos, line, line_position));
    EXPECT_EQ(1U, pos);
    EXPECT_EQ(2U, line);  // because of newline returned by "m_input"
    EXPECT_EQ(0U, line_position);
}

/// @brief Parse failure object parse failed
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, ParseFailureObjectParseFailed)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(' '));
    EXPECT_CALL(*mockJsonParserBaseItem, IsObject()).WillOnce(Return(true));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_))
        .WillOnce(Return(JsonError::JSON_STORER_ERROR));
    EXPECT_EQ(JsonError::JSON_STORER_ERROR, parser.parse(m_input, 1));
}

/// @brief Get first char after whiterspace success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceSuccess)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return('a'));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_))
        .WillOnce(Return(true));
    char c;
    EXPECT_EQ(JsonError::JSON_NO_ERROR,
              parser.get_first_char_after_whiterspace(m_input, c));
    EXPECT_EQ('a', c);
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}

/// @brief Get first char after whiterspace out of memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceOutOfMemoryFailure)
{
    MockJsonStorer storer;
    JsonParser parser(0, nullptr, storer);
    char c;
    EXPECT_EQ(JsonError::JSON_OUT_OF_MEMORY,
              parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}

/// @brief Get first char after whiterspace no character left
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceNoCharacterLeft)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(m_input, GetcImplementation()).WillOnce(Return(m_input.GETC_FAILED));
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_))
        .WillOnce(Return(true));
    char c;
    EXPECT_EQ(JsonError::JSON_PARSE_ERROR,
              parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}

/// @brief Get first char after whiterspace memory failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetFirstCharAfterWhiterspaceMemoryFailure)
{
    char memory[sizeof(MockJsonParserBaseItem)];
    MockJsonStorer storer;
    JsonParser parser(sizeof(memory), reinterpret_cast<void*>(memory), storer);
    EXPECT_CALL(*mockJsonParserBaseItem, ParseImpl(_))
        .WillOnce(Return(JsonError::JSON_NO_ERROR));
    EXPECT_CALL(*MockJsonParserBaseItem::m_parser, SetOldMemory(_))
        .WillOnce(Return(false));
    char c;
    EXPECT_EQ(JsonError::JSON_MEMORY_ERROR,
              parser.get_first_char_after_whiterspace(m_input, c));
    // must be done because it is done by the parser call in norm case
    m_input.reset_to_defaults();
}

}  // namespace json_parser_ut

namespace json_parser_interface_ut
{
/// @page JsonParserInterfaceUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserInterface
///      :id: TS_UT_JSON_PARSER_INTERFACE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonInputIStream class together with its methods is tested.
///
/// @endverbatim
/// @}


/// @brief Get error text no error
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextNoError)
{
    EXPECT_EQ(
        0,
        strcmp("no error",
               JsonParserInterface::get_error_text(JsonError::JSON_NO_ERROR)));
}

/// @brief Get error text out of memory
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextOutOfMemory)
{
    EXPECT_EQ(0,
              strcmp("internal memory exhausted",
                     JsonParserInterface::get_error_text(
                         JsonError::JSON_OUT_OF_MEMORY)));
}

/// @brief Get error tex parse
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTexParse)
{
    EXPECT_EQ(
        0,
        strcmp("parse error",
               JsonParserInterface::get_error_text(JsonError::JSON_PARSE_ERROR)));
}

/// @brief Get error text call deepness
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextCallDeepness)
{
    EXPECT_EQ(
        0,
        strcmp("maximum caller deepness reached",
               JsonParserInterface::get_error_text(JsonError::JSON_CALL_ERROR)));
}

/// @brief Get error text storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextStorer)
{
    EXPECT_EQ(0,
              strcmp("storer object reports an error",
                     JsonParserInterface::get_error_text(
                         JsonError::JSON_STORER_ERROR)));
}

/// @brief Get error text memory
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextMemory)
{
    EXPECT_EQ(0,
              strcmp("internal memory error",
                     JsonParserInterface::get_error_text(
                         JsonError::JSON_MEMORY_ERROR)));
}

/// @brief Get error text unknown
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, GetErrorTextUnknown)
{
    EXPECT_EQ(0,
              strcmp("unknown error",
                     JsonParserInterface::get_error_text((JsonError)(-1))));
}

/// @brief Create parser success
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createParserSuccess)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(
        sizeof(memory), memory, storer);
    EXPECT_NE(nullptr, result);
    EXPECT_EQ(memory, reinterpret_cast<void*>(result));
}

/// @brief Create parser failure
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createParserFailure)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(
        sizeof(memory) - 1, memory, storer);
    EXPECT_EQ(nullptr, result);
}

/// @brief Create parser failure nullptr
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createParserFailureNullptr)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(
        sizeof(memory), nullptr, storer);
    EXPECT_EQ(nullptr, result);
}

/// @brief Create parser failure alignment
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createParserFailureAlignment)
{
    char memory[sizeof(JsonParser) + 1];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(
        sizeof(memory), memory + 1, storer);
    EXPECT_EQ(nullptr, result);
}

/// @brief Create parser get storer
///
/// **Test Result**: Mock calls are invoked correctly and Test is success
TEST_F(UnittestJsonParser, createParserGetStorer)
{
    char memory[sizeof(JsonParser)];
    MockJsonStorer storer;
    auto result = JsonParserInterface::create_parser(
        sizeof(memory), memory, storer);
    EXPECT_NE(nullptr, result);
    EXPECT_EQ(memory, reinterpret_cast<void*>(result));
    EXPECT_EQ(&storer, &(result->get_json_storer()));
}

}  // namespace json_parser_interface_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
