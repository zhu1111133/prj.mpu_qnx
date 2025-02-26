//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ProcessFdInfo.cpp
/// @brief     Class implementation of ProcessFdInfo.
/// @copyright Robert Bosch GmbH  2018
/// @author    Arnaud Riess

#include "fds/ProcessFdInfo.hpp"
#include "log/Debug.hpp"
#include "utils/Types.hpp"

#include "utils/c/stdio.hpp"       //wrapper to prevent direct inclusion of libc headers

#include <unistd.h>

namespace exm
{
namespace fds
{

    ProcessFdInfo::~ProcessFdInfo()
    {
        for(auto fd : fds_to_close)
        {
            if(0 != close(fd))
            {
                // we don't care, the file descriptor was probably already closed
            }
        }
    } // Not covered: Only the deleting destructor is not covered. We don't use the heap.

    ProcessFdInfo::ProcessFdInfo():
        AppContainerElement(),      
        fds_to_close(), //PRQA S 2966 # This is part of the vector implementation: each element get initialized when they are pushed into the vector.
        number_of_env_var(0U),
        app_id(AppInstId::INVALID),
        envVarBuffer()
    {
        // empty all the strings
        for( auto &row : envVarBuffer)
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
        if(number_of_env_var >= MAX_ENV_VAR)
        {
            return StdReturnType::INSUFFICIENT_RESOURCES;
        }

        const char* const format = "%s=%d";

        if( snprintf(envVarBuffer[number_of_env_var], ENV_VAR_MAX_SIZE, format, envVarName, inherited_fd) >= static_cast<Integer>(ENV_VAR_MAX_SIZE))//PRQA S 4127 # No explicit check required on argumnts
        {                                                                                                                                           //  as operation performed with std lib fnct
            // empty the string
            envVarBuffer[number_of_env_var][0] = '\0';
            return StdReturnType::INSUFFICIENT_RESOURCES;
        }

        number_of_env_var++;

        return StdReturnType::OK;
    }

    StdReturnType ProcessFdInfo::FillEnvp(char* fdList[], uint32_t fdListMax)
    {
        DEBUG_INFO_F("FillEnvp(): fill %u elements, max is %u", number_of_env_var, fdListMax);

        if( fdListMax < (number_of_env_var+1U) )
        {
            return StdReturnType::INSUFFICIENT_RESOURCES;
        }

        for(uint32_t i=0U; i<number_of_env_var; i++)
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

    void ProcessFdInfo::GetFileAction( CloseFileAction& close_file_action )
    {
        close_file_action.fds = fds_to_close.begin();
        close_file_action.n_of_fds = fds_to_close.size();
    }

} /* namespace fds */
} /* namespace exm */
