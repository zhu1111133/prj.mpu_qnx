//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateClientR1911.cpp
/// @brief     The stateClient_r1911 implementation
/// @copyright Robert Bosch GmbH  2018
/// @author    Anjana Devi Narayanan

#include "ara/core/promise.h"
#include "ara/exec/state_client.h"

#include "bosch/vrte/exm/StateClient.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "ara_exec_state_client/ErrorConversion.hpp"
#include "ara_exec_state_client/StateClientImpl.hpp"

#include "cfgldr/EcuCfgUtils.hpp"
#include "cfgldr/FuncGroupChecker.hpp"

#include "utils/Allocator.hpp"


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

StateClient::StateClient() noexcept
{
}

StateClient::~StateClient() noexcept
{
}

core::Future<void> StateClient::SetState(FunctionGroupState const& state) const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    return stateClient.SetState(state);
}

core::Future<void> StateClient::GetInitialMachineStateTransitionResult() const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    return stateClient.GetInitialMachineStateTransitionResult();
}

} // namespace exec
} // namespace ara
