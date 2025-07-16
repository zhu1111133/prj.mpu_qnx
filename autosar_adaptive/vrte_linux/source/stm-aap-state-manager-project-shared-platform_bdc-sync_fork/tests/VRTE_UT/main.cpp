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
/// @file      tests/VRTE_UT/main.cpp
/// @brief     Main for STM unit tests
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/logging.hpp"

#include <gtest/gtest.h>

#include <cstdlib>
#include <functional>  // std::bind

using namespace bosch::vrte::stm;

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);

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
        CLogger::callback_t callback = std::bind(log_callback_stdout, std::ref(std::cout), std::placeholders::_1,
                                                 std::placeholders::_2, std::placeholders::_3);
        CLogger::Init(callback, logLevel);
    }

    return RUN_ALL_TESTS();
}
