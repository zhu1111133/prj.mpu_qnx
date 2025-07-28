/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "mock_json_parser_base.h"
#include "mock_json_storer.h"
#include "mock_json_parser.h"
#include "json_parser_factory.cpp"
#include "json_parser_base.cpp"
#include "json_parser_number.cpp"
#include "json_parser_string.cpp"
#include "json_parser_whitespace.cpp"
#include "json_parser_keywords.cpp"
#include "json_parser_value.cpp"
#include "json_parser_array.cpp"
#include "json_parser_object.cpp"

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class UnittestJsonParserFactory : public testing::Test {
public:
    static void SetUpTestCase()
    {
    }
    static void TearDownTestCase()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
    }
    uint64_t m_memory[1024];
};
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class JsonParserFactory</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccess Test</dd>
///<dt>Expected result</dt><dd>factory created successfully</dd>
TEST_F(UnittestJsonParserFactory, CreateWithSuccess)
{
    EXPECT_NO_THROW(JsonParserItemFactory factory(sizeof(m_memory), m_memory));
}
///<dt>Description</dt><dd>AddExtraAndSetOldSuccess Test</dd>
///<dt>Expected result</dt><dd>adding extra char is success</dd>
TEST_F(UnittestJsonParserFactory, AddExtraAndSetOldSuccess)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    EXPECT_TRUE(factory.add_extra_char());
    EXPECT_TRUE(factory.set_old_memory(m_memory));
}
///<dt>Description</dt><dd>AddExtraFailure Test</dd>
///<dt>Expected result</dt><dd>adding extra char is failed</dd>
TEST_F(UnittestJsonParserFactory, AddExtraFailure)
{
    JsonParserItemFactory factory(0, m_memory);
    EXPECT_FALSE(factory.add_extra_char());
}
///<dt>Description</dt><dd>SetOldFailure Test</dd>
///<dt>Expected result</dt><dd>setting old memory is failed</dd>
TEST_F(UnittestJsonParserFactory, SetOldFailure)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    EXPECT_FALSE(factory.set_old_memory(m_memory));
}
///<dt>Description</dt><dd>CheckCorrectType Test</dd>
///<dt>Expected result</dt><dd>Type checked correctly</dd>
TEST_F(UnittestJsonParserFactory, CheckCorrectType)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    JsonParserItemFactory factory_empty(0, m_memory);
    MockJsonStorer storer;
    MockJsonParser parser;
    for(int i=0; i < 256; ++i)
    {
        JsonParserBaseItem *item = factory_empty.create(static_cast<char>(i), parser);
        EXPECT_EQ(nullptr, item);
        item = factory.create(static_cast<char>(i), parser);
        EXPECT_NE(nullptr, item);
        switch (static_cast<char>(i))
        {
            case ' '  :
            case '\r' :
            case '\n' :
            case '\t' :
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("WHITE", item->c_str()));
                break;
            case '-' :
            case '0' :
            case '1' :
            case '2' :
            case '3' :
            case '4' :
            case '5' :
            case '6' :
            case '7' :
            case '8' :
            case '9' :
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                break;
            case '"' :
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_TRUE(item->is_string());
                break;
            case 't' :
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("true", item->c_str()));
                break;
            case 'f' :
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("false", item->c_str()));
                break;
            case 'n' :
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("null", item->c_str()));
                break;
            case '[' :
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_TRUE(item->is_array());
                break;
            case '{' :
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_TRUE(item->is_object());
                break;
            case JSON_VALUE_CHAR : // special case : create value item
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("VALUE", item->c_str()));
                break;
            default:
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("INVALID", item->c_str()));
                break;
        }
        EXPECT_TRUE(factory.set_old_memory(m_memory));
    }
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
