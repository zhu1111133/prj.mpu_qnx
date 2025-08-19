//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef SOURCE_BOSCH_VRTE_LOGGING_SECOCLOGGER
#define SOURCE_BOSCH_VRTE_LOGGING_SECOCLOGGER

#include "ara/core/string_view.h"
#include "ara/log/logger.h"

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace logging
{

using Stream = ara::log::LogStream;
using Logger = ara::log::Logger;

/// @brief SecOC Logging Adapter
/// @details This class is a thin adaptor to ara::log::Logger to centrally adapt potential API
/// changes of the Logger class.
constexpr auto kCtxId("SecOCAppContextId");
constexpr auto kCtxDesc("context for secoc dlt logging");

class SecOCLogger
{
public:
    /// @brief Get Logger (Singleton)
    /// @brief Calls the ara::log::Logger Singleton for the given logging context
    /// @param ara::log::LogLevel    Loglevel
    /// @return             SecOCLogger reference for the given logging context
    static SecOCLogger& GetLogger(ara::log::LogLevel ctxDefLogLevel = ara::log::LogLevel::kWarn);

    /// @brief Invoke ara::log::Logger::LogFatal()
    Stream LogFatal() noexcept;

    /// @brief Invoke ara::log::Logger::LogError()
    Stream LogError() noexcept;

    /// @brief Invoke ara::log::Logger::LogWarn()
    Stream LogWarn() noexcept;

    /// @brief Invoke ara::log::Logger::LogInfo()
    Stream LogInfo() noexcept;

    /// @brief Invoke ara::log::Logger::LogDebug()
    Stream LogDebug() noexcept;

    /// @brief Invoke ara::log::Logger::LogVerbose()
    Stream LogVerbose() noexcept;

protected:
    /// @brief Constructor
    /// @param ctxId        Logging context ID (must match to logging configurations)
    /// @param ctxDescription    Logging context description
    /// @param ctxDefLogLevel    Logging context description
    SecOCLogger(const ara::core::StringView ctxId,
                const ara::core::StringView ctxDescription,
                ara::log::LogLevel ctxDefLogLevel);

    /* RULECHECKER_comment(3, 1, check_incomplete_data_member_construction, "Default constructor\
     is not provided the member initializer", false) */
    /// @brief Default Move Constructor
    SecOCLogger(SecOCLogger&&);

    /// @brief No Move Assignment
    SecOCLogger& operator=(SecOCLogger&&) = delete;
    /// @brief No Copy Constructor
    SecOCLogger(const SecOCLogger&) = delete;
    /// @brief No Copy Assignment
    SecOCLogger& operator=(const SecOCLogger&) = delete;

    /// @brief Default Destructor
    virtual ~SecOCLogger() = default;

private:
    /// @brief Logger reference for specific context
    Logger& mLogger;
};

} // namespace logging
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif /* SOURCE_BOSCH_VRTE_LOGGING_SECOCLOGGER */
