//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/simple_stringstream_UT/simple_stringstream_UT.cpp
/// @brief     Unit tests for STM logging API
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "ara/core/core_error_domain.h"
#include "bosch/vrte/stm/mock_base.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/simple_stringstream.hpp"
#include <limits>

namespace bosch
{
namespace vrte
{
namespace stm
{

class SimpleStringStream_Test : public StateManagementTest
{
};

TEST_F(SimpleStringStream_Test, stream_size0)
{
    SimpleStringStream<0U> stream;
    EXPECT_EQ(0U, strlen(stream.c_str()));
    EXPECT_NO_THROW(stream << "a");
    EXPECT_EQ(0U, strlen(stream.c_str()));
}

TEST_F(SimpleStringStream_Test, stream_size1)
{
    SimpleStringStream<1U> stream;
    EXPECT_EQ(0U, strlen(stream.c_str()));
    EXPECT_NO_THROW(stream << "a");
    EXPECT_EQ(0, strcmp(stream.c_str(), "a"));
    EXPECT_NO_THROW(stream << "a");
    EXPECT_EQ(0, strcmp(stream.c_str(), "a"));

    // check reset here
    stream.reset();
    EXPECT_EQ(0U, strlen(stream.c_str()));

    EXPECT_NO_THROW(stream << "ba");
    EXPECT_EQ(0, strcmp(stream.c_str(), "b"));
}

TEST_F(SimpleStringStream_Test, stream_size256_bigString)
{
    char array[258];
    int  i;
    for (i = 0; i < 256; ++i)
    {
        // create readable charater
        array[i]     = i % 0x20 + 0x20;
        array[i + 1] = '\0';
        SimpleStringStream<256U> stream;
        EXPECT_NO_THROW(stream << array);
        EXPECT_EQ(0, strcmp(stream.c_str(), array));
    }
    // last charakter does not work
    array[i]     = i % 0x20 + 0x20;
    array[i + 1] = '\0';
    SimpleStringStream<256U> stream;
    EXPECT_NO_THROW(stream << array);
    EXPECT_NE(0, strcmp(stream.c_str(), array));
}

TEST_F(SimpleStringStream_Test, stream_size256_partial)
{
    char                     array[258];
    int                      i;
    SimpleStringStream<256U> stream;
    for (i = 0; i < 256; ++i)
    {
        // create readable charater
        array[i]     = i % 0x20 + 0x20;
        array[i + 1] = '\0';
        EXPECT_NO_THROW(stream << array + i);
        EXPECT_EQ(0, strcmp(stream.c_str(), array));
    }
    // last charakter does not work
    array[i]     = i % 0x20 + 0x20;
    array[i + 1] = '\0';
    EXPECT_NO_THROW(stream << array + i);
    EXPECT_NE(0, strcmp(stream.c_str(), array));
}

TEST_F(SimpleStringStream_Test, String_stringstream)
{
    SimpleStringStream<10U> stream;
    String                  text("teststring");
    String                  text_to_long("teststringtolong");
    stream << text;
    EXPECT_EQ(0, strcmp(stream.c_str(), text.c_str()));
    stream.reset();
    stream << text_to_long;
    EXPECT_NE(0, strcmp(stream.c_str(), text_to_long.c_str()));
    EXPECT_EQ(0, strcmp(stream.c_str(), text.c_str()));
}

#ifdef STM_SAFE_MEMORY_ALLOCATOR

TEST_F(SimpleStringStream_Test, std_string_stringstream)
{
    SimpleStringStream<10U> stream;
    std::string             text("teststring");
    std::string             text_to_long("teststringtolong");
    stream << text;
    EXPECT_EQ(0, strcmp(stream.c_str(), text.c_str()));
    stream.reset();
    stream << text_to_long;
    EXPECT_NE(0, strcmp(stream.c_str(), text_to_long.c_str()));
    EXPECT_EQ(0, strcmp(stream.c_str(), text.c_str()));
}

#endif

TEST_F(SimpleStringStream_Test, ara_error_code)
{
    SimpleStringStream<16U> stream;
    auto                    errorCode = ara::core::MakeErrorCode(ara::core::CoreErrc::kInvalidArgument, 0);
    stream << errorCode;
    EXPECT_EQ(0, strcmp(stream.c_str(), "Invalid argument"));

    SimpleStringStream<15U> stream2;
    stream2 << errorCode;
    // string does not fit
    EXPECT_NE(0, strcmp(stream2.c_str(), "Invalid argument"));
    // but except the last character, all other is copied
    EXPECT_EQ(0, strncmp(stream2.c_str(), "Invalid argument", 15U));
}

TEST_F(SimpleStringStream_Test, numbers)
{
    SimpleStringStream<SimpleStringStream<>::MaxLogNumSizeAsChar> stream;
    char                                                          buffer[256];

    // biggest string for signed integer
    sprintf(buffer, "%" PRId64, std::numeric_limits<int64_t>::min());
    stream << std::numeric_limits<int64_t>::min();
    EXPECT_EQ(0, strcmp(stream.c_str(), buffer));

    stream.reset();
    // biggest string for unsigned integer
    sprintf(buffer, "%" PRIu64, std::numeric_limits<uint64_t>::max());
    stream << std::numeric_limits<uint64_t>::max();
    EXPECT_EQ(0, strcmp(stream.c_str(), buffer));

    stream.reset();
    // long long integer signed
    sprintf(buffer, "%lld", std::numeric_limits<long long int>::min());
    stream << std::numeric_limits<long long int>::min();
    EXPECT_EQ(0, strcmp(stream.c_str(), buffer));

    stream.reset();
    // uint32_t
    sprintf(buffer, "%" PRIu32, std::numeric_limits<uint32_t>::max());
    stream << std::numeric_limits<uint32_t>::max();
    EXPECT_EQ(0, strcmp(stream.c_str(), buffer));

    stream.reset();
    // int32_t
    sprintf(buffer, "%" PRId32, std::numeric_limits<int32_t>::min());
    stream << std::numeric_limits<int32_t>::min();
    EXPECT_EQ(0, strcmp(stream.c_str(), buffer));
}

TEST_F(SimpleStringStream_Test, numbersToBig)
{
    // buffer is 1 byte too short
    SimpleStringStream<SimpleStringStream<>::MaxLogNumSizeAsChar - 1U> stream;
    char                                                               buffer[256];

    // biggest string for signed integer
    sprintf(buffer, "%" PRId64, std::numeric_limits<int64_t>::min());
    stream << std::numeric_limits<int64_t>::min();
    EXPECT_NE(0, strcmp(stream.c_str(), buffer));
    // but except the last digit, all is copied
    EXPECT_EQ(0, strncmp(stream.c_str(), buffer, SimpleStringStream<>::MaxLogNumSizeAsChar - 1U));

    stream.reset();
    // biggest string for unsigned integer
    sprintf(buffer, "%" PRIu64, std::numeric_limits<uint64_t>::max());
    stream << std::numeric_limits<uint64_t>::max();
    // string of number does not fit
    EXPECT_NE(0, strcmp(stream.c_str(), buffer));
    // but except the last digit, all other is copied
    EXPECT_EQ(0, strncmp(stream.c_str(), buffer, SimpleStringStream<>::MaxLogNumSizeAsChar - 1U));
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
