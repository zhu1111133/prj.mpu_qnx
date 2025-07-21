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

/// @file      InstanceState.hpp
/// @brief     Definitions of Instance States
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#ifndef _INSTANCE_STATE_HPP_INCLUDED
#define _INSTANCE_STATE_HPP_INCLUDED

namespace exm
{
namespace ldr
{
/// @brief Instance state
enum class InstanceState : uint8_t
{
    EMPTY = 0,          ///< @brief default state of an instance
    INSTALLING,         ///< @brief instance is getting registered with ExM
    INSTALLED,          ///< @brief instance is registered and ready to be started
    PREVIOUSLY_REMOVED, ///< @brief instance was previously uninstalled
    ERROR               ///< @brief An error has occurred
};

/// @brief Possible errors causing an application ERROR state
enum class ErrorCodeInstance : uint8_t
{
    ERROR_NONE = 0,
    ERROR_APP_NOT_AVAILABLE, ///< @brief The application is not available
    ERROR_INSTALLED,         ///< @brief Error when installing
    ERROR_EXIT_FAILURE, ///< @brief The application was exited with a value different than 0 or by another signal than SIGTERM. The 'data'
                        ///< member of the ErrorContext class points to the 'status' returned by waitpid().
    ERROR_REPORTING_EXIT_SET_USER, ///< @brief Error while setting user
    ERROR_NO_DB_ALLOC,             ///< @brief Instance not allocated inside Database array
};
} // namespace ldr
} /* namespace exm */

#endif
