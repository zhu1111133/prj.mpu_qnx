#ifndef BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED
#define BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED

#include <functional>
#include <mutex>
#include <sstream>
#include <string>
#include "utilitymacros.hpp"
#include "log/Log_Enum.hpp"

#ifdef STM_LOG_CONTEXT

#define LOG_FATAL                                                                                                      \
    stm::CLogger(stm::CLogger::LogLevel::Fatal,                                          \
                                stm::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __FUNCTION__)   \
        .getStream() << "[" << pthread_self() << "]"
#define LOG_ERROR                                                                                                      \
    stm::CLogger(stm::CLogger::LogLevel::Error,                                          \
                                stm::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __FUNCTION__)   \
        .getStream() << "[" << pthread_self() << "]"
#define LOG_WARN                                                                                                      \
    stm::CLogger(stm::CLogger::LogLevel::Warn,                                           \
                                stm::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __FUNCTION__)   \
        .getStream() << "[" << pthread_self() << "]"
#define LOG_INFO                                                                                                      \
    stm::CLogger(stm::CLogger::LogLevel::Info,                                           \
                                stm::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __FUNCTION__)   \
        .getStream() << "[" << pthread_self() << "]"
#define LOG_DEBUG                                                                                                \
    stm::CLogger(stm::CLogger::LogLevel::Debug,                                          \
                                stm::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __FUNCTION__)   \
        .getStream() << "[" << pthread_self() << "]"
#endif

namespace stm
{

/// @brief Quote given message.
/// @param [in] f_message   message to quote
/// @return                 "message"
std::string quote(const std::string& f_message);
std::string quote(const char* f_message);

/// @brief Logger class for stdout.
///
/// CLogger encapsulates the differences between sending traces to ara:log and sending them to stdout.
class CLogger
{
public:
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

    /// Typedef for callback function syntax.
    typedef std::function<void(Context, LogLevel, const std::string&)> callback_t;

    /// @brief Initialize logging.
    /// Set the callback to which all log messages shall be forwarded.
    /// It is safe to not call Init().
    /// @param f_callback   Callback
    /// @param f_min        Minimum log level. All log messages below f_min will be ignored.
    static void Init(callback_t f_callback, LogLevel f_min = LogLevel::Verbose);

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
    /// @param f_context    Trace context.
    /// @param f_file       Path to file that raised this trace.
    ///                     Directory will be stripped from the file path.
    /// @param f_line       Line that raised this trace.
    /// @param f_func       Function that raised this trace.
    CLogger(LogLevel f_level, Context f_context, const char* f_file, int f_line, const char* f_func);       /*PRQA S 2427*/

    ~CLogger() noexcept;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CLogger);

    /// @brief Get the stream object for appending additional strings to the trace message.
    std::stringstream& getStream() noexcept;

protected:
    Context           m_context;
    LogLevel          m_level;
    std::stringstream m_stream;
    std::string       m_appendix;
};

extern CLogger::callback_t g_callback;
extern CLogger::LogLevel   g_minLogLevel;
extern std::mutex          g_callbackMutex;

/// @brief Callback function that forwards logs to a stream.
/// This function is not automatically installed, but can be used in CLogger::Init().
/// @param f_stream         output stream (e.g. std::cout)
/// @param f_context        log context
/// @param f_level          log level
/// @param f_message        log message
void log_callback_stdout(std::ostream&      f_stream,
                         Context   f_context,
                         CLogger::LogLevel  f_level,
                         const std::string& f_message);

}  // namespace stm

#endif  // BOSCH_VRTE_STM_LOGGING_HPP_INCLUDED
