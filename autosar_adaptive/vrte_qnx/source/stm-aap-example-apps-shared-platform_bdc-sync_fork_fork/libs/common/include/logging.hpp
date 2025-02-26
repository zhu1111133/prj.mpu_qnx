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
/// @file      logging.hpp
/// @brief     STM wrapper for ara:log and DLT.
///            This wrapper allows us to provide traces that always include
///            filename, line number and function name.
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef LOGGING_HPP_INCLUDED
#define LOGGING_HPP_INCLUDED

#include <functional>
#include <sstream>
#include <string>

#define LOG_FATAL CLogger(CLogger::LogLevel::Fatal, __FILE__, __LINE__, __func__).getStream
#define LOG_ERROR CLogger(CLogger::LogLevel::Error, __FILE__, __LINE__, __func__).getStream
#define LOG_WARN CLogger(CLogger::LogLevel::Warn, __FILE__, __LINE__, __func__).getStream
#define LOG_INFO CLogger(CLogger::LogLevel::Info, __FILE__, __LINE__, __func__).getStream
#define LOG_DEBUG CLogger(CLogger::LogLevel::Debug, __FILE__, __LINE__, __func__).getStream
#define LOG_VERBOSE CLogger(CLogger::LogLevel::Verbose, __FILE__, __LINE__, __func__).getStream

/// @brief Quote given message.
/// @param [in] message     message to quote
/// @return                 "message"
std::string quote(const std::string& message);

/// @brief Logger class for stdout.
///
/// CLogger encapsulates the differences between sending traces to ara:log and sending them to stdout.
class CLogger
{
public:
    /// @brief List of log levels.
    enum class LogLevel
    {
        Off = 0,
        Fatal,
        Error,
        Warn,
        Info,
        Debug,
        Verbose,
        Count
    };

    /// Typedef for callback function syntax.
    typedef std::function<void(LogLevel, const std::string&)> callback_t;

    /// @brief Initialize logging.
    /// Set the callback to which all log messages shall be forwarded.
    /// It is safe to not call Init().
    /// @param f_callback   Callback
    /// @param f_min        Minimum log level. All log messages below f_min will be ignored.
    static void Init(callback_t f_callback, LogLevel f_min = LogLevel::Verbose) noexcept;

    /// @brief Get the current callback.
    /// This method can be used in order to temporary replace the callback method
    /// (e.g. for unit tests).
    static callback_t GetCallback();

    /// @brief Get the current minimum log level.
    /// This method can be used in order to temporary replace the callback method
    /// (e.g. for unit tests).
    static LogLevel GetMinLogLevel();

    /// @brief Constructor
    /// @param f_level      Trace level.
    /// @param f_file       Path to file that raised this trace.
    ///                     Directory will be stripped from the file path.
    /// @param f_line       Line that raised this trace.
    /// @param f_func       Function that raised this trace.
    CLogger(LogLevel f_level, const char* f_file, int f_line, const char* f_func);

    /// @brief Destructor
    virtual ~CLogger();

    /// @brief Get the stream object for appending additional strings to the trace message.
    std::stringstream& getStream();

protected:
    LogLevel          m_level;
    std::stringstream m_stream;
    std::string       m_appendix;
};

/// @brief Callback function that forwards logs to a stream.
/// This function is not automatically installed, but can be used in CLogger::Init().
/// @param f_stream         output stream (e.g. std::cout)
/// @param f_level          log level
/// @param f_message        log message
void log_callback_stdout(std::ostream& f_stream, CLogger::LogLevel f_level, const std::string& f_message);

#endif  // LOGGING_HPP_INCLUDED
