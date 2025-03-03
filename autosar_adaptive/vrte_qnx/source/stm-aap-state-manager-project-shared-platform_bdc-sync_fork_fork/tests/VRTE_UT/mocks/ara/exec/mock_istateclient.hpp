//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_UT/mocks/ara/exec/mock_istateclient.hpp
/// @brief     Mock and stub for execution state client
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ISTATECLIENT_HPP_INCLUDED
#define MOCK_ISTATECLIENT_HPP_INCLUDED

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/state_client.h"
#include "bosch/vrte/stm/mock_base.hpp"

#include <iostream>

namespace ara
{
namespace exec
{

class MockIStateClient : public IStateClient
{
public:
    MOCK_CONST_METHOD1(SetState, ara::core::Future<void>(FunctionGroupState const& state));
    MOCK_CONST_METHOD0(GetInitialMachineStateTransitionResult, ara::core::Future<void>());
    MOCK_METHOD0(GetExecutionErrorWorks, bool());
    ara::core::Result<ara::exec::ExecutionErrorEvent> GetExecutionError(FunctionGroup const& functionGroup) noexcept
    {
        if (GetExecutionErrorWorks())
        {
            auto fg = ara::exec::FunctionGroup::Create(functionGroup.GetFunctionGroupNamePath());
            ara::exec::ExecutionErrorEvent errEvent = {static_cast<ara::exec::ExecutionError>(1U),
                                                       std::move(fg).Value()};
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromValue(std::move(errEvent));
        }
        else
        {
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kGeneralError);
        }
    }

    void setConstructorParameters(std::function<void(const ara::exec::ExecutionErrorEvent&)>&& undefinedStateCallback)
    {
        m_undefinedStateCallback = std::move(undefinedStateCallback);
    }

    std::function<void(const ara::exec::ExecutionErrorEvent&)> m_undefinedStateCallback{nullptr};
};

MockIStateClient* mockStateClient = nullptr;

StateClient::StateClient(std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback) noexcept
{
    if (mockStateClient)
    {
        mockStateClient->setConstructorParameters(std::move(undefinedStateCallback));
    }
}

StateClient::~StateClient() noexcept {}

core::Future<void> StateClient::SetState(FunctionGroupState const& state) const noexcept
{
    if (mockStateClient)
    {
        return mockStateClient->SetState(state);
    }
    else
    {
        std::cerr << "mockStateClient is null" << std::endl;
        return core::Future<void>();
    }
}

core::Future<void> StateClient::GetInitialMachineStateTransitionResult() const noexcept
{
    if (mockStateClient)
    {
        return mockStateClient->GetInitialMachineStateTransitionResult();
    }
    else
    {
        std::cerr << "mockStateClient is null" << std::endl;
        return core::Future<void>();
    }
}

core::Result<ExecutionErrorEvent> StateClient::GetExecutionError(FunctionGroup const& functionGroup) noexcept
{
    if (!mockStateClient)
    {
        // Since we cannot construct an object to be returned in this case,
        // we can only print an error and accept the undefined behaviour following.
        std::cerr << "mockStateClient is null" << std::endl;
    }

    return mockStateClient->GetExecutionError(functionGroup);
}

CREATE_MOCK_INSTANCE(MockIStateClient, mockStateClient);

}  // namespace exec
}  // namespace ara

#endif  // MOCK_ISTATECLIENT_HPP_INCLUDED
