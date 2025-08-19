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
/// @brief     clSecurityPolicy_qt_dummy class interface Implementation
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

clSecurityPolicy_qt_dummy::clSecurityPolicy_qt_dummy() : ISecurityPolicy() {}

clSecurityPolicy_qt_dummy::~clSecurityPolicy_qt_dummy() {}

StdReturnType clSecurityPolicy_qt_dummy::getQNXSecpol(utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
{
    log::Log(Severity::INFO, "getQNXSecpol is dummy");

    (void)secpolname;

    StdReturnType ret = StdReturnType::OK;

    // It is important to always open/read/close under the guard,
    // so that the libsecpol internal file descriptor cllide with
    // exm handling of file descriptors.
    LOCK(guard, "not possible to lock", StdReturnType::FATAL_ERROR);

    secpolFileHandler = secpol_open("/opt/vrte/exm-aap-execution-manager/lib/qnx_security_policy_dummy/secpol/secpol.bin", 0);
    if (nullptr != secpolFileHandler)
    {
        // Returns the id of "SecPolB_t" instead of the entered secpolname
        type_id = secpol_get_type_id(secpolFileHandler, "SecPolB_t");
        if (SECPOL_INVALID_TYPE == type_id)
        {
            const ara::core::String log_message = "failed to find policy typename: 'SecPolB_t'\n";
            log::Log(Severity::ERROR, log_message.c_str());
            ret = StdReturnType::FATAL_ERROR;
        }

        secpol_close(secpolFileHandler);
    }

    return ret;
}

} /* namespace utils */
} /* namespace exm */
