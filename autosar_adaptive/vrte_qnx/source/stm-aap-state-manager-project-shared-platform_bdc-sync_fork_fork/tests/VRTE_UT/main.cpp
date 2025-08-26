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
/// @file      tests/VRTE_UT/main.cpp
/// @brief     Main for STM unit tests
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/logging.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <functional>  // std::bind

using namespace bosch::vrte::stm;

void callback_stdout(CLogger::Context f_context, CLogger::LogLevel f_level, const String& f_message)
{
    String prefix;

    // Prepend context and loglevel when redirecting to stdout.
    static String contextNames[9] = {"ALL", "CM ", "EH ", "FGM", "PLG", "CFG", "SH ", "SMM"};
    int           contextIdx      = static_cast<int>(f_context);
    if (contextIdx >= 0 && contextIdx < static_cast<int>(sizeof(contextNames) / sizeof(String)))
    {
        prefix = "[" + contextNames[contextIdx] + "] ";
    }
    else
    {
        prefix += "[???] ";
    }

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
        prefix += "\033[41mFATAL:   \033[0m";
        break;
    case CLogger::LogLevel::Error:
        prefix += "\033[41mERROR:   \033[0m";
        break;
    case CLogger::LogLevel::Warn:
        prefix += "\033[43mWARNING: \033[0m";
        break;
    case CLogger::LogLevel::Info:
        prefix += "\033[46mINFO:    \033[0m";
        break;
    case CLogger::LogLevel::Debug:
        prefix += "DEBUG:   ";
        break;
    case CLogger::LogLevel::Verbose:
        prefix += "VERBOSE: ";
        break;
    default:
        prefix += "<unknown>: ";
        break;
    }

    {
        // Protect write by a mutex.
        static std::mutex           mutex;
        std::lock_guard<std::mutex> guard(mutex);
        std::cout << prefix << f_message << std::endl;
    }
}

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    bosch::vrte::stm::StmMemoryPool::get().initialize(16777216);
#endif

    char* enableLog   = std::getenv("STM_ENABLE_LOG");
    char* logLevelStr = std::getenv("STM_LOG_LEVEL");

    CLogger::LogLevel logLevel = CLogger::LogLevel::Verbose;
    if (logLevelStr)
    {
        if (0 == ::strcmp(logLevelStr, "fatal"))
        {
            logLevel = CLogger::LogLevel::Fatal;
        }
        else if (0 == ::strcmp(logLevelStr, "error"))
        {
            logLevel = CLogger::LogLevel::Error;
        }
        else if (0 == ::strcmp(logLevelStr, "warn"))
        {
            logLevel = CLogger::LogLevel::Warn;
        }
        else if (0 == ::strcmp(logLevelStr, "info"))
        {
            logLevel = CLogger::LogLevel::Info;
        }
        else if (0 == ::strcmp(logLevelStr, "debug"))
        {
            logLevel = CLogger::LogLevel::Debug;
        }
    }

    if (enableLog && 0 != ::strcmp(enableLog, "0") && 0 != ::strcmp(enableLog, ""))
    {
        CLogger::Init(callback_stdout, logLevel);
    }

    auto result = RUN_ALL_TESTS();
#ifdef STM_SAFE_MEMORY_ALLOCATOR
    if (bosch::vrte::stm::StmMemoryPool::get().is_initialized())
    {
        bosch::vrte::stm::StmMemoryPool::get().deinitialize();
    }
#endif

    return result;
}
