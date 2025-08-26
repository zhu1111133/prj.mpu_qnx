//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_LOGGER_HPP
#define PIPC_LOGGER_HPP

#if defined(PIPC_USE_ARA_DEPS)
#    include "ara/log/logger.h"
#else
#    include <iostream>
#endif

namespace pipc
{
namespace logger
{
#if defined(PIPC_USE_ARA_DEPS)
/**
 * @brief Get ara logger object.
 */
ara::log::Logger& GetLogger();
#else
#    define PIPC_LOG_LEVEL_OFF 0
#    define PIPC_LOG_LEVEL_FATAL 1
#    define PIPC_LOG_LEVEL_ERROR 2
#    define PIPC_LOG_LEVEL_WARN 3
#    define PIPC_LOG_LEVEL_INFO 4
#    define PIPC_LOG_LEVEL_DEBUG 5
#    define PIPC_LOG_LEVEL_VERBOSE 6

// Default log level is WARN, if nothing is set
#    ifndef PIPC_MAX_LOG_LEVEL
#        define PIPC_MAX_LOG_LEVEL PIPC_LOG_LEVEL_WARN
#    endif

/**
 * @brief Wrapper for std::cout.
 */
class CoutWrapper
{
public:
    ~CoutWrapper()
    {
        std::cout << std::endl;
    }

    template<typename T>
    CoutWrapper& operator<<(const T& type)
    {
        std::cout << type;
        return *this;
    }
};

/** @brief Stubbed logger with no real functionality.
 *
 * The StubLogger only consumes log messages, but does not forward them to a real logger.
 */
class StubLogger
{
public:
    /** @brief Sink for streamop calls with variables. */
    // clang-format off
    /* RULECHECKER_comment(2, 2, check_cheap_to_copy_in_parameter, "Sizes of template parameters are variable", true) */
    // clang-format on
    template<typename T>
    constexpr StubLogger& operator<<(const T&)
    {
        return *this;
    }

    /** @brief Get a pseudo-object of StubLogger. */
    static StubLogger& Get()
    {
        static StubLogger stubLogger;
        return stubLogger;
    }
};
#endif
} // namespace logger

/**
 * @brief Logger interface for messages within PIPC.
 *
 * The logger interface can be redirected to forward log messages to
 * any logger implementation. By default PIPC compiles with
 * log messages directed towards std::cout.
 *
 * Logging can be configured to a max. level at compile time (to reduce the
 * size & runtime of the PIPC library).
 *
 * Logging can be additionally configured to a max. level at runtime, if the logger
 * implementation supports this. Note that the max. level set at runtime cannot
 * exceed the max. level set at compile time.
 *
 */

/**
 * @brief Function which takes a substring of a __FILE__ macro.
 *
 * The string is reduced to show only the file name and the last folder.
 * Example: "abc/def/ghi" becomes "def/ghi"
 *
 * @todo
 * Still stores the full strings in memory, is that a problem?
 */
template<size_t N>
inline const char* short_file(const char (&str)[N])
{
    size_t slashCount = 0UL;
    for (size_t pos = N - 1UL; pos > 0UL; pos--)
    {
        if (str[pos] == '/')
        {
            slashCount++;
            if (slashCount == 2UL)
            {
                return &str[pos + 1UL];
            }
        }
    }
    return str;
}

#if defined(PIPC_USE_ARA_DEPS)
/** @brief Logger for fatal severity. */
#    define PIPC_LOG_FATAL() pipc::logger::GetLogger().LogFatal().WithLocation(pipc::short_file(__FILE__), __LINE__)
/** @brief Logger for error severity. */
#    define PIPC_LOG_ERROR() pipc::logger::GetLogger().LogError().WithLocation(pipc::short_file(__FILE__), __LINE__)
/** @brief Logger for warn severity. */
#    define PIPC_LOG_WARN() pipc::logger::GetLogger().LogWarn().WithLocation(pipc::short_file(__FILE__), __LINE__)
/** @brief Logger for info severity. */
#    define PIPC_LOG_INFO() pipc::logger::GetLogger().LogInfo().WithLocation(pipc::short_file(__FILE__), __LINE__)
/** @brief Logger for debug severity. */
#    define PIPC_LOG_DEBUG() pipc::logger::GetLogger().LogDebug().WithLocation(pipc::short_file(__FILE__), __LINE__)
/** @brief Logger for verbose severity. */
#    define PIPC_LOG_VERBOSE() pipc::logger::GetLogger().LogVerbose().WithLocation(pipc::short_file(__FILE__), __LINE__)
#else
/** @brief Logger for fatal severity. */
#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_FATAL)
#        define PIPC_LOG_FATAL()                                                                                \
            pipc::logger::CoutWrapper() << "\033[1;31m[FATAL]\033[0m[" << pipc::short_file(__FILE__) << ", l. " \
                                        << __LINE__ << "]: "
#    else
#        define PIPC_LOG_FATAL() pipc::logger::StubLogger::Get()
#    endif

#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_ERROR)
/** @brief Logger for error severity. */
#        define PIPC_LOG_ERROR()                                                                                \
            pipc::logger::CoutWrapper() << "\033[1;31m[ERROR]\033[0m[" << pipc::short_file(__FILE__) << ", l. " \
                                        << __LINE__ << "]: "
#    else
#        define PIPC_LOG_ERROR() pipc::logger::StubLogger::Get()
#    endif

#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_WARN)
/** @brief Logger for warn severity. */
#        define PIPC_LOG_WARN()                                                                                   \
            pipc::logger::CoutWrapper() << "\033[1;93m[WARNING]\033[0m[" << pipc::short_file(__FILE__) << ", l. " \
                                        << __LINE__ << "]: "
#    else
#        define PIPC_LOG_WARN() pipc::logger::StubLogger::Get()
#    endif

#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_INFO)
/** @brief Logger for info severity. */
#        define PIPC_LOG_INFO() \
            pipc::logger::CoutWrapper() << "[INFO][" << pipc::short_file(__FILE__) << ", l. " << __LINE__ << "]: "
#    else
#        define PIPC_LOG_INFO() pipc::logger::StubLogger::Get()
#    endif

#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_DEBUG)
/** @brief Logger for debug severity. */
#        define PIPC_LOG_DEBUG() \
            pipc::logger::CoutWrapper() << "[DEBUG][" << pipc::short_file(__FILE__) << ", l. " << __LINE__ << "]: "
#    else
#        define PIPC_LOG_DEBUG() pipc::logger::StubLogger::Get()
#    endif

#    if (PIPC_MAX_LOG_LEVEL >= PIPC_LOG_LEVEL_VERBOSE)
/** @brief Logger for verbose severity. */
#        define PIPC_LOG_VERBOSE() \
            pipc::logger::CoutWrapper() << "[VERBOSE][" << pipc::short_file(__FILE__) << ", l. " << __LINE__ << "]: "
#    else
#        define PIPC_LOG_VERBOSE() pipc::logger::StubLogger::Get()
#    endif
#endif
} // namespace pipc

#endif // PIPC_LOGGER_HPP
