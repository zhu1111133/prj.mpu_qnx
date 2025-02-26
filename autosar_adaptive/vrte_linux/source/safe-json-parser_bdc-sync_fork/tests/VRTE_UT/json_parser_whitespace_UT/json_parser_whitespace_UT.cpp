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
#include "mock_json_input.h"
#include "mock_json_factory.h"
#include "mock_json_parser.h"
#include "json_parser_base.cpp"
#include "json_parser_whitespace.cpp"

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;

class UnittestJsonParserWhitespace : public testing::Test {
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
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of the Class ParserWhitespace</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccessAndTestDefaults Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, CreateWithSuccessAndTestDefaults)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_TRUE(json_parser_whitespace_item.is_whitespace());
    EXPECT_FALSE(json_parser_whitespace_item.is_string());
    EXPECT_FALSE(json_parser_whitespace_item.is_simple_type());
    EXPECT_FALSE(json_parser_whitespace_item.is_array());
    EXPECT_FALSE(json_parser_whitespace_item.is_object());
    EXPECT_EQ(0, strcmp("WHITE", json_parser_whitespace_item.c_str()));
}
///<dt>Description</dt><dd>Storer Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, Storer)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_FALSE(json_parser_whitespace_item.add_object_storer(storer, nullptr));
    EXPECT_FALSE(json_parser_whitespace_item.add_array_storer(storer));
}
///<dt>Description</dt><dd>ParseEmptyStream Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, ParseEmptyStream)
{
    MockJsonStorer storer;
    MockJsonInput input;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_CALL(input, GetcImplementation()) .WillOnce(Return(input.GETC_FAILED));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_whitespace_item.parse(input));

}
///<dt>Description</dt><dd>ParseStreamWithWrongChar Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, ParseStreamWithWrongChar)
{
    MockJsonStorer storer;
    MockJsonInput input;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_CALL(input, GetcImplementation()) .WillOnce(Return('a'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_whitespace_item.parse(input));
}
///<dt>Description</dt><dd>ParseStreamUntilWrongChar Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, ParseStreamUntilWrongChar)
{
    MockJsonStorer storer;
    MockJsonInput input;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_CALL(input, GetcImplementation()) .WillOnce(Return(' ')) .WillOnce(Return('\r')) .WillOnce(Return('\n')) .WillOnce(Return('\t'))
            .WillOnce(Return('\n')) .WillOnce(Return('\r')) .WillOnce(Return('a'));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_whitespace_item.parse(input));
}
///<dt>Description</dt><dd>ParseStreamUntilStreamEnds Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, ParseStreamUntilStreamEnds)
{
    MockJsonStorer storer;
    MockJsonInput input;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_CALL(input, GetcImplementation()) .WillOnce(Return(' ')) .WillOnce(Return('\r')) .WillOnce(Return('\n')) .WillOnce(Return('\t'))
            .WillOnce(Return('\n')) .WillOnce(Return('\r')) .WillOnce(Return(input.GETC_FAILED));
    EXPECT_EQ(JSON_NO_ERROR, json_parser_whitespace_item.parse(input));
}
///<dt>Description</dt><dd>AddWhiteToObjectFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, AddWhiteToObjectFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_FALSE(json_parser_whitespace_item.add_object_storer(storer, "name"));
}
///<dt>Description</dt><dd>AddWhiteToArrayFailure Test</dd>
///<dt>Expected result</dt><dd>Mock calls are invoked correctly and Test is success </dd>
TEST_F(UnittestJsonParserWhitespace, AddWhiteToArrayFailure)
{
    MockJsonStorer storer;
    MockJsonParser parser;
    JsonParserWhitespaceItem json_parser_whitespace_item(parser);
    EXPECT_FALSE(json_parser_whitespace_item.add_array_storer(storer));
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
