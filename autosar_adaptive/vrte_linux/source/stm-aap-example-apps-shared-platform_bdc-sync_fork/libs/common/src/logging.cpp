//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      logging.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#include "logging.hpp"

#include <cstring>  // std::strrchr()
#include <iostream>
#include <mutex>

static CLogger::callback_t g_callback    = nullptr;
static CLogger::LogLevel   g_minLogLevel = CLogger::LogLevel::Verbose;
static std::mutex          g_callbackMutex;

std::string quote(const std::string& message)
{
    return "\"" + message + "\"";
}

void CLogger::Init(callback_t f_callback, LogLevel f_min) noexcept
{
    std::lock_guard<std::mutex> lock(g_callbackMutex);
    g_callback    = f_callback;
    g_minLogLevel = f_min;
}

CLogger::callback_t CLogger::GetCallback()
{
    std::lock_guard<std::mutex> lock(g_callbackMutex);
    return g_callback;
}

CLogger::LogLevel CLogger::GetMinLogLevel()
{
    std::lock_guard<std::mutex> lock(g_callbackMutex);
    return g_minLogLevel;
}

CLogger::CLogger(LogLevel f_level, const char* f_file, int f_line, const char* f_func)
    : m_level(f_level)
{
    // Strip path from file name.
    const char* filename = nullptr;
    if (f_file)
    {
        filename = std::strrchr(f_file, '/');
        if (filename)
        {
            filename = filename + 1;
        }
        else
        {
            filename = f_file;
        }
    }

    m_appendix = std::string("(") + (filename ? filename : "none") + ":" + std::to_string(f_line) + "," +
                 (f_func ? f_func : "none") + ")";
}

std::stringstream& CLogger::getStream()
{
    return m_stream;
}

CLogger::~CLogger()
{
    // Add the previously calculated appendix.
    m_stream << m_appendix;

    std::lock_guard<std::mutex> lock(g_callbackMutex);
    if (g_callback && m_level <= g_minLogLevel)
    {
        g_callback(m_level, m_stream.str());
    }
}

void log_callback_stdout(std::ostream& f_stream, CLogger::LogLevel f_level, const std::string& f_message)
{
    std::string prefix;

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
        // Protect write to f_stream by a mutex.
        static std::mutex           mutex;
        std::lock_guard<std::mutex> guard(mutex);
        f_stream << prefix << f_message << std::endl;
    }
}
