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

/// @file      ExecutionClientR2111.cpp
/// @brief     ExecutionClient Class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    uku2kor

#include "exclt/ExecutionClientImpl.hpp"
#include "ara/exec/execution_client.h"

namespace exm
{
namespace exclt
{
/* RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
/// @brief Global object for ExecutionClientImpl
ExecutionClientImpl gclient;
} // namespace exclt
} // namespace exm

namespace ara
{
namespace exec
{

ExecutionClient::ExecutionClient() noexcept : IExecutionClient(), client(exm::exclt::gclient) {}

ExecutionClient::ExecutionClient(const ExecutionClient&) : IExecutionClient(), client(exm::exclt::gclient) {}

ara::core::Result<void> ExecutionClient::ReportExecutionState(ExecutionState state) const noexcept
{
    exm::StdReturnType result = exm::StdReturnType::GENERAL_ERROR;

    if (ExecutionState::kRunning == state)
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
        result = client.ReportExecutionState(exm::exclt::ExecutionState::kRunning);
    }

    ara::core::Result<void> retObject;

    if (result == exm::StdReturnType::OK)
    {
        retObject = ara::core::Result<void>::FromValue();
    }
    else if (result == exm::StdReturnType::INVALID_STATE)
    {
        // SWS_EM_02243
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kInvalidTransition);
        (void)ara::exec::ExecErrc::kInvalidTransition;
    }
    else if (result == exm::StdReturnType::FATAL_ERROR)
    {
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError);
        (void)ara::exec::ExecErrc::kCommunicationError; // SWS_EM_01403
    }
    else
    {
        retObject = ara::core::Result<void>::FromError(ara::exec::ExecErrc::kGeneralError);
        (void)ara::exec::ExecErrc::kGeneralError;
    }

    return retObject;
}

#ifdef __cplusplus
extern "C"
{
#endif

    int8_t ara_exec_ReportExecutionStateRunning(void)
    {
        // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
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
} // namespace ara
