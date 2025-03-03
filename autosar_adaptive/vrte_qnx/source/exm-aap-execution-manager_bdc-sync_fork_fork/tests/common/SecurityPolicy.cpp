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

/// @file      SecurityPolicy.cpp
/// @brief     clSecurityPolicy class interface Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Andrey Minkevich

#include "SecurityPolicy.hpp"
#include "utils/MutexGuard.hpp"
#include "log/Debug.hpp"
#include "ara/core/string.h"

namespace exm
{
namespace utils
{

clSecurityPolicy::clSecurityPolicy() : ISecurityPolicy() {}

clSecurityPolicy::~clSecurityPolicy() {}

StdReturnType clSecurityPolicy::getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
{
    StdReturnType ret = StdReturnType::OK;

    // It is important to always open/read/close under the guard,
    // so that the libsecpol internal file descriptor cllide with
    // exm handling of file descriptors.
    LOCK(guard, "not possible to lock", StdReturnType::FATAL_ERROR);

    // open the security policy file if available
    secpolFileHandler = secpol_open(NULL, 0);
    if (nullptr == secpolFileHandler)
    {
        DEBUG_ERROR("failed to open a policy file\n");
        ret = StdReturnType::FATAL_ERROR;
    }
    type_id = secpol_get_type_id(secpolFileHandler, secpolname);
    if (SECPOL_INVALID_TYPE == type_id)
    {
        const ara::core::String log_message = "failed to find policy typename: '" + ara::core::String(secpolname) + "'\n";
        DEBUG_ERROR_F(log_message.c_str());
        ret = StdReturnType::FATAL_ERROR;
    }

    if (nullptr != secpolFileHandler)
    {
        secpol_close(secpolFileHandler);
    }

    return ret;
}

} /* namespace utils */
} /* namespace exm */
