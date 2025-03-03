//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClientImpl.cpp
/// @brief     ExecutionClientImplementation Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda

#include "exclt/ExecutionClientImpl.hpp"
#include "utils/c/stdio.hpp"  //wrapper to prevent direct inclusion of libc headers
#include "utils/c/stdlib.hpp" //wrapper to prevent direct inclusion of libc headers
#include <unistd.h>
#include <poll.h>

namespace exm
{
namespace exclt
{
ExecutionClientImpl::~ExecutionClientImpl()
{
}

ExecutionClientImpl::ExecutionClientImpl()
    : fd(-1), fdr(-1)
{
    const char* const ExecutionClientEnv = getenv(::exm::utils::EXE_CLIENT_ENV_VAR);
    const char* const ExecutionClientREnv = getenv(::exm::utils::EXE_CLIENT_R_ENV_VAR);

    if (nullptr != ExecutionClientEnv)
    {
        const char* const format = "%d";
        if (sscanf(ExecutionClientEnv, format, &fd) != 1)
        {
            fd = -1;
        }
    }

    if (nullptr != ExecutionClientREnv)
    {
        const char* const format = "%d";
        if (sscanf(ExecutionClientREnv, format, &fdr) != 1)
        {
            fdr = -1;
        }
    }
}

StdReturnType ExecutionClientImpl::ReportExecutionState(const exm::exclt::ExecutionState state) const
{
    // If no of opened file descriptors is less than 3 means process is non reporting
    //    - 0, 1 and 2 for stdin, stderr, stdout
    //    - one fdesc for the execution client state reporting
    if ((fd < 0) || (fdr < 0))
    {  
        /*Fatal error is returned for non reporting processes*/
        /// @traceid{SWS_EM_01403}
        /// @uptrace{RS_EM_00103}
        return StdReturnType::FATAL_ERROR;
    }
    else
    {
       /* write 1 byte of state information to pipe */
        const size_t bytes_requested = sizeof(state);
        const ssize_t bytes_written = write(fd, &state, bytes_requested);

        if (bytes_written != static_cast<ssize_t>(bytes_requested))
        {
            return StdReturnType::GENERAL_ERROR;
        }

        const size_t requestedMessageSize = sizeof(StdReturnType);
        StdReturnType response = StdReturnType::GENERAL_ERROR;
    
        struct pollfd pollingEvent = {};
        pollingEvent.fd = fdr;
        /* RULECHECKER_comment(1, 1, check_bitop_type, "This is standard library macro and don't have a unsigned at the API level.", true); */
        pollingEvent.events = POLLIN;
        pollingEvent.revents = 0;

        int status = poll(&pollingEvent, 1, 1000 * 10); // 10 seconds
        int readBytes = 0;
        if (status > 0) {
            /* RULECHECKER_comment(1, 1, check_bitop_type, "These are standard library macros and don't have a unsigned at the API level.", true); */
            if (pollingEvent.revents & POLLIN) {
                 readBytes = read(fdr, &response, requestedMessageSize);
            }
        }

        if(readBytes != requestedMessageSize){
            return StdReturnType::INVALID_STATE; //SWS_EM_02243
        }

        //close fdr file descriptor, so that it no longer refers to the file
        int res = close(fdr); //SWS_EM_02243

        if(res != 0)
        {
            return StdReturnType::GENERAL_ERROR;
        }

        return response;
        // return StdReturnType::OK;
    }

    return StdReturnType::OK;
}

} /* namespace exclt */
} // namespace exm