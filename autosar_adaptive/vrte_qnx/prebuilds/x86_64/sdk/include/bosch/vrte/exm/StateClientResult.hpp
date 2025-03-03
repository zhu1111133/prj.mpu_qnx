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
//
/// @file      StateClientResult.hpp
/// @brief     Collection of results of a "Get State" or "Set State" request for the caller
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Bastian Baetz
//====================================================================================

#ifndef _STATECLIENTRESULT_HPP_INCLUDED
#define _STATECLIENTRESULT_HPP_INCLUDED

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace exm
{
/// @brief Collection of results of a "Get State" or "Set State" request for the caller.
enum class StateClientResult : uint32_t
{
    OK = 0,                  ///< Request successfully dispatched or completed.
    CANCELLED,               ///< The SetState request was cancelled by a newer request.
    FAILED,                  ///< SetState transition failed, e.g. due to an application failing to start.
    TIMEOUT,                 ///< A request could not be performed in the internally or externally defined time interval.
    INVALID_ARGUMENTS,       ///< One or more arguments are invalid or do not exist.
    INVALID_MESSAGE,         ///< Something failed during reception of a request message.
    INSUFFICIENT_RESOURCES,  ///< Not enough resources to execute the call.
    IN_TRANSITION,           ///< The GetState request cannot be performed as the Function Group is in transition.
    CHANNEL_ERROR,           ///< Sending the PIPC message failed.
    IN_ERROR_STATE,          ///< The Function Group is in an error state, i.e. a previous transition failed.
    INVALID_TRANSITION,      ///< The requested transition is invalid(MachineFG to Off)
    STARTING_PROCESS_FAILED, ///< The requested transition failed because one or more processes that should've start, ended in error
    ALREADY_IN_STATE         ///< The requested transition is cancelled because the Function Group is already in the required state
};
} // namespace exm
} // namespace vrte
} // namespace bosch

#endif // _STATECLIENTRESULT_HPP_INCLUDED
