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
/// @file      libs/common/include/bosch/vrte/stm/logging.hpp
/// @brief     STM wrapper for ara:log and DLT.
///            This wrapper allows us to provide traces that always include
///            filename, line number and function name.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
//
// Example usage:
//
// \code
// #define STM_LOG_CONTEXT FGM
// #include "bosch/vrte/stm/logging.hpp"
//
// void foo(uint64_t event) {
//     LOG_WARN() << "This is a warning on event " << strevent(event);
// }
// \endcode
//
// When creating new log traces always answer the following questions:
//
//  1. Does the trace give meaningful information?
//     Example:
//         Bad:     "open() failed"
//         OK:      "open() failed: " << strerror(errno)
//         Good:    "open(" << quote(path) << ") failed: " << strerror(errno)
//                  << ". Maybe the current working dir is not set to base path."
//         Awesome: Give hint based on errno content.
//
//  2. Does the trace use the correct context?
//
//  3. Does the trace use the correct severity?
//     Fatal:   Program terminates right after printing this message.
//     Error:   Program will continue, but not work as expected.
//     Warning: Program will (probably) continue as expected but issue should
//              be reported to dev team.
//     Info:    Shows important status information.
//     Debug:   Debug information for developers.
//     Verbose: Verbose information with insights into the behaviour of the
//              system.
//
//  4. Does removing the trace change control flow?
//     Bad:     LOG_INFO() << set(42)
//     Good:    LOG_INFO() << getConst()
//
//  5. Does the trace expose critical data from security perspective?
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED
#define BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED

#include "bosch/vrte/stm/simple_stringstream.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
#include <functional>
#include <mutex>
#include <sstream>

#define LOG_FATAL                                                                                                      \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Fatal,                                         \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream
#define LOG_ERROR                                                                                                      \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Error,                                         \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream
#define LOG_WARN                                                                                                       \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Warn,                                          \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream
#define LOG_INFO                                                                                                       \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Info,                                          \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream
#define LOG_DEBUG                                                                                                      \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Debug,                                         \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream
#define LOG_VERBOSE                                                                                                    \
    ::bosch::vrte::stm::CLogger({::bosch::vrte::stm::CLogger::LogLevel::Verbose,                                       \
                                 ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__}) \
        .getStream

namespace bosch
{
namespace vrte
{
namespace stm
{

/// @brief Quote given message.
/// @param [in] f_message   message to quote
/// @return                 "message"
String quote(const String& f_message);
String quote(const char* f_message);
/// @brief Logger class for stdout.
///
/// CLogger encapsulates the differences between sending traces to ara:log and sending them to stdout.
class CLogger
{
public:
    // coverity[autosar_cpp14_a0_1_1_violation]
    static const size_t MaxLogMsgSize{1024U};
    // coverity[autosar_cpp14_a0_1_1_violation]
    static const size_t MaxLogAppendixSize{256U};
    /// @brief List of log levels.
    enum class LogLevel : uint8_t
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

    /// @brief List of STM log contexts.
    /// If a new context is added CLogger::getContext() and the contextNames array
    /// in CLogger() need to be updated.
    enum class Context : uint8_t
    {
        ALL,
        CM,
        EH,
        FGM,
        PLG,
        CFG,
        SH,
        SMM,
        Count
    };

    /// @brief Struct to store info of log
    struct LogInfo
    {
        LogLevel    level{};
        Context     context{};
        const char* file{};
        int         line{};
        const char* func{};
    };

    /// Typedef for callback function syntax.
    using callback_t = std::function<void(Context, LogLevel, const char*)>;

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
    /// @param f_info log's information
    CLogger(LogInfo f_info);

    /// @brief Destructor
    virtual ~CLogger();
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CLogger);

    /// @brief Get the stream object for appending additional strings to the trace message.
    SimpleStringStream<MaxLogMsgSize>& getStream();

protected:
    Context                                m_context;
    LogLevel                               m_level;
    SimpleStringStream<MaxLogMsgSize>      m_stream;
    SimpleStringStream<MaxLogAppendixSize> m_appendix;
    static callback_t                      m_callback;
    static LogLevel                        m_minLogLevel;
    static std::mutex                      m_callbackMutex;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED
