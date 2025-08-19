
#ifndef COM_TEST_STDOUTLOGGER_HPP
#define COM_TEST_STDOUTLOGGER_HPP

#include "StubLogger.hpp"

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

namespace com
{
namespace test
{
/** @brief Log stream for printing to stdout. */
class StdoutLogStream
{
public:
    /** @brief Destructor. */
    ~StdoutLogStream()
    {
        std::cout << std::endl;
    }

    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    constexpr StdoutLogStream& operator<<(T& val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with variables. */
    template<typename T>
    constexpr StdoutLogStream& operator<<(const T& val)
    {
        std::cout << val;
        return *this;
    }

    /** @brief Sink for streamop calls with functions (like std::endl). */
    constexpr StdoutLogStream& operator<<(std::ostream& (*fnc)(std::ostream&))
    {
        (*fnc)(std::cout);
        return *this;
    }
};

/** @brief Redirection of LogXXX callouts to stdout depending on the max log level. */
class StdoutLogger
{
public:
    template<typename... TArgs>
    static StdoutLogger& GetInstance(TArgs&&...)
    {
        static StdoutLogger logger;
        return logger;
    }

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_FATAL)
    inline StdoutLogStream LogFatal()
    {
        std::cout << "\033[1;31m[FATAL]\033[0m ";
        return StdoutLogStream();
    }
#else
    inline StubLogger& LogFatal()
    {
        return StubLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_ERROR)
    inline StdoutLogStream LogError()
    {
        std::cout << "\033[1;31m[ERROR]\033[0m ";
        return StdoutLogStream();
    }
#else
    inline StubLogger& LogError()
    {
        return StubLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_WARN)
    inline StdoutLogger& LogWarn()
    {
        std::cout << "\033[1;93m[WARNING]\033[0m ";
        return *this;
    }
#else
    inline StubLogger& LogWarn()
    {
        return StubLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_INFO)
    inline StdoutLogger& LogInfo()
    {
        std::cout << "[INFO] ";
        return *this;
    }
#else
    inline StubLogger& LogInfo()
    {
        return StubLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_DEBUG)
    inline StdoutLogger& LogDebug()
    {
        std::cout << "[DEBUG] ";
        return *this;
    }
#else
    inline StubLogger& LogDebug()
    {
        return StubLogger::Get();
    }
#endif

#if (COM_MAX_LOG_LEVEL >= COM_LOG_LEVEL_VERBOSE)
    inline StdoutLogger& LogVerbose()
    {
        std::cout << "[VERBOSE] ";
        return *this;
    }
#else
    inline StubLogger& LogVerbose()
    {
        return StubLogger::Get();
    }
#endif
};

} // namespace test
} // namespace com

#endif // COM_TEST_STDOUTLOGGER_HPP
