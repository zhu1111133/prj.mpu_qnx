//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// (c) [2020-2025] by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file ILogger.h
/// @brief This file contains the interface definition of Logger
///
/// @attention Due to testability reasons the ILogger is introduced.
/// Such code is NOT meant to be used or referred to by a user directly,
/// and is subject to CHANGE WITHOUT NOTICE.
/// Therefore DO NOT USE any implementation details outside of dev-aap-ara-log!
//==============================================================================

#ifndef BOSCH_VRTE_LOG_ILOGGER_H_
#define BOSCH_VRTE_LOG_ILOGGER_H_

#include <atomic>
#include <string>

#include "ara/log/common.h"
#include "ara/log/log_stream.h"

namespace bosch {
namespace vrte {
namespace log {

class ILogChannel;

/**
 * @ingroup logger
 * @class ILogger
 *
 * @brief Abstract base class for Logger. Is to be used exclusively for unit testing pourposes.
 */
class ILogger {
   public:
    /// @brief Constructor.
    ILogger() = default;
    
    /// @brief Destructor.
    virtual ~ILogger() = default;

    /// @brief Copy contructor.
    ILogger(ILogger const&) = default; 
    
    /// @brief Copy assignment operator.
    ILogger& operator=(ILogger const&) = default; 

    /// @brief Move contructor deleted.
    ILogger(ILogger&&) = delete;
    
    /// @brief Move assignment operator deleted.
    ILogger& operator=(ILogger&&) = delete;

    /// @brief class-specific operator new. Implemented to avoid dynamic memory allocation by using LOG internal memory
    /// pool
    /// @param size nr. of bytes to allocate
    /// @return pointer to alocated memory
    static void* operator new(size_t size, const std::nothrow_t&);

    /// @brief class-specific operator delete. Implemented to avoid dynamic memory allocation by using LOG internal
    /// memory pool
    /// @param p pointer to memory which will be freed
    static void operator delete(void* p);

    /// @brief Creates a @c LogStream object.
    /// 
    /// Returned object will accept arguments via the _insert stream operator_ "@c <<".
    /// 
    /// @note In the normal usage scenario, the object's life time of the created @c LogStream is scoped
    /// within one statement (ends with @c ; after last passed argument). If one wants to extend the
    /// @c LogStream object's life time, the object might be assigned to a named variable.
    /// @see Refer to the @c LogStream class documentation for further details.
    /// 
    /// @return  @c LogStream object of Fatal severity.
    virtual ara::log::LogStream LogFatal() const = 0;

    /// @brief Same as @c Logger::LogFatal().
    /// @return  @c LogStream object of Error severity.
    virtual ara::log::LogStream LogError() const = 0;

    /// @brief Same as @c Logger::LogFatal().
    /// @return  @c ara::log::LogStream object of Warn severity.
    virtual ara::log::LogStream LogWarn() const = 0;

    /// @brief Same as @c Logger::LogFatal().
    /// @return  @c ara::log::LogStream object of Info severity.
    virtual ara::log::LogStream LogInfo() const = 0;

    /// @brief Same as @c Logger::LogFatal().
    /// @return  @c ara::log::LogStream object of Debug severity.
    virtual ara::log::LogStream LogDebug() const = 0;

    /// @brief Same as @c Logger::LogFatal().
    /// @return  @c ara::log::LogStream object of Verbose severity.
    virtual ara::log::LogStream LogVerbose() const = 0;

    /// @brief Check current configured log reporting level.
    /// 
    /// Applications may want to check the actual configured reporting log level of certain loggers
    /// before doing log data preparation that is runtime intensive.
    /// 
    /// @param[in] logLevel  The to be checked log level.
    /// @return              True if desired log level satisfies the configured reporting level.
    virtual bool IsEnabled(ara::log::LogLevel logLevel) const = 0;

    /// @brief Return the current active backend context
    /// 
    /// @note The only current supported backend is DLT, but the direct access and implementation
    /// should be hidden from the class consumer.
    virtual void* GetContext() = 0;

    /// @brief Returns the context ID.
    /// @return  The _up to four-character_ ID
    virtual std::string GetId() const = 0;
};

} /* namespace log */
} /* namespace vrte */
} /* namespace bosch */

#endif  // BOSCH_VRTE_LOG_ILOGGER_H_
