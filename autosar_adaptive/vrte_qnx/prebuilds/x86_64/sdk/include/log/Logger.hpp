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
/// @file      AraLog.hpp
/// @brief     Declaration/Definition of ARALog
/// @author    Jyothi Kuntegowda
//====================================================================================
#ifndef LOGGER_HPP_INCLUDED
#define LOGGER_HPP_INCLUDED

#include "log/ILog.hpp"
#include "utils/Mutex.hpp"

namespace ara
{
namespace log
{
class Logger;
}
} // namespace ara

namespace exm
{
namespace log
{

/// @brief Class for the Ara logging
class Logger : public ILog
{
public:
    /// @brief Destructor.
    ~Logger() override = default;

    /// @brief prevent copy construction
    Logger(const Logger& other) = delete;

    /// @brief prevent copy assignment
    Logger& operator=(const Logger& other) = delete;

    /// @brief Constructor.
    /// @param[in] istatDataAccessor interface to MFE
    /// @param[in] translator_  interface to function group accessor
    Logger() noexcept;

    /// @brief Stop the ExM logging
    void LogStop() override;

    void Log(const Severity severity, const MessageString& message)
            override; // PRQA S 2502 #the declaration in Debug.hpp and here are slightly different as the number of args is different

    /// @brief Locks the logging internal mutex
    StdReturnType Lock() override;

    /// @brief Unlocks the logging internal mutex
    StdReturnType Unlock() override;

private:
    ara::log::Logger* aralogger = nullptr;
    utils::Mutex m_guard;
    bool logStopFlg{false};
};

} // namespace log
} // namespace exm

#endif // ARALOG_HPP_INCLUDED
