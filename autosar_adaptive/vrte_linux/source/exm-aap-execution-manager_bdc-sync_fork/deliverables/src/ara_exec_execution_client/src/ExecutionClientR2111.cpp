//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClientR2111.cpp
/// @brief     ExecutionClient Class
/// @copyright Robert Bosch GmbH  2021
/// @author    uku2kor

#include "exclt/ExecutionClientImpl.hpp"
#include "ara/exec/execution_client.h"

namespace exm
{
namespace exclt
{
/// @brief Global object for ExecutionClientImpl
ExecutionClientImpl gclient;
}
}

namespace ara
{
namespace exec
{

ExecutionClient::ExecutionClient() noexcept : IExecutionClient(), client(exm::exclt::gclient)
{
}

ExecutionClient::~ExecutionClient() noexcept
{
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

ExecutionClient::ExecutionClient(const ExecutionClient&)
    : IExecutionClient(), client(exm::exclt::gclient)
{
}

ExecutionClient& ExecutionClient::operator=(const ExecutionClient&)
{
    return *this;
}

ara::core::Result<void> ExecutionClient::ReportExecutionState(ExecutionState state) const noexcept
{
    exm::StdReturnType result = exm::StdReturnType::GENERAL_ERROR;

    if (ExecutionState::kRunning == state)
    {
        result = client.ReportExecutionState(exm::exclt::ExecutionState::kRunning);
    }

    ara::core::Result<void> retObject;

    if (result == exm::StdReturnType::OK)
    {
        retObject = ara::core::Result<void>::FromValue();
    }
    else if(result == exm::StdReturnType::INVALID_STATE)
    {
        //SWS_EM_02243
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidTransition);
        (void) ara::exec::ExecErrc::kInvalidTransition;
    }
    else if (result == exm::StdReturnType::FATAL_ERROR)
    {
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError);
        (void) ara::exec::ExecErrc::kCommunicationError;        // SWS_EM_01403
    }
    else
    {
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kGeneralError);
        (void) ara::exec::ExecErrc::kGeneralError;
    }
    
    return retObject;
}

#ifdef __cplusplus
extern "C"
{
#endif

    int8_t ara_exec_ReportExecutionStateRunning(void)
    {
        const exm::StdReturnType result = exm::exclt::gclient.ReportExecutionState(exm::exclt::ExecutionState::kRunning);

        // Check if the ReportExecutionState call returns a "kSuccess" value
        if (result != exm::StdReturnType::OK)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

#ifdef __cplusplus
}
#endif

} // namespace exec
} // Not covered: Global objects cause these uncoverable branches.
