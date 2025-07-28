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

/// @file      Timeout.hpp
/// @brief     Type Definition of Timeout class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef APL_TIMEOUT_HPP_INCLUDED
#define APL_TIMEOUT_HPP_INCLUDED

#include "utils/ITimeout.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "utils/ITimeoutServer.hpp"

namespace exm
{
namespace apl
{

/// @brief Manages the utils::Timeout object of a Process.
/// It automatically skips the "starting" start/cancel of a timeout if the corresponding Process is non-reporting.
class Timeout
{
public:
    /// @brief Constructor
    Timeout();

    /// @brief Destructor
    ~Timeout() = default;

    /// @brief Initializes this class. This will allocate a new timeout object at first call.
    StdReturnType Initialize(utils::ITimeoutServer& timeoutServer);

    /// @brief Sets the reporting flag.
    void SetReportingFlag(const bool isReporting_)
    {
        is_reporting = isReporting_;
    }

    /// @brief Start teh tiemout monitoring for the atrting operation of a Process.
    StdReturnType Start_StartingTimeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);

    /// @brief Start teh tiemout monitoring for the stopping operation of a Process.
    StdReturnType Start_StoppingTimeout(uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);

    /// @brief Cancels the timeout if it was started.
    StdReturnType Cancel();

    /// @brief Called when the tiemout is expired.
    void TimeoutExpired();

    /// @brief No copy constructor / assignment operator needed.
    Timeout& operator=(const Timeout&) = delete;

    /// @brief No copy constructor / assignment operator needed.
    Timeout(const Timeout&) = delete;

    // rule of five
    Timeout(Timeout&&) = delete;
    Timeout& operator=(Timeout&&) = delete;

private:
    /// @brief Pointer to the timeout object provided by the TimeoutServer.
    utils::ITimeout* timeout;

    /// @brief Set when a timeout is started and currently not expired.
    bool timeout_active;

    /// @brief Tells to skip the starting timeout, but not the stopping timeout.
    bool is_reporting;

    /// @brief Set if the nex Cancel() operation can be skipped.
    bool skip_next_cancel;
};

} /* namespace apl */
} /* namespace exm */

#endif
