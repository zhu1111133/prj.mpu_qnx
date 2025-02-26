#ifndef COM_ARA_LOG_LOGGER_HPP
#define COM_ARA_LOG_LOGGER_HPP

#include "ara/core/string_view.h"

#include <iostream>
#include <sstream>

// Set a default log level so we don't flood the console
#define COM_LOG_LEVEL_OFF 0
#define COM_LOG_LEVEL_FATAL 1
#define COM_LOG_LEVEL_ERROR 2
#define COM_LOG_LEVEL_WARN 3
#define COM_LOG_LEVEL_INFO 4
#define COM_LOG_LEVEL_DEBUG 5
#define COM_LOG_LEVEL_VERBOSE 6

#ifndef COM_MAX_LOG_LEVEL
#    define COM_MAX_LOG_LEVEL COM_LOG_LEVEL_ERROR
#endif

namespace ara
{
namespace log
{
enum class LogLevel : std::uint8_t
{
    kOff     = 0x00, ///< No logging
    kFatal   = 0x01, ///< Fatal error, not recoverable
    kError   = 0x02, ///< Error with impact to correct functionality
    kWarn    = 0x03, ///< Warning if correct behavior cannot be ensured
    kInfo    = 0x04, ///< Informational, providing high level understanding
    kDebug   = 0x05, ///< Detailed information for programmers
    kVerbose = 0x06  ///< Extra-verbose debug messages (highest grade of information)
};

/** @brief Log stream for printing to LogStream. */
class LogStream
{
public:
    /** @brief Destructor. */
    ~LogStream()
    {
        std::cout << std::endl;
    }

    /** @brief Sink for streamop calls with variables(const bool). */
    ara::log::LogStream& operator<<(const bool val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with variables(integrals). */
    template<typename T, typename std::enable_if<std::is_integral<T>::value, bool>::type = true>
    ara::log::LogStream& operator<<(T val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with variables(const char*). */
    ara::log::LogStream& operator<<(const char* val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with variables(const string). */
    ara::log::LogStream& operator<<(const std::string val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with variables(const ara::core::StringView). */
    ara::log::LogStream& operator<<(const ara::core::StringView val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Stub WithLocation. */
    ara::log::LogStream& WithLocation(const char*, int)
    {
        return *this;
    }

    /** @brief Flushes the stream. */
    void Flush()
    {
        std::cout << std::endl;
    }
}; // LogStream

/** @brief Stubbed logger with no real functionality.
 *
 * The StubComLogger only consumes log messages, but does not forward them to a real logger.
 */
class StubComLogger
{
public:
    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    inline StubComLogger& operator<<(T&)
    {
        return *this;
    }

    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    inline StubComLogger& operator<<(const T&)
    {
        return *this;
    }

    /** @brief Stub WithLocation. */
    StubComLogger& WithLocation(const char*, int)
    {
        return *this;
    }

    /** @brief Get a pseudo-object of StubLogger. */
    inline static StubComLogger& Get()
    {
        StubComLogger* tmp = nullptr;
        return *static_cast<StubComLogger*>(tmp);
    }
}; // StubComLogger

static ara::log::LogStream logStreamInstance;

/** @brief Redirection of LogXXX callouts to LogStream depending on the max log level. */
class Logger
{
public:
    /**
     * @brief Static call to get a single static logger instance, which is instantiated once.
     */
    template<typename... TArgs>
    static Logger& GetInstance(TArgs&&...)
    {
        static Logger loggerInstance;
        return loggerInstance;
    }

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_FATAL)
    inline LogStream& LogFatal()
    {
        std::cout << "\033[1;31m[FATAL]\033[0m ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogFatal()
    {
        return StubComLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_ERROR)
    inline LogStream& LogError()
    {
        std::cout << "\033[1;31m[ERROR]\033[0m ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogError()
    {
        return StubComLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_WARN)
    inline LogStream& LogWarn()
    {
        std::cout << "\033[1;93m[WARNING]\033[0m ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogWarn()
    {
        return StubComLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_INFO)
    inline LogStream& LogInfo()
    {
        std::cout << "[INFO] ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogInfo()
    {
        return StubComLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_DEBUG)
    inline LogStream& LogDebug()
    {
        std::cout << "[DEBUG] ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogDebug()
    {
        return StubComLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_VERBOSE)
    inline LogStream& LogVerbose()
    {
        std::cout << "[VERBOSE] ";
        return logStreamInstance;
    }
#else
    inline StubComLogger& LogVerbose()
    {
        return StubComLogger::Get();
    }
#endif

}; // Logger

template<typename T>
std::string HexFormat(T num)
{
    std::stringstream stream;
    stream << std::hex << num;
    return stream.str();
}

inline Logger& CreateLogger(ara::core::StringView, ara::core::StringView)
{
    static Logger instance;
    return instance;
}

} // namespace log
} // namespace ara

#endif // COM_ARA_LOG_LOGGER_HPP
