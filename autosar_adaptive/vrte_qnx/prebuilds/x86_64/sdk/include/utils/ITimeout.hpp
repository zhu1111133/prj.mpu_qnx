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

/// @file      ITimeout.hpp
/// @brief     Timeout Interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_ITIMEOUT_HPP_INCLUDED
#define UTILS_ITIMEOUT_HPP_INCLUDED

#include "utils/ITimeoutNotificator.hpp"
#include "utils/StdReturnType.hpp"
#include <cstdint>

namespace exm
{
namespace utils
{

/// @class   ITimeout
/// @brief   Interface to Timeout functionality
class ITimeout
{
public:
    /// @brief Destructor
    virtual ~ITimeout() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Constructor
    ITimeout() = default;

    /// @brief Start a timeout
    /// @param[in]  timeoutMs              Timeout in ms
    /// @param[in]  notification_          Timout notificator
    /// @param[in]  userData_              Pointer to userdata that will be passed to the
    /// notificator if the timeout fires.
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  FATAL_ERROR     An unexpected error occurred.
    /// @retval  GENERAL_ERROR   Not possible to start this timeout object, because it is already
    /// started.
    virtual StdReturnType Start(uint32_t timeoutMs, ITimeoutNotificator& notification_, void* userData_) = 0;

    /// @brief Cancel a timeout
    /// @return  StdReturnType
    /// @retval  OK              OK
    /// @retval  FATAL_ERROR     An unexpected error occurred.
    /// @retval  GENERAL_ERROR   Not possible to cancel this timeout object, because it is already
    /// cancelled.
    virtual StdReturnType Cancel() = 0;

}; /* class ITimeout */
} /* namespace utils */
} /* namespace exm */
#endif
