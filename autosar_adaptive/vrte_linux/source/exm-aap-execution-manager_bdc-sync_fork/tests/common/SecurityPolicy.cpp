//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      SecurityPolicy.cpp
/// @brief     clSecurityPolicy class interface Implementation
/// @copyright Robert Bosch GmbH  2019
/// @author    Andrey Minkevich

#include "SecurityPolicy.hpp"
#include "utils/MutexGuard.hpp"
#include "log/Debug.hpp"

namespace exm
{
namespace utils
{

clSecurityPolicy::clSecurityPolicy():
    ISecurityPolicy()
{
}

clSecurityPolicy::~clSecurityPolicy()
{
}

StdReturnType clSecurityPolicy::getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
{
    StdReturnType ret = StdReturnType::OK;

    // It is important to always open/read/close under the guard,
    // so that the libsecpol internal file descriptor cllide with
    // exm handling of file descriptors.
    LOCK(guard, "not possible to lock", StdReturnType::FATAL_ERROR);

    //open the security policy file if available
    secpolFileHandler = secpol_open(NULL, 0);
    if( nullptr == secpolFileHandler )
    {
        DEBUG_ERROR("failed to open a policy file\n" );
        ret = StdReturnType::FATAL_ERROR;
    }
    type_id = secpol_get_type_id( secpolFileHandler, secpolname );
    if( SECPOL_INVALID_TYPE == type_id )
    {
        DEBUG_ERROR_F("failed to find policy typename: '%s'\n", secpolname );
        ret = StdReturnType::FATAL_ERROR;
    }
    
    if( nullptr != secpolFileHandler ) 
    {
        secpol_close(secpolFileHandler);
    }

    return ret;
}

}/* namespace utils */
}/* namespace exm */
