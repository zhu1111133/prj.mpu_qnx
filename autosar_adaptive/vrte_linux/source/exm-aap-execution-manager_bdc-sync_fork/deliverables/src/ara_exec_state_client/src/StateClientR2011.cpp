//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateClientR2011.cpp
/// @brief     The stateClient_r2011 implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Avnish kasbi

#include "ara/core/promise.h"
#include "ara/exec/state_client.h"

#include "bosch/vrte/exm/StateClient.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "ara_exec_state_client/ErrorConversion.hpp"
#include "ara_exec_state_client/StateClientImpl.hpp"

#include "cfgldr/EcuCfgUtils.hpp"
#include "cfgldr/FuncGroupChecker.hpp"

#include "utils/Allocator.hpp"
#include "log/Logger.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara/exec/state_client.h"

namespace ara
{
namespace exec
{

/// @brief Allocator object for notificators
::exm::utils::LinearObjAllocator<::bosch::vrte::exm::IStateClientNotificator, ::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST, sizeof(ara::exec::StateClientNotificator)> NotificatorAllocator;

static StateClientImpl::NotificatorAllocator Allocator;

// ---------------------------------------------
// ara::exec::StateClient related definitions
// ---------------------------------------------
StateClient::StateClient(std::function<void(ara::exec::FunctionGroup &)> undefinedStateCallback) noexcept : _undefinedStateCallback(undefinedStateCallback)
{
}

StateClient::~StateClient() noexcept
{   
}

core::Future<void> StateClient::SetState(FunctionGroupState const& state) const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    auto futureSetState = stateClient.SetState(state);

    return futureSetState;

}

core::Future<void> StateClient::GetInitialMachineStateTransitionResult() const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    return stateClient.GetInitialMachineStateTransitionResult();
}

core::Result<ara::exec::ExecutionErrorEvent> StateClient::GetExecutionError(const ara::exec::FunctionGroup &functionGroup) const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    return stateClient.GetExecutionError(functionGroup);
}

void StateClient::callBackCapture(FunctionGroupState const& state) const noexcept
{
    auto retVal = FunctionGroup::Preconstruct(state.token.short_name_fg);
    FunctionGroup::CtorToken tokenVal = retVal.Value();
    FunctionGroup obj(std::move(tokenVal));
    _undefinedStateCallback(obj);
    
}

} // namespace exec
} // namespace ara
