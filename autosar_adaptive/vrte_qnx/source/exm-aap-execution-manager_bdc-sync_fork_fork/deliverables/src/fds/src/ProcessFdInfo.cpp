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

/// @file      ProcessFdInfo.cpp
/// @brief     Class implementation of ProcessFdInfo.
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Arnaud Riess

#include "fds/ProcessFdInfo.hpp"
#include "log/Debug.hpp"
#include "log/ILog.hpp"
#include "utils/Types.hpp"
#include "ara/core/string.h"
#include "utils/c/stdio.hpp" //wrapper to prevent direct inclusion of libc headers
#include "utils/MutexGuard.hpp"

#include <unistd.h>

namespace exm
{
namespace fds
{

ProcessFdInfo::~ProcessFdInfo()
{
    for (FileDesc fd : fds_to_close)
    {
        if (0 != close(fd))
        {
            // we don't care, the file descriptor was probably already closed
        }
    }
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

ProcessFdInfo::ProcessFdInfo()
        : AppContainerElement(),
          fds_to_close(), // PRQA S 2966 # This is part of the vector implementation: each element get initialized when they are pushed into
                          // the vector.
          number_of_env_var(0U),
          app_id(AppInstId::INVALID),
          envVarBuffer(),
          m_guard()
{
    // empty all the strings
    for (auto& row : envVarBuffer)
    {
        row[0] = '\0';
    }
}

bool ProcessFdInfo::isMatching(const AppInstId app_id_)
{
    return (app_id == app_id_);
}

void ProcessFdInfo::setAppId(const AppInstId app_id_)
{
    app_id = app_id_;
}

StdReturnType ProcessFdInfo::addEnvVar(const FileDesc inherited_fd, const char* envVarName)
{
    LOCK(m_guard, "ProcessFdInfo::addEnvVar - guard acquisition failed.", StdReturnType::GENERAL_ERROR);
    if (number_of_env_var >= MAX_ENV_VAR)
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    if (snprintf(envVarBuffer[number_of_env_var], ENV_VAR_MAX_SIZE, "%s=%d", envVarName, inherited_fd)
        >= static_cast<Integer>(ENV_VAR_MAX_SIZE)) // PRQA S 4127 # No explicit check required on argumnts
    {                                              //  as operation performed with std lib fnct
        // empty the string
        envVarBuffer[number_of_env_var][0] = '\0';
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    number_of_env_var++;

    return StdReturnType::OK;
}

StdReturnType ProcessFdInfo::FillEnvp(const char* fdList[], uint32_t fdListMax)
{
    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("FillEnvp(): fill %d elements, max is %d", number_of_env_var, fdListMax));

    DEBUG_INFO_F(log_message.AsStr());

    // coverity[autosar_cpp14_a4_7_1_violation] In the design, it is ensured that may wrap do not occur.
    if (fdListMax < (number_of_env_var + 1U))
    {
        return StdReturnType::INSUFFICIENT_RESOURCES;
    }

    for (uint32_t i = 0U; i < number_of_env_var; i++)
    {
        fdList[i] = envVarBuffer[i];
    }

    fdList[number_of_env_var] = nullptr;

    return StdReturnType::OK;
}

StdReturnType ProcessFdInfo::add_close_action(const FileDesc fd_to_close)
{
    TRY(fds_to_close.try_push_back(fd_to_close));

    return StdReturnType::OK;
}

StdReturnType ProcessFdInfo::set_number_of_env_var(uint32_t no_of_env_var)
{
    number_of_env_var = no_of_env_var;

    return StdReturnType::OK;
}

void ProcessFdInfo::GetFileAction(CloseFileAction& close_file_action)
{
    close_file_action.fds = fds_to_close.begin();
    close_file_action.n_of_fds = fds_to_close.size();
}

} /* namespace fds */
} /* namespace exm */
