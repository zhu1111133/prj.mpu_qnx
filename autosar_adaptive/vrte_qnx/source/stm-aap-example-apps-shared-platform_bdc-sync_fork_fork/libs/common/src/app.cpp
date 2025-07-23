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
/// @file      app.cpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "app.hpp"
#include "constants.hpp"
#include "logging.hpp"

#include "ara/core/initialization.h"
#include "ara/log/logger.h"

// Runtime header is not needed if process is started by exm
//     the ExecutionManifest from the process has to specified the envvar PROCESSIDENTIFIER
// Alternative: com-communication-manager_LIBRARIES is needed
#include "ara/runtime.h"

#include <chrono>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>

#ifndef _GIT_HASH_
#define _GIT_HASH_ "UNTRACKED_RELEASE"
#endif

#ifndef CLOCK_BOOTTIME
// if "CLOCK_BOOTTIME" is not defined, use "CLOCK_MONOTONIC" instead
#define CLOCK_BOOTTIME CLOCK_MONOTONIC
#endif

volatile std::sig_atomic_t g_signal;
static std::ofstream       g_stream_logfile;

void signal_handler(int f_signal)
{
    LOG_INFO() << "signal_handler signal = " << f_signal;
    g_signal = f_signal;
}

static std::string get_time_string()
{
    static const unsigned        TimeStringBufferSize{51U};
    constexpr static const char* BootTimeMessage{"boottime %09ld.%06lu "};
    char                         buffer[TimeStringBufferSize];
    timespec                     tv;
    clock_gettime(CLOCK_BOOTTIME, &tv);
    static_cast<void>(snprintf(buffer, TimeStringBufferSize - 1U, BootTimeMessage, tv.tv_sec, tv.tv_nsec / 1000U));
    buffer[TimeStringBufferSize - 1U] = 0;
    return std::string(buffer);
}

void log_callback_file(std::ofstream&     f_stream,
                       std::string        f_context,
                       CLogger::LogLevel  f_level,
                       const std::string& f_message)
{
    std::string prefix = get_time_string();
    std::string appId  = f_context;
    prefix += "[" + appId + "] [" + f_context + "] ";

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
        f_stream.flush();
    }
}

/// @brief Callback function to be registered at CLogger.
/// @param f_level          log level
/// @param f_message        log message
void log_callback_aralog(const std::string& f_context, CLogger::LogLevel f_level, const std::string& f_message)
{
    static ara::log::Logger& logger = ara::log::CreateLogger(f_context, "State Management");

    switch (f_level)
    {
    case CLogger::LogLevel::Fatal:
    {
        logger.LogFatal() << f_message;
    }
    break;
    case CLogger::LogLevel::Error:
    {
        logger.LogError() << f_message;
    }
    break;
    case CLogger::LogLevel::Warn:
    {
        logger.LogWarn() << f_message;
    }
    break;
    case CLogger::LogLevel::Info:
    {
        logger.LogInfo() << f_message;
    }
    break;
    case CLogger::LogLevel::Debug:
    {
        logger.LogDebug() << f_message;
    }
    break;
    case CLogger::LogLevel::Verbose:
    default:  // Just in case we missed a log level.
    {
        logger.LogVerbose() << f_message;
    }
    break;
    }

    log_callback_file(g_stream_logfile, f_context, f_level, f_message);
}

CApp::CApp(const std::string& f_name, const std::string& f_traceId)
    : m_name(f_name)
    , m_traceId(f_traceId)
{
    setenv("LOGTRACEPROCESSID", f_traceId.c_str(), 1);
    setenv("LOGTRACEPROCESSDESC", "", 1);
    setenv("LOGTRACEDEFAULTLOGLEVEL", "verbose", 1);
    setenv("LOGTRACELOGMODE", "network,console", 1);
}

bool CApp::init()
{
    auto result = ara::core::Initialize();
    if (!result)
    {
        ara::core::ErrorCode ec = result.Error();
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]" << std::endl;
        return false;
    }

    std::string logfilePath = "/tmp/" + m_traceId + ".traces";
    g_stream_logfile.open(logfilePath, std::ios::out | std::ios::ate);
    CLogger::Init(std::bind(log_callback_aralog, m_traceId, std::placeholders::_1, std::placeholders::_2));

    LOG_INFO() << m_name << ": process start - GIT-HASH: " << _GIT_HASH_;

    static_cast<void>(ara::Runtime::GetInstance(m_name));

    std::signal(SIGTERM, signal_handler);

    return true;
}

int CApp::deinit()
{
    LOG_INFO() << m_name << ": process terminate";
    g_stream_logfile.close();
    auto result = ara::core::Deinitialize();
    if (!result)
    {
        ara::core::ErrorCode ec = result.Error();
        std::cout << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]" << std::endl;
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

void CApp::waitForSigterm()
{
    // @todo: Use std::condition_variable that is notified in signal handler.
    while (g_signal != SIGTERM)
    {
        std::this_thread::sleep_for(c_waitForSigtermInterval);
    }
}

void CApp::execUntilSigterm(std::function<void(void)> f_function, std::chrono::milliseconds f_sleep)
{
    while (g_signal != SIGTERM)
    {
        f_function();
        std::this_thread::sleep_for(f_sleep);
    }
}
