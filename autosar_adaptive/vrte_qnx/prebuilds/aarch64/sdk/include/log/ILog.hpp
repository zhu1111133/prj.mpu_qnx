//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ILog.hpp
/// @brief     Declaration/Definition of ILog
/// @author    Jyothi Kuntegowda
//====================================================================================

#ifndef ILOG_HPP_INCLUDED
#define ILOG_HPP_INCLUDED

#include "log/SeverityLevel.hpp"
#include "utils/AppInstId.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/StdReturnType.hpp"
#include "utils/String.hpp"

#include "utils/c/stdarg.hpp" //wrapper to prevent direct inclusion of libc headers

// required interfaces
#include "log/ILogStaticDataAccessor.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"

namespace exm
{
namespace log
{

using MessageString = utils::String<1408U>;

/// @brief Class for the Log Interface
class ILog
{
public:
    /// @brief destructor
    virtual ~ILog() = default;

    /// @brief Generic Logger interface function.
    /// @param[in] severity          Severity level of  error.
    /// @param[in] message           Formated message.
    virtual void Log(const Severity severity, const MessageString& message) = 0;

    /// @brief Locks the logging internal mutex
    virtual StdReturnType Lock() = 0;

    /// @brief Unlocks the logging internal mutex
    virtual StdReturnType Unlock() = 0;

    static void
    SetLogger(log::ILog& logger_, log::ILogStaticDataAccessor& istatDataAccessor_, fga::IFuncGroupUniqueIdTranslator& funcIdtranslator_);

    /// @brief clear the references inside static attributes
    static void ClearLogger();

    // rule of five
    ILog() = default;
    ILog(const ILog&) = delete;
    ILog(ILog&&) = delete;
    ILog& operator=(const ILog&) = delete;
    ILog& operator=(ILog&&) = delete;

    /// @brief Stop the ExM logging
    virtual void LogStop() = 0;

    static void SetLogLevel(const Severity severity);
};

} // namespace log
} // namespace exm

#endif // ILOG_HPP_INCLUDED
