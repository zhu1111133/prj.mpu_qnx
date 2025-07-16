/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//
// JsonInputIStream is used for tests because JsonInputInterface cannot be instanced
//
//=============================================================================
*/

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <istream>
#define private public
#include "json_input_interface.h"

namespace MockStd {
class MockIstream {
public:
    static constexpr const char GETC_CLOSED = 0;
    static constexpr const char GETC_EXCEPTION = 1;
    MOCK_METHOD0(GetC, char());
    MOCK_METHOD0(Noskipws, void());
    bool get(char &c)
    {
        c = GetC();
        if (c == GETC_CLOSED)
        {
            return false;
        }
        if (c == GETC_EXCEPTION)
        {
            throw int(-1);
        }
        return true;
    }
};

void noskipws(MockIstream &stream)
{
    stream.Noskipws();
}

}

#define std MockStd
#define istream MockIstream
#include "json_input_istream.h"
#undef istream
#undef std

using ::testing::_;
using ::testing::Return;
using ::testing::Mock;
using ::testing::Invoke;
using ::testing::AnyNumber;

using namespace bosch::vrte::json;


class JsonInputInterfaceTest : public testing::Test {
public:
    static constexpr const size_t MAX_STRING = 256;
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
        Mock::VerifyAndClearExpectations(&m_istream);
    }
    MockStd::MockIstream m_istream;
};
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of JsonInputInterface class</ts_dd><ttd>

///<dt>Description</dt><dd>CreateIstreamInterfaceSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>

TEST_F(JsonInputInterfaceTest, CreateIstreamInterfaceSuccess)
{
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    EXPECT_NO_THROW(JsonInputIStream json_input_istream(m_istream));
}
///<dt>Description</dt><dd>GetcImplementationSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcImplementationSuccess)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return('x'));
    EXPECT_TRUE(json_input_istream.getc_implementation(c));
    EXPECT_EQ('x', c);
}
///<dt>Description</dt><dd>GetcImplementationNoCharLeftFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcImplementationNoCharLeftFailed)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return(m_istream.GETC_CLOSED));
    EXPECT_FALSE(json_input_istream.getc_implementation(c));
}
///<dt>Description</dt><dd>GetcImplementationExceptionFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcImplementationExceptionFailed)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return(m_istream.GETC_EXCEPTION));
    EXPECT_FALSE(json_input_istream.getc_implementation(c));
}

//
///<dt>Description</dt><dd>GetcSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcSuccess)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return('y'));
    EXPECT_TRUE(json_input_istream.get(c));
    EXPECT_EQ('y', c);
}
///<dt>Description</dt><dd>GetcSuccessPutBackAndGetItAgainSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcSuccessPutBackAndGetItAgainSuccess)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return('y'));
    EXPECT_TRUE(json_input_istream.get(c));
    EXPECT_EQ('y', c);
    EXPECT_NO_THROW(json_input_istream.unget());
    EXPECT_EQ('y', c);
    EXPECT_TRUE(json_input_istream.get(c));
}
///<dt>Description</dt><dd>GetcFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcFailed)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return(m_istream.GETC_CLOSED));
    EXPECT_FALSE(json_input_istream.get(c));
}

//
///<dt>Description</dt><dd>GetcBlockedBecauseOfUnget test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcBlockedBecauseOfUnget)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_NO_THROW(json_input_istream.unget());
    EXPECT_FALSE(json_input_istream.get(c));
}
///<dt>Description</dt><dd>GetcBlockedBecauseOfTooMuchUnget test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcBlockedBecauseOfTooMuchUnget)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_CALL(m_istream, GetC). WillOnce(Return('y'));
    EXPECT_TRUE(json_input_istream.get(c));
    EXPECT_EQ('y', c);
    EXPECT_NO_THROW(json_input_istream.unget());
    EXPECT_NO_THROW(json_input_istream.unget());
    EXPECT_FALSE(json_input_istream.get(c));
}

//
///<dt>Description</dt><dd>SaturatedAdd0 test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, SaturatedAdd0)
{
    uint32_t value = 0;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_NO_THROW(json_input_istream.saturated_increment(value));
    EXPECT_EQ(1U, value);
}
///<dt>Description</dt><dd>SaturatedAddMaxMinusOne test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, SaturatedAddMaxMinusOne)
{
    uint32_t value = UINT32_MAX-1;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_NO_THROW(json_input_istream.saturated_increment(value));
    EXPECT_EQ(UINT32_MAX, value);
}
///<dt>Description</dt><dd>SaturatedAddMax test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, SaturatedAddMax)
{
    uint32_t value = UINT32_MAX;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_NO_THROW(json_input_istream.saturated_increment(value));
    EXPECT_EQ(UINT32_MAX, value);
}

//
///<dt>Description</dt><dd>GetcOneChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcOneChar)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_EQ(0U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());

    EXPECT_CALL(m_istream, GetC). WillOnce(Return('y'));
    EXPECT_TRUE(json_input_istream.get(c));

    EXPECT_EQ(1U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(1U, json_input_istream.get_line_position());
}
///<dt>Description</dt><dd>Getc1000Char test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, Getc1000Char)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_EQ(0U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());

    EXPECT_CALL(m_istream, GetC). WillRepeatedly(Return('y'));
    for(int i=0; i < 1000; ++i)
    {
        EXPECT_TRUE(json_input_istream.get(c));
    }
    EXPECT_EQ(1000U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(1000U, json_input_istream.get_line_position());
}
///<dt>Description</dt><dd>GetcOneNewlineChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcOneNewlineChar)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_EQ(0U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());

    EXPECT_CALL(m_istream, GetC). WillOnce(Return('\n'));
    EXPECT_TRUE(json_input_istream.get(c));

    EXPECT_EQ(1U, json_input_istream.get_position());
    EXPECT_EQ(2U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());
}
///<dt>Description</dt><dd>Getc1000NewlineChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, Getc1000NewlineChar)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_EQ(0U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());

    EXPECT_CALL(m_istream, GetC). WillRepeatedly(Return('\n'));
    for(int i=0; i < 1000; ++i)
    {
        EXPECT_TRUE(json_input_istream.get(c));
    }
    EXPECT_EQ(1000U, json_input_istream.get_position());
    EXPECT_EQ(1001U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());
}
///<dt>Description</dt><dd>GetcOneNewlineCharAndOneNormalChar test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, GetcOneNewlineCharAndOneNormalChar)
{
    char c;
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    EXPECT_EQ(0U, json_input_istream.get_position());
    EXPECT_EQ(1U, json_input_istream.get_line());
    EXPECT_EQ(0U, json_input_istream.get_line_position());

    EXPECT_CALL(m_istream, GetC). WillOnce(Return('\n')) .WillOnce(Return('y'));
    EXPECT_TRUE(json_input_istream.get(c));
    EXPECT_TRUE(json_input_istream.get(c));

    EXPECT_EQ(2U, json_input_istream.get_position());
    EXPECT_EQ(2U, json_input_istream.get_line());
    EXPECT_EQ(1U, json_input_istream.get_line_position());
}
///<dt>Description</dt><dd>ResetToDefaults test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(JsonInputInterfaceTest, ResetToDefaults)
{
    EXPECT_CALL(m_istream, Noskipws()) .Times(1);
    JsonInputIStream json_input_istream(m_istream);
    json_input_istream.m_take_lastchar = true;
    json_input_istream.m_block_forever = true;
    json_input_istream.m_get_called_before = true;
    json_input_istream.m_pos = 1000U;
    json_input_istream.m_line = 1000U;
    json_input_istream.m_linepos = 1000U;

    EXPECT_NO_THROW(json_input_istream.reset_to_defaults());

    EXPECT_FALSE(json_input_istream.m_take_lastchar);
    EXPECT_FALSE(json_input_istream.m_block_forever);
    EXPECT_FALSE(json_input_istream.m_get_called_before);
    EXPECT_EQ(0U, json_input_istream.m_pos);
    EXPECT_EQ(1U, json_input_istream.m_line);
    EXPECT_EQ(0U, json_input_istream.m_linepos);
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
