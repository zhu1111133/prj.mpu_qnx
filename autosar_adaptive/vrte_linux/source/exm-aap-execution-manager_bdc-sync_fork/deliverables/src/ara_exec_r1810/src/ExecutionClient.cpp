//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      ExecutionClient.cpp
/// @brief     ExecutionClient Class
/// @copyright Robert Bosch GmbH  2018
/// @author    Jyothi Kuntegowda

#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"

namespace exm
{
namespace exclt
{
/// @brief Global object for ExecutionClientImpl
ExecutionClientImpl gimpl;
}
}

namespace ara
{
namespace exec
{

ExecutionClient::ExecutionClient() noexcept : IExecutionClient(), impl(exm::exclt::gimpl)
{
}

ExecutionClient::ExecutionClient(const ExecutionClient&)
    : IExecutionClient(), impl(exm::exclt::gimpl)
{
}

ExecutionClient& ExecutionClient::operator=(const ExecutionClient&)
{
    //nothing to do as ExecutionClientImpl object would be already assigned the correct intended value
    return *this;
}

ExecutionClient::~ExecutionClient() noexcept
{
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

ExecutionReturnType ExecutionClient::ReportExecutionState(const ExecutionState state) const noexcept
{   
    ExecutionReturnType ret_val = ExecutionReturnType::kGeneralError;
    switch (state)
    {
    case ExecutionState::kRunning :

        if (exm::StdReturnType::OK == impl.ReportExecutionState(exm::exclt::ExecutionState::kRunning))
        {
            ret_val = ExecutionReturnType::kSuccess;
        }
        else
        {
            ret_val = ExecutionReturnType::kGeneralError;
        }
        break;

    case ExecutionState::kTerminating :

        if (exm::StdReturnType::OK == impl.ReportExecutionState(exm::exclt::ExecutionState::kTerminating))
        {
            ret_val = ExecutionReturnType::kSuccess;
        }
        else
        {
            ret_val = ExecutionReturnType::kGeneralError;
        }
        break;            

    default:
        // ret_val already set with ExecutionReturnType::kGeneralError;
        break;
    }
    
    return ret_val;
}

#ifdef __cplusplus
extern "C"
{
#endif

    int8_t ara_exec_ReportExecutionStateRunning(void) //PRQA S 2502 # This is declared so that it is callable from c or c++".
    {
        const exm::StdReturnType result = exm::exclt::gimpl.ReportExecutionState(exm::exclt::ExecutionState::kRunning);

        // Check if the ReportExecutionState call returns a "kSuccess" value
        if (result == exm::StdReturnType::GENERAL_ERROR)
        {
            return -1;
        }
        else
        {
            return 0;
        }
    }

    int8_t ara_exec_ReportExecutionStateTerminating(void) //PRQA S 2502 # This is declared so that it is callable from c or c++.
    {
        const exm::StdReturnType result = exm::exclt::gimpl.ReportExecutionState(exm::exclt::ExecutionState::kTerminating);

        // Check if the ReportExecutionState call returns a "kSuccess" value
        if (result == exm::StdReturnType::GENERAL_ERROR)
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
