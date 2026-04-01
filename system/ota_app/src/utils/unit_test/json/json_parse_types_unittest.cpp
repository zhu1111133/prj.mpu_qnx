#include "gtest/gtest.h"
#include <sstream>
#include <string>
#include <vector>
#include "inc/json_parser.h"
#include "interface/json_input_istream.h"

using namespace bosch::bsw::swupdate::json;

class RecordingStorer : public JsonStorerInterface {
public:
    std::string last_str_name;
    std::string last_str_value;
    int32_t last_int_value = 0;
    double last_double_value = 0.0;
    bool last_bool_value = false;
    int string_count = 0;
    int int_count = 0;
    int double_count = 0;
    int bool_count = 0;
    int null_count = 0;
    int array_enter_count = 0;
    int object_enter_count = 0;
    int array_int_count = 0;
    int array_string_count = 0;
    int array_bool_count = 0;

    bool CreateAndEnterSubnodeArrayToObject(const char*) noexcept override { array_enter_count++; return true; }
    bool CreateAndEnterSubnodeArrayToArray() noexcept override { array_enter_count++; return true; }
    bool CreateAndEnterSubnodeObjectToObject(const char*) noexcept override { object_enter_count++; return true; }
    bool CreateAndEnterSubnodeObjectToArray() noexcept override { object_enter_count++; return true; }
    bool AddStringToArray(const char*) noexcept override { array_string_count++; return true; }
    bool AddBoolToArray(bool) noexcept override { array_bool_count++; return true; }
    bool AddDoubleToArray(double) noexcept override { double_count++; return true; }
    bool AddInt32ToArray(int32_t) noexcept override { array_int_count++; return true; }
    bool AddNullToArray() noexcept override { null_count++; return true; }
    bool AddStringToObject(const char* n, const char* v) noexcept override {
        last_str_name = n; last_str_value = v; string_count++; return true;
    }
    bool AddBoolToObject(const char* n, bool v) noexcept override {
        last_bool_value = v; bool_count++; return true;
    }
    bool AddDoubleToObject(const char* n, double v) noexcept override {
        last_double_value = v; double_count++; return true;
    }
    bool AddInt32ToObject(const char* n, int32_t v) noexcept override {
        last_int_value = v; int_count++; return true;
    }
    bool AddNullToObject(const char* n) noexcept override { null_count++; return true; }
    bool CloseArrayAndLeaveSubnode() noexcept override { return true; }
    bool CloseObjectAndLeaveSubnode() noexcept override { return true; }
};

class JsonParseTypesTest : public ::testing::Test {
protected:
    static constexpr size_t BUF_SIZE = 8192;
    alignas(8) char buf_[BUF_SIZE];
    RecordingStorer storer_;

    JsonError parse(const std::string& json) {
        auto* parser = JsonParserInterface::create_parser(BUF_SIZE, buf_, storer_);
        if (!parser) return JSON_OUT_OF_MEMORY;
        std::istringstream ss(json);
        JsonInputIStream input(ss);
        return parser->parse(input, 10);
    }
};

TEST_F(JsonParseTypesTest, ParseObjectWithStringValue)
{
    EXPECT_EQ(parse(R"({"name":"hello"})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.string_count, 1);
    EXPECT_EQ(storer_.last_str_name, "name");
    EXPECT_EQ(storer_.last_str_value, "hello");
}

TEST_F(JsonParseTypesTest, ParseObjectWithIntegerValue)
{
    EXPECT_EQ(parse(R"({"count":42})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.int_count, 1);
    EXPECT_EQ(storer_.last_int_value, 42);
}

TEST_F(JsonParseTypesTest, ParseObjectWithDoubleValue)
{
    EXPECT_EQ(parse(R"({"pi":3.14})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.double_count, 1);
    EXPECT_NEAR(storer_.last_double_value, 3.14, 0.001);
}

TEST_F(JsonParseTypesTest, ParseObjectWithBoolAndNull)
{
    EXPECT_EQ(parse(R"({"flag":true,"data":null})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.bool_count, 1);
    EXPECT_TRUE(storer_.last_bool_value);
    EXPECT_EQ(storer_.null_count, 1);
}

TEST_F(JsonParseTypesTest, ParseArrayWithMixedTypes)
{
    EXPECT_EQ(parse(R"({"items":[1,"two",true]})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.array_enter_count, 1);
    EXPECT_EQ(storer_.array_int_count, 1);
    EXPECT_EQ(storer_.array_string_count, 1);
    EXPECT_EQ(storer_.array_bool_count, 1);
}

TEST_F(JsonParseTypesTest, ParseNestedObject)
{
    EXPECT_EQ(parse(R"({"outer":{"inner":"val"}})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.object_enter_count, 1);
    EXPECT_EQ(storer_.string_count, 1);
    EXPECT_EQ(storer_.last_str_value, "val");
}

TEST_F(JsonParseTypesTest, ParseObjectWithEscapedString)
{
    EXPECT_EQ(parse(R"({"msg":"hello\nworld"})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.string_count, 1);
    EXPECT_EQ(storer_.last_str_value, "hello\nworld");
}

TEST_F(JsonParseTypesTest, ParseObjectWithNegativeNumber)
{
    EXPECT_EQ(parse(R"({"val":-100})"), JSON_NO_ERROR);
    EXPECT_EQ(storer_.int_count, 1);
    EXPECT_EQ(storer_.last_int_value, -100);
}
