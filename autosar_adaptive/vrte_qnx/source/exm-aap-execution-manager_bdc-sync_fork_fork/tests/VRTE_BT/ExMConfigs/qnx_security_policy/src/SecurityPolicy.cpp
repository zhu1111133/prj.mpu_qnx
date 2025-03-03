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
/// @file      SecurityPolicy.cpp
/// @brief     clSecurityPolicy_qt class interface Implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Hiroki Seki
//====================================================================================

#include "SecurityPolicy.hpp"
#include "utils/MutexGuard.hpp"
#include "log/ILog.hpp"
#include "log/Log.hpp"
#include "log/Logger.hpp"
#include "ara/core/string.h"

namespace exm
{
namespace utils
{

clSecurityPolicy_qt::clSecurityPolicy_qt() : ISecurityPolicy() {}

clSecurityPolicy_qt::~clSecurityPolicy_qt() {}

StdReturnType clSecurityPolicy_qt::getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
{
    StdReturnType ret = StdReturnType::OK;

    // It is important to always open/read/close under the guard,
    // so that the libsecpol internal file descriptor cllide with
    // exm handling of file descriptors.
    LOCK(guard, "not possible to lock", StdReturnType::FATAL_ERROR);

    // open the security policy file if available
    // secpolFileHandler = secpol_open(NULL, 0);
    secpolFileHandler = secpol_open("/opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy/secpol/secpol.bin", 0);
    if (nullptr != secpolFileHandler)
    {
        type_id = secpol_get_type_id(secpolFileHandler, secpolname);
        if (SECPOL_INVALID_TYPE == type_id)
        {
            const ara::core::String log_message = "failed to find policy typename: '" + ara::core::String(secpolname) + "'\n";
            log::Log(Severity::ERROR, log_message.c_str());
            ret = StdReturnType::FATAL_ERROR;
        }

        secpol_close(secpolFileHandler);
    }
    else
    {
        log::Log(Severity::ERROR, "failed to open a policy file");
        ret = StdReturnType::FATAL_ERROR;
    }

    return ret;
}

} /* namespace utils */
} /* namespace exm */
