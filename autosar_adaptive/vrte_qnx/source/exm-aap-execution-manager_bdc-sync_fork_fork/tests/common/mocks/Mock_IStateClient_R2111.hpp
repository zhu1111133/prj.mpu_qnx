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
/// @file      Mock_IStateClient_R2111.hpp
/// @brief     Mock for the IStateClient class
/// @author    Avnish Kasbi
//====================================================================================

#ifndef MOCK_ISTATECLIENT_R2111_HPP_INCLUDED
#define MOCK_ISTATECLIENT_R2111_HPP_INCLUDED

#include "ara/exec/IStateClient.hpp"
#include "gmock/gmock.h"
#include "ara/core/promise.h"

namespace exm
{

namespace testing
{

class Mock_IStateClient_R2111 : public ::ara::exec::IStateClient
{
public:
    MOCK_CONST_METHOD1(SetState, ::ara::core::Future<void>(::ara::exec::FunctionGroupState const& state));
    MOCK_CONST_METHOD0(GetInitialMachineStateTransitionResult, ::ara::core::Future<void>());
    MOCK_CONST_METHOD1(
            GetExecutionError, ::ara::core::Result<ara::exec::ExecutionErrorEvent>(const ara::exec::FunctionGroup& functionGroup), (noexcept));

    /// @brief Method to return user specific error code
    /// @param[in] ErrorCode.
    ara::core::Future<void> ReturnErrorCode(ara::exec::ExecErrc ErrorCode)
    {
        ara::core::Promise<void> promise;
        promise.SetError(ErrorCode);
        return promise.get_future();
    }
};

} // namespace testing

} // namespace exm

#endif
