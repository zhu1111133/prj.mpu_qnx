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

/// @file      ITimeoutNotificator.hpp
/// @brief     Timeout Notification Interface
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef UTILS_ITIMEOUTNOTIFICATOR_HPP_INCLUDED
#define UTILS_ITIMEOUTNOTIFICATOR_HPP_INCLUDED

namespace exm
{
namespace utils
{

/// @class   ITimeoutNotificator
/// @brief   Interface to Timeout Notificator
class ITimeoutNotificator
{
public:
    /// @brief Destructor
    virtual ~ITimeoutNotificator() = default; // Not covered: Deleting destructors of pure virtual base
                                              // classes can not be called.

    // @broef Constructor
    ITimeoutNotificator() = default;

    /// @brief TimeoutNotification
    /// @param[in]  userData      Pointer to user data
    /// @return  void
    virtual void TimeoutNotification(void* userData) = 0;

}; /* class ITimeoutNotificator */
} /* namespace utils */
} /* namespace exm */
#endif
