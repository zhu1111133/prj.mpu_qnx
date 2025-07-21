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

/// @file      ISecurityPolicy.hpp
/// @brief     Security Policy interface, class definition
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#ifndef UTILS_ISECURITYPOLICY_HPP_INCLUDED
#define UTILS_ISECURITYPOLICY_HPP_INCLUDED

#include "utils/IMutex.hpp"
#include "utils/StdReturnType.hpp"

namespace exm
{
namespace utils
{

/// @brief Security Policy interface
class ISecurityPolicy
{
public:
    /// @brief destructor
    virtual ~ISecurityPolicy() = default; // Not covered: Deleting destructors of pure virtual base classes can not be called.

    /// @brief Get the security policy type id by name
    /// @param fd_guard guard for safe and secure file descriptor handling
    /// @param secpolname Name of the secpol to translate
    /// @param type_id Output parameter for the type id
    /// @return StdReturnType::OK if the translation was successful. All other values: the
    /// translation was not successful. type_id is invalid.
    virtual StdReturnType getQNXSecpol(utils::IMutex& fd_guard, const char* secpolname, uint32_t& type_id) = 0;
};

} /* namespace utils */
} /* namespace exm */
#endif
