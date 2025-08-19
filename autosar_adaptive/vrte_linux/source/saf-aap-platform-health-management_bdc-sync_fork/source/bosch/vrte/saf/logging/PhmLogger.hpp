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

#ifndef PHMLOGGER_HPP_INCLUDED
#define PHMLOGGER_HPP_INCLUDED

#include "ara/core/string_view.h"
#include "ara/log/logger.h"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace logging
{

using Stream = ara::log::LogStream;
using Logger = ara::log::Logger;

/// @brief Phm Logging Adapter
/// @details This class is a thin adaptor to ara::log::Logger to centrally adapt potential API changes of the Logger
/// class.
class PhmLogger
{
public:
    /// @brief Context Enum
    /// @details Defines a list of PHM logging context to choose from
    enum class EContext : uint8_t
    {
        factory = 0,
        supervision = 1,
        recovery = 2,
        watchdog = 3

    };

    /// @brief Get Logger (Singleton)
    /// @brief Calls the ara::log::Logger Singleton for the given logging context
    /// @param f_context    Logging context
    /// @return             PhmLogger reference for the given logging context
    static PhmLogger& getLogger(const EContext f_context) noexcept(true);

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
    /// @param f_context        Logging context ID (must match to logging configurations)
    /// @param f_description    Logging context description
    PhmLogger(ara::core::StringView f_context, ara::core::StringView f_description) noexcept(true);

    /* RULECHECKER_comment(0, 5, check_incomplete_data_member_construction, "Default constructor is not provided\
       the member initializer", false) */
    /// @brief Default Move Constructor
    PhmLogger(PhmLogger&&) = default;

    /// @brief No Move Assignment
    PhmLogger& operator=(PhmLogger&&) = delete;
    /// @brief No Copy Constructor
    PhmLogger(const PhmLogger&) = delete;
    /// @brief No Copy Assignment
    PhmLogger& operator=(const PhmLogger&) = delete;

    /// @brief Default Destructor
    virtual ~PhmLogger() = default;

private:
    /// @brief Logger reference for specific context
    Logger& logger_r;
};

}  // namespace logging
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
