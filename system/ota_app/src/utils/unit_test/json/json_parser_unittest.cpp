#include "gtest/gtest.h"
#include <sstream>
#include "inc/json_parser.h"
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
