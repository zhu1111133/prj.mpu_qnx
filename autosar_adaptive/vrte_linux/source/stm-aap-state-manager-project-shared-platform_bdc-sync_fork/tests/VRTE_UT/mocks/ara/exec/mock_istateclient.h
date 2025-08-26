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
/// @file      tests/VRTE_UT/mocks/ara/exec/mock_istateclient.h
/// @brief     Mock and stub for execution state client
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef MOCK_ISTATECLIENT_H_INCLUDED
#define MOCK_ISTATECLIENT_H_INCLUDED

#include "ara/exec/IStateClient.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/state_client.h"
#include "gmock/gmock.h"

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
            ara::exec::ExecutionError      executionError(0U);
            ara::exec::ExecutionErrorEvent executionErrorEvent(executionError, functionGroup.short_name);
            return executionErrorEvent;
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

// ---------------------------------------------
// ara::exec::FunctionGroup related definitions
// ---------------------------------------------
FunctionGroup::FunctionGroup(FunctionGroup&& other) noexcept
{
    short_name = other.short_name;
    other.short_name.clear();
}

FunctionGroup::FunctionGroup(ara::core::String shortName)
    : short_name(shortName)
{
}

FunctionGroup& FunctionGroup::operator=(FunctionGroup&& other) noexcept
{
    if (this != &other)
    {
        short_name = other.short_name;
        other.short_name.clear();
    }

    return *this;
}

bool FunctionGroup::operator==(FunctionGroup const& other) const noexcept
{
    return (short_name == other.short_name);
}

FunctionGroup::~FunctionGroup() noexcept {}

bool FunctionGroup::operator!=(FunctionGroup const& other) const noexcept
{
    return !(*this == other);
}

static bool PreconstructErrMock = false;

core::Result<FunctionGroup> FunctionGroup::Create(ara::core::StringView metaModelIdentifier) noexcept
{
    if (PreconstructErrMock)
    {
        return core::Result<FunctionGroup>::FromError(ara::exec::ExecErrc::kGeneralError);
    }
    ara::core::String ara_string(metaModelIdentifier);
    return core::Result<FunctionGroup>::FromValue(std::move(FunctionGroup(ara_string)));
}

// ---------------------------------------------
// ara::exec::FunctionGroup related definitions
// ---------------------------------------------
FunctionGroupState::FunctionGroupState(ara::core::String short_name_fg, ara::core::String short_name_state)
    : short_name_fg(short_name_fg)
    , short_name_state(short_name_state)
{
}

FunctionGroupState::FunctionGroupState(FunctionGroupState&& other) noexcept
    : short_name_fg(other.short_name_fg)
    , short_name_state(other.short_name_state)
{
    other.short_name_fg.clear();
    other.short_name_state.clear();
}

FunctionGroupState& FunctionGroupState::operator=(FunctionGroupState&& other) noexcept
{
    if (this != &other)
    {
        short_name_fg    = other.short_name_fg;
        short_name_state = other.short_name_state;
        other.short_name_fg.clear();
        other.short_name_state.clear();
    }

    return *this;
}

bool FunctionGroupState::operator==(const FunctionGroupState& other) const noexcept
{
    return (short_name_state == other.short_name_state);
}

FunctionGroupState::~FunctionGroupState() noexcept {}

bool FunctionGroupState::operator!=(const FunctionGroupState& other) const noexcept
{
    return !(*this == other);
}

static std::string FunctionGroupStatePreconstructTokenErrMock{};

core::Result<FunctionGroupState> FunctionGroupState::Create(const FunctionGroup&  functionGroup,
                                                            ara::core::StringView metaModelIdentifier) noexcept
{
    static_cast<void>(functionGroup);
    if ((FunctionGroupStatePreconstructTokenErrMock == metaModelIdentifier) || (metaModelIdentifier == "ErrorState"))
    {
        return core::Result<FunctionGroupState>::FromError(ara::exec::ExecErrc::kGeneralError);
    }
    FunctionGroupState functionGroupState{functionGroup.short_name, ara::core::String(metaModelIdentifier)};
    return core::Result<FunctionGroupState>::FromValue(std::move(functionGroupState));
}

}  // namespace exec
}  // namespace ara

#endif  // MOCK_ISTATECLIENT_H_INCLUDED
