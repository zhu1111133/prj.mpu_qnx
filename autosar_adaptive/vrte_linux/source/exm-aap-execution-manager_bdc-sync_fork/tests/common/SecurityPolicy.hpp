//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      SecurityPolicy.hpp
/// @brief     Security Policy interface implementation based on the QNX secpol.lib (for the ExM tests)
/// @copyright Robert Bosch GmbH  2019
/// @author    Andrey Minkevich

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
    class clSecurityPolicy: public utils::ISecurityPolicy
    {
        public:
            /// @brief Constructor
            clSecurityPolicy();

            /// @brief Destructor
            virtual ~clSecurityPolicy();
            
            /// @brief Get the security policy type id by name
            /// @param guard guard for safe and secure file descriptor handling
            /// @param secpolname Name of the secpol to translate
            /// @param type_id Output parameter for the type id
            /// @return StdReturnType::OK if the translation was successful. All other values: the translation was not successful. type_id is invalid.
            virtual StdReturnType getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id);
        
        private:
            /// @brief the security policy file handler, if nullptr, no secpol file is available
            secpol_file_t* secpolFileHandler;

            /// @brief prevent copy construction
            clSecurityPolicy(const clSecurityPolicy &rhs);

            /// @brief prevent copy assignment
            clSecurityPolicy& operator=(const clSecurityPolicy&);

    };

}/* namespace utils */
}/* namespace exm */
#endif
