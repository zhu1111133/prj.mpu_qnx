//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/ara/log/logger.h"

#define PIPC_MAX_LOG_LEVEL 6

// Unit under Test
#define private public
#define protected public
#include "pipc/logger/Logger.hpp"
#undef private
#undef protected

#include "logger.cpp"

#include <gtest/gtest.h>

using namespace ::testing;

namespace test
{
namespace pipc_ut
{
namespace logger
{
/// @defgroup Logger_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Logger_UT
///     :id: TS_UT_Logger
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Logger.
///
///     **Test Design**
///
///         call method of Logger and check the results.
///
///     .. doxygengroup:: Logger_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim

#if defined(PIPC_USE_ARA_DEPS)
/// @addtogroup Logger_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Ara logger**
///
/// **Test Steps**
///  1. Call Logger Defines.
///  2. Check if it works well.
///
/// **Expected Result**
///  1. Ara log interface is called correctly.
///
/// @endverbatim
TEST(Logger_UT, araLogger)
{
    mock::ara::log::Mock_CreateLogger createMock;
    mock::ara::log::createLoggerInstance = &createMock;
    mock::ara::log::Mock_Logger loggerMock;
    mock::ara::log::Mock_LogStream streamMock;

    const char* str1 = "str1";

    EXPECT_CALL(createMock, CreateLogger).WillRepeatedly(ReturnRef(loggerMock));

    {
        EXPECT_CALL(loggerMock, LogFatal).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 85));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_FATAL() << "Some string" << str1;
    }

    {
        EXPECT_CALL(loggerMock, LogError).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 92));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_ERROR() << "Some string" << str1;
    }

    {
        EXPECT_CALL(loggerMock, LogWarn).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 99));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_WARN() << "Some string" << str1;
    }

    {
        EXPECT_CALL(loggerMock, LogInfo).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 106));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_INFO() << "Some string" << str1;
    }

    {
        EXPECT_CALL(loggerMock, LogDebug).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 113));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_DEBUG() << "Some string" << str1;
    }

    {
        EXPECT_CALL(loggerMock, LogVerbose).WillOnce(ReturnRef(streamMock));
        EXPECT_CALL(streamMock, WithLocation_("logger/Logger_UT.cpp", 120));
        EXPECT_CALL(streamMock, operatorInsert_).Times(2);
        PIPC_LOG_VERBOSE() << "Some string" << str1;
    }
}
#else
/// @addtogroup Logger_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Cout logger**
///
/// **Test Steps**
///  1. Call Logger Defines.
///  2. Check if it works well.
///
/// **Expected Result**
///  1. Ara log interface is called correctly.
///
/// @endverbatim
TEST(Logger_UT, coutLogger)
{
    int lineNo = 0;
    std::stringstream value;
    std::stringstream expect;
    std::streambuf* old = std::cout.rdbuf();
    std::cout.rdbuf(value.rdbuf());

    const char* str1 = "str1";
    std::string str2 = "str2";
    std::uint8_t i1  = 26;
    std::uint16_t i2 = 26;
    std::uint32_t i3 = 26;
    std::uint64_t i4 = 26;
    std::int8_t i5   = 26;
    std::int16_t i6  = 26;
    std::int32_t i7  = 26;
    std::int64_t i8  = 26;

    // clang-format off
    lineNo = __LINE__, PIPC_LOG_VERBOSE()
                           << str1 << str2 << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "[VERBOSE]"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    ASSERT_EQ(value.str(), expect.str());

    lineNo = __LINE__, PIPC_LOG_DEBUG() << str1 << str2  << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "[DEBUG]"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    ASSERT_EQ(value.str(), expect.str());

    lineNo = __LINE__, PIPC_LOG_INFO() << str1 << str2 << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "[INFO]"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    ASSERT_EQ(value.str(), expect.str());

    lineNo = __LINE__, PIPC_LOG_WARN() << str1 << str2 << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "\033[1;93m[WARNING]\033[0m"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    ASSERT_EQ(value.str(), expect.str());

    lineNo = __LINE__, PIPC_LOG_ERROR() << str1 << str2 << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "\033[1;31m[ERROR]\033[0m"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    ASSERT_EQ(value.str(), expect.str());

    lineNo = __LINE__, PIPC_LOG_FATAL() << str1 << str2 << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 ;
    expect << "\033[1;31m[FATAL]\033[0m"
           << "[" << pipc::short_file(__FILE__) << ", l. " << lineNo << "]: " << str1 << str2
           << i1 << i2 << i3 << i4 << i5 << i6 << i7 << i8 << std::endl;
    // clang-format on

    std::cout.rdbuf(old);
}
#endif

/// @addtogroup Logger_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: short_file**
///
/// **Test Steps**
///  1. Call short_file.
///  2. Check if it works well.
///
/// **Expected Result**
///  1. short_file returns the file name if the string has only a file name without path.
///  2. short_file returns the file name with the last folder if the string has a name with path.
///
/// @endverbatim
TEST(Logger_UT, short_file)
{
    EXPECT_EQ(std::string("ghi"), ::pipc::short_file("ghi"));
    EXPECT_EQ(std::string("def/ghi"), ::pipc::short_file("abc/def/ghi"));
}
} // namespace logger
} // namespace pipc_ut
} // namespace test