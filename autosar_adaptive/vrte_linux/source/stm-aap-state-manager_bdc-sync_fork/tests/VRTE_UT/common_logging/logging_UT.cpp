//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/common_logging/logging_UT.cpp
/// @brief     Unit tests for STM logging API
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the logging component.</ts_dd>

#define STM_LOG_CONTEXT ALL
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/event.hpp"

#include <gtest/gtest.h>
#include <sstream>

using namespace bosch::vrte::stm;

class CommonLogging_Test : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_oldcallback    = CLogger::GetCallback();
        m_oldMinLogLevel = CLogger::GetMinLogLevel();
    }

    void TearDown() override
    {
        CLogger::Init(m_oldcallback, m_oldMinLogLevel);
    }
    CLogger::callback_t m_oldcallback;
    CLogger::LogLevel   m_oldMinLogLevel;
};

/// <dt>Description</dt><dd>Call quote with empty string.</dd>
/// <dt>Expected result</dt><dd>Returns "".</dd>
TEST_F(CommonLogging_Test, quote_emptyString_onlyQuotes)
{
    EXPECT_EQ("\"\"", quote(""));
    EXPECT_EQ("\"\"", quote(std::string()));
}

/// <dt>Description</dt><dd>Call quote() with sample string.</dd>
/// <dt>Expected result</dt><dd>Returns string with quotes.</dd>
TEST_F(CommonLogging_Test, quote_fooString_fooInQuotes)
{
    EXPECT_EQ("\"foo\"", quote("foo"));
}

/// <dt>Description</dt><dd>Create a debug log message.</dd>
/// <dt>Expected result</dt><dd>Log message contains filename, line, and function.</dd>
TEST_F(CommonLogging_Test, CLogger_LogDebug_CallbackWithFileAndLine)
{
    CLogger::Context  context;
    CLogger::LogLevel level;
    std::string       message;

    CLogger::callback_t callback = [&](CLogger::Context f_context, CLogger::LogLevel f_level,
                                       const std::string& f_message) {
        context = f_context;
        level   = f_level;
        message = f_message;
    };

    CLogger::Init(callback, CLogger::LogLevel::Verbose);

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

    CLogger::callback_t callback = [&](CLogger::Context, CLogger::LogLevel, const std::string&) { called = true; };

    CLogger::Init(callback, CLogger::LogLevel::Warn);

    LOG_DEBUG() << "foo";

    EXPECT_FALSE(called);
}

// Subclassing CLogger in order to access m_appendix.
class CLoggerPublic : public CLogger
{
public:
    CLoggerPublic(LogLevel f_level, Context f_context, const char* f_file, int f_line, const char* f_func)
        : CLogger(f_level, f_context, f_file, f_line, f_func)
    {
    }

    std::string getAppendix() const
    {
        return m_appendix;
    }
};

/// <dt>Description</dt><dd>Create log message with a relative file path.</dd>
/// <dt>Expected result</dt><dd>Relative file path is correctly used for trace appendix.</dd>
TEST_F(CommonLogging_Test, Constructor_relativeFilePath_filenameKept)
{
    {
        CLoggerPublic logger(CLogger::LogLevel::Warn, CLogger::Context::ALL, "rel.path", 42, "func()");
        EXPECT_TRUE(strcmp(logger.getAppendix().c_str(), "(rel.path:42,func())") == 0);
    }
}

/// <dt>Description</dt><dd>Create log message with an empty file path.</dd>
/// <dt>Expected result</dt><dd>Nullptr is converted to string "none".</dd>
TEST_F(CommonLogging_Test, Constructor_noFile_filenameNone)
{
    CLoggerPublic logger(CLogger::LogLevel::Warn, CLogger::Context::ALL, nullptr, 42, "func()");
    EXPECT_TRUE(strcmp(logger.getAppendix().c_str(), "(none:42,func())") == 0);
}

/// <dt>Description</dt><dd>Create log message with an empty function name.</dd>
/// <dt>Expected result</dt><dd>Nullptr is converted to string "none".</dd>
TEST_F(CommonLogging_Test, Constructor_noFunc_funcnameNone)
{
    CLoggerPublic logger(CLogger::LogLevel::Warn, CLogger::Context::ALL, "rel.path", 42, nullptr);
    EXPECT_TRUE(strcmp(logger.getAppendix().c_str(), "(rel.path:42,none)") == 0);
}

/// <dt>Description</dt><dd>Create log message with severity Fatal and context ALL.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_ALLFatal_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::ALL, CLogger::LogLevel::Fatal, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("ALL") != std::string::npos);
    EXPECT_TRUE(output.find("FATAL") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Error and context CM.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_CMError_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::CM, CLogger::LogLevel::Error, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("CM") != std::string::npos);
    EXPECT_TRUE(output.find("ERROR") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Warn and context EH.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_EHWarn_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::EH, CLogger::LogLevel::Warn, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("EH") != std::string::npos);
    EXPECT_TRUE(output.find("WARN") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Info and context FGM.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_FGMInfo_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::FGM, CLogger::LogLevel::Info, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("FGM") != std::string::npos);
    EXPECT_TRUE(output.find("INFO") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Debug and context OSM.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_OSMDebug_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::OSM, CLogger::LogLevel::Debug, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("OSM") != std::string::npos);
    EXPECT_TRUE(output.find("DEBUG") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Verbose and context SM.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_SMVerbose_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::SM, CLogger::LogLevel::Verbose, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("SM") != std::string::npos);
    EXPECT_TRUE(output.find("VERBOSE") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}

/// <dt>Description</dt><dd>Create log message with severity Unknown and context Unknown.</dd>
/// <dt>Expected result</dt><dd>Severity and context correctly forwarded.</dd>
TEST_F(CommonLogging_Test, callbackStdout_UnknownUnknown_resultContainsLevelMessageAndContext)
{
    std::stringstream ss;
    log_callback_stdout(ss, CLogger::Context::Count, CLogger::LogLevel::Count, "foo");
    std::string output = ss.str();
    EXPECT_TRUE(output.find("???") != std::string::npos);
    EXPECT_TRUE(output.find("<unknown>") != std::string::npos);
    EXPECT_TRUE(output.find("foo") != std::string::npos);
}
