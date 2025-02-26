//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      Timeout.hpp
/// @brief     Type Definition of Timeout class
/// @copyright Robert Bosch GmbH  2018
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
    ~Timeout();

    /// @brief Initializes this class. This will allocate a new timeout object at first call.
    StdReturnType Initialize(utils::ITimeoutServer& timeoutServer);

    /// @brief Sets the reporting flag.
    void SetReportingFlag(const bool isReporting_) { is_reporting = isReporting_; }

    /// @brief Start teh tiemout monitoring for the atrting operation of a Process.
    StdReturnType Start_StartingTimeout(
        uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);

    /// @brief Start teh tiemout monitoring for the stopping operation of a Process.
    StdReturnType Start_StoppingTimeout(
        uint32_t time_ms, utils::ITimeoutNotificator& timeout_notificator, void* data);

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
