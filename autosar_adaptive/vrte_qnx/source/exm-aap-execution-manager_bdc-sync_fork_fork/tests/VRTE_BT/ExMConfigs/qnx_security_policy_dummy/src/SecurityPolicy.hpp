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
///
/// @file      SecurityPolicy.hpp
/// @brief     Security Policy interface implementation based on the QNX secpol.lib (for the ExM tests)
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroki Seki
//====================================================================================

#ifndef _SECURITYPOLICY_HPP_INCLUDED
#define _SECURITYPOLICY_HPP_INCLUDED

#ifndef __QNX__
#error "Wrong compiler system selected"
#endif

#include <secpol/secpol.h>

#include "utils/StdReturnType.hpp"
#include "utils/ISecurityPolicy.hpp"

namespace exm
{
namespace utils
{

/// @brief Security Policy interface realisation
class clSecurityPolicy_qt_dummy : public utils::ISecurityPolicy
{
public:
    /// @brief Constructor
    clSecurityPolicy_qt_dummy();

    /// @brief Destructor
    virtual ~clSecurityPolicy_qt_dummy();

    /// @brief Get the security policy type id by name
    /// @param guard guard for safe and secure file descriptor handling
    /// @param secpolname Name of the secpol to translate
    /// @param type_id Output parameter for the type id
    /// @return StdReturnType::OK if the translation was successful. All other values: the translation was not successful. type_id is
    /// invalid.
    virtual StdReturnType getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id);

private:
    /// @brief the security policy file handler, if nullptr, no secpol file is available
    secpol_file_t* secpolFileHandler;

    /// @brief prevent copy construction
    clSecurityPolicy_qt_dummy(const clSecurityPolicy_qt_dummy& rhs);

    /// @brief prevent copy assignment
    clSecurityPolicy_qt_dummy& operator=(const clSecurityPolicy_qt_dummy&);
};

} /* namespace utils */
} /* namespace exm */
#endif
