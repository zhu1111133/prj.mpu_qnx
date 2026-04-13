#include "gtest/gtest.h"
#include <sstream>
#include "inc/json_parser.h"
#include "inc/json_parser_string.h"
#include "interface/json_input_istream.h"

using namespace bosch::bsw::swupdate::json;

class NullStorer : public JsonStorerInterface {
public:
    bool CreateAndEnterSubnodeArrayToObject(const char*) noexcept override { return true; }
    bool CreateAndEnterSubnodeArrayToArray() noexcept override { return true; }
    bool CreateAndEnterSubnodeObjectToObject(const char*) noexcept override { return true; }
    bool CreateAndEnterSubnodeObjectToArray() noexcept override { return true; }
    bool AddStringToArray(const char*) noexcept override { return true; }
    bool AddBoolToArray(bool) noexcept override { return true; }
    bool AddDoubleToArray(double) noexcept override { return true; }
    bool AddInt32ToArray(int32_t) noexcept override { return true; }
    bool AddNullToArray() noexcept override { return true; }
    bool AddStringToObject(const char*, const char*) noexcept override { return true; }
    bool AddBoolToObject(const char*, bool) noexcept override { return true; }
    bool AddDoubleToObject(const char*, double) noexcept override { return true; }
    bool AddInt32ToObject(const char*, int32_t) noexcept override { return true; }
    bool AddNullToObject(const char*) noexcept override { return true; }
    bool CloseArrayAndLeaveSubnode() noexcept override { return true; }
    bool CloseObjectAndLeaveSubnode() noexcept override { return true; }
};

class FailingStorer : public JsonStorerInterface {
public:
    bool CreateAndEnterSubnodeArrayToObject(const char*) noexcept override { return false; }
    bool CreateAndEnterSubnodeArrayToArray() noexcept override { return false; }
    bool CreateAndEnterSubnodeObjectToObject(const char*) noexcept override { return false; }
    bool CreateAndEnterSubnodeObjectToArray() noexcept override { return false; }
    bool AddStringToArray(const char*) noexcept override { return false; }
    bool AddBoolToArray(bool) noexcept override { return false; }
    bool AddDoubleToArray(double) noexcept override { return false; }
    bool AddInt32ToArray(int32_t) noexcept override { return false; }
    bool AddNullToArray() noexcept override { return false; }
    bool AddStringToObject(const char*, const char*) noexcept override { return false; }
    bool AddBoolToObject(const char*, bool) noexcept override { return false; }
    bool AddDoubleToObject(const char*, double) noexcept override { return false; }
    bool AddInt32ToObject(const char*, int32_t) noexcept override { return false; }
    bool AddNullToObject(const char*) noexcept override { return false; }
    bool CloseArrayAndLeaveSubnode() noexcept override { return false; }
    bool CloseObjectAndLeaveSubnode() noexcept override { return false; }
};

TEST(JsonParserTest, CreateParserWithTooSmallMemoryReturnsNull)
{
    NullStorer storer;
    char buf[4];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    EXPECT_EQ(parser, nullptr);
}

TEST(JsonParserTest, CreateParserWithSufficientMemoryReturnsNonNull)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    EXPECT_NE(parser, nullptr);
}

TEST(JsonParserTest, GetErrorTextReturnsCorrectStrings)
{
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_NO_ERROR), "no error");
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_PARSE_ERROR), "parse error");
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_OUT_OF_MEMORY), "internal memory exhausted");
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_CALL_ERROR), "maximum caller deepness reached");
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_STORER_ERROR), "storer object reports an error");
    EXPECT_STREQ(JsonParserInterface::get_error_text(JSON_MEMORY_ERROR), "internal memory error");
}

TEST(JsonParserTest, ParseValidSimpleObjectSucceeds)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"value"})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidJsonReturnsError)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("not json at all");
    JsonInputIStream input(ss);
    JsonError err = parser->parse(input, 10);
    EXPECT_NE(err, JSON_NO_ERROR);

    uint32_t pos = 0, line = 0, linepos = 0;
    EXPECT_TRUE(parser->get_error_position(pos, line, linepos));
}

TEST(JsonParserTest, GetErrorTextUnknownError)
{
    EXPECT_STREQ(JsonParserInterface::get_error_text(static_cast<JsonError>(999)), "unknown error");
}

TEST(JsonParserTest, GetErrorPositionNoErrorReturnsFalse)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"value"})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);

    uint32_t pos = 0, line = 0, linepos = 0;
    EXPECT_FALSE(parser->get_error_position(pos, line, linepos));
}

TEST(JsonParserTest, ParseArrayAtTopLevel)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("[1,2,3]");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseDeepNestedExceedsMaxDepth)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"a":{"b":{"c":{"d":{}}}}})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 2), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidTrueKeyword)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":trux})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidFalseKeyword)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":falsy})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidNullKeyword)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":nill})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidEscapeSequence)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"\x00"})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseInvalidUnicodeEscape)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"\uXXXX"})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseUnterminatedString)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"unterminated)");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseUnterminatedObject)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"value")");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseUnterminatedArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"arr":[1,2,3)");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseMissingColon)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key" "value"})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseTrailingCommaInArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"arr":[1,2,]})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, CreateParserWithNullMemoryReturnsNull)
{
    NullStorer storer;
    auto* parser = JsonParserInterface::create_parser(4096, nullptr, storer);
    EXPECT_EQ(parser, nullptr);
}

TEST(JsonParserTest, ParseArrayInArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"nested":[[1],[2]]})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, StorerErrorOnCloseObject)
{
    FailingStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_STORER_ERROR);
}

TEST(JsonParserTest, StorerErrorOnCloseArray)
{
    FailingStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"arr":[]})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, StorerErrorOnAddValue)
{
    FailingStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"key":"value"})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_STORER_ERROR);
}

TEST(JsonParserTest, ParseArrayWithFalseInArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"arr":[false]})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseVeryLargeNegativeNumber)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"val":-9999999999999})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseMaxDepthExactly)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"a":{"b":{}}})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 3), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseExceedsMaxDepthArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"a":[[[1]]]})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 2), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseJsonWithCarriageReturnWhitespace)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("{\"key\"\r:\r\"value\"}");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseJsonWithTabWhitespace)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("{\"key\"\t:\t\"value\"}");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseJsonWithMixedWhitespace)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("{ \r\n\t \"key\" \r\n\t : \r\n\t \"value\" \r\n\t }");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNumbersDigits5Through9)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"a":5,"b":6,"c":7,"d":8,"e":9})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNumberStartingWith5)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"val":567})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNumberStartingWith9)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss(R"({"val":987654})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseEmptyInput)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseWhitespaceOnlyInput)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("   \r\n\t   ");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseJsonWithTrailingWhitespace)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("{\"key\":\"value\"}   \r\n\t   ");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseJsonWithOnlyTrailingWhitespaceNoOtherChars)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);

    std::istringstream ss("{\"a\":1}                              ");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseTrueFailsAtR)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":t1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseTrueFailsAtU)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":tr1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseFalseFailsAtA)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":f1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseFalseFailsAtL)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":fa1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseFalseFailsAtS)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":fal1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNullFailsAtL1)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":nu1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNullFailsAtL2)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"key":nul1})");
    JsonInputIStream input(ss);
    EXPECT_NE(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseFalseInObject)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"flag":false})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNullInObject)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"val":null})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseTrueInArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"arr":[true]})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

TEST(JsonParserTest, ParseNullInArray)
{
    NullStorer storer;
    alignas(8) char buf[4096];
    auto* parser = JsonParserInterface::create_parser(sizeof(buf), buf, storer);
    ASSERT_NE(parser, nullptr);
    std::istringstream ss(R"({"arr":[null]})");
    JsonInputIStream input(ss);
    EXPECT_EQ(parser->parse(input, 10), JSON_NO_ERROR);
}

class MockParserForStringTest : public JsonParserInterface {
    NullStorer m_storer;
public:
    bool m_add_extra_char_result = true;

    JsonError parse(JsonInputInterface&, const uint32_t) noexcept override { return JSON_NO_ERROR; }
    bool get_error_position(uint32_t&, uint32_t&, uint32_t&) const noexcept override { return false; }
    JsonParserBaseItem* create(const char) noexcept override { return nullptr; }
    bool add_extra_char() noexcept override { return m_add_extra_char_result; }
    bool set_old_memory(void*) noexcept override { return true; }
    JsonStorerInterface& get_json_storer() noexcept override { return m_storer; }
    JsonError get_first_char_after_whiterspace(JsonInputInterface&, char&) noexcept override { return JSON_NO_ERROR; }
    bool increment_caller_deepness() noexcept override { return true; }
    bool decrement_caller_deepness() noexcept override { return true; }
};

TEST(JsonParserTest, StringParseWithNonQuoteInputReturnsError)
{
    MockParserForStringTest mockParser;
    alignas(JsonParserStringItem) char buf[sizeof(JsonParserStringItem) + 64];
    auto* item = new (buf) JsonParserStringItem(mockParser);
    std::istringstream ss("x");
    JsonInputIStream input(ss);
    EXPECT_EQ(JSON_PARSE_ERROR, item->parse(input));
}

TEST(JsonParserTest, StringParsePushBackFailureReturnsOutOfMemory)
{
    MockParserForStringTest mockParser;
    mockParser.m_add_extra_char_result = false;
    alignas(JsonParserStringItem) char buf[sizeof(JsonParserStringItem) + 64];
    auto* item = new (buf) JsonParserStringItem(mockParser);
    std::istringstream ss(R"("a")");
    JsonInputIStream input(ss);
    EXPECT_EQ(JSON_OUT_OF_MEMORY, item->parse(input));
}
