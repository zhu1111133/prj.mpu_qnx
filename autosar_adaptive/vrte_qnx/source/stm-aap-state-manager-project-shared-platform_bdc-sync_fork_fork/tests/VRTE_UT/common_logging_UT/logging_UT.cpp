//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_logging_UT/logging_UT.cpp
/// @brief     Unit tests for STM logging API
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the logging component.</ts_dd>

#define STM_LOG_CONTEXT ALL

#include "std/mock_mutex.hpp"
#define lock_guard Mock_lock_guardDelegate
#define private public
#define protected public
#include "bosch/vrte/stm/logging.cpp"
#undef protected
#undef private
#undef lock_guard

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::AtLeast;
namespace stm = bosch::vrte::stm;

class CommonLogging_Test : public StateManagementTest
{
protected:
    void SetUp() override
    {
        m_oldcallback    = stm::CLogger::GetCallback();
        m_oldMinLogLevel = stm::CLogger::GetMinLogLevel();
    }

    void TearDown() override
    {
        stm::CLogger::Init(m_oldcallback, m_oldMinLogLevel);
        StateManagementTest::TearDown();
    }
    stm::CLogger::callback_t m_oldcallback;
    stm::CLogger::LogLevel   m_oldMinLogLevel;
};

/// <dt>Description</dt><dd>Call quote with empty string.</dd>
/// <dt>Expected result</dt><dd>Returns "".</dd>
TEST_F(CommonLogging_Test, quote_emptyString_onlyQuotes)
{
    EXPECT_EQ(stm::String("\"\""), stm::quote(""));
    EXPECT_EQ(stm::String("\"\""), stm::quote(stm::String()));
}

/// <dt>Description</dt><dd>Call quote() with sample string.</dd>
/// <dt>Expected result</dt><dd>Returns string with quotes.</dd>
TEST_F(CommonLogging_Test, quote_fooString_fooInQuotes)
{
    stm::String result = stm::quote("foo");
    EXPECT_EQ(stm::String("\"foo\""), result);
}

/// <dt>Description</dt><dd>Create a debug log message.</dd>
/// <dt>Expected result</dt><dd>Log message contains filename, line, and function.</dd>
TEST_F(CommonLogging_Test, CLogger_LogDebug_CallbackWithFileAndLine)
{
    stm::CLogger::Context  context;
    stm::CLogger::LogLevel level;
    std::string            message;

    stm::CLogger::callback_t callback = [&](stm::CLogger::Context f_context, stm::CLogger::LogLevel f_level,
                                            const std::string& f_message) {
        context = f_context;
        level   = f_level;
        message = f_message;
    };

    stm::CLogger::Init(callback, stm::CLogger::LogLevel::Verbose);

    // clang-format off
    // line and func must be defined in the same line as the debug message.
    LOG_DEBUG() << "foo"; int line = __LINE__; const char* func = __func__;
    // clang-format on

    EXPECT_NE(std::string::npos, message.find(std::to_string(line)));
    EXPECT_NE(std::string::npos, message.find("logging_UT.cpp"));
    EXPECT_NE(std::string::npos, message.find(func));
    EXPECT_NE(std::string::npos, message.find("foo"));
}

/// <dt>Description</dt><dd>Create Debug log message with Warn as minimum loglevel.</dd>
/// <dt>Expected result</dt><dd>LogCallback is not beeing called.</dd>
TEST_F(CommonLogging_Test, CLogger_LogDebugWithHigherMinLevel_CallbackNotCalled)
{
    bool called = false;

    stm::CLogger::callback_t callback = [&](stm::CLogger::Context, stm::CLogger::LogLevel, const std::string&) {
        called = true;
    };

    stm::CLogger::Init(callback, stm::CLogger::LogLevel::Warn);

    LOG_DEBUG() << "foo";

    EXPECT_FALSE(called);
}

/// <dt>Description</dt><dd>Create log message with a relative file path.</dd>
/// <dt>Expected result</dt><dd>Relative file path is correctly used for trace appendix.</dd>
TEST_F(CommonLogging_Test, Constructor_relativeFilePath_filenameKept)
{
    stm::CLogger logger({stm::CLogger::LogLevel::Warn, stm::CLogger::Context::ALL, "rel.path", 42, "func()"});
    EXPECT_TRUE(strcmp(logger.m_appendix.c_str(), "(rel.path:42,func())") == 0);
}

/// <dt>Description</dt><dd>Create log message with an empty file path.</dd>
/// <dt>Expected result</dt><dd>Nullptr is converted to string "none".</dd>
TEST_F(CommonLogging_Test, Constructor_noFile_filenameNone)
{
    stm::CLogger logger({stm::CLogger::LogLevel::Warn, stm::CLogger::Context::ALL, nullptr, 42, "func()"});
    EXPECT_TRUE(strcmp(logger.m_appendix.c_str(), "(none:42,func())") == 0);
}

/// <dt>Description</dt><dd>Create log message with an empty function name.</dd>
/// <dt>Expected result</dt><dd>Nullptr is converted to string "none".</dd>
TEST_F(CommonLogging_Test, Constructor_noFunc_funcnameNone)
{
    stm::CLogger logger({stm::CLogger::LogLevel::Warn, stm::CLogger::Context::ALL, "rel.path", 42, nullptr});
    EXPECT_TRUE(strcmp(logger.m_appendix.c_str(), "(rel.path:42,none)") == 0);
}
