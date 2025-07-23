//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateClientImpl.hpp
/// @brief     Internal header for the ARA StateClient
/// @copyright Robert Bosch GmbH 2020
/// @author    Avnish Kasbi

#ifndef STATECLIENTIMPL_LIBRBSTATECLIENTR_H
#define STATECLIENTIMPL_LIBRBSTATECLIENTR_H

#ifndef EXM_AR_VERSION_R2011
#define EXM_AR_VERSION_R2011 0
#endif

#ifndef EXM_AR_VERSION_R2111
#define EXM_AR_VERSION_R2111 0
#endif

#include "bosch/vrte/exm/StateClient.hpp"
#include "ara_exec_state_client/ErrorConversion.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "utils/Allocator.hpp"
#include "utils/FuncGroupId.hpp"
#include "ara/exec/exec_error_domain.h"

#if (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)
#include "ara/exec/execution_error_event.h"
#endif

namespace ara
{
namespace exec
{

class StateClientImpl
{
public:
    typedef ::exm::utils::LinearObjAllocator<::bosch::vrte::exm::IStateClientNotificator, ::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST, sizeof(ara::exec::StateClientNotificator)> NotificatorAllocator;

    StateClientImpl(NotificatorAllocator& allocator_, bosch::vrte::exm::IStateClient& vrteStateClient_);

    ara::core::Future<void> SetState(FunctionGroupState const& state) noexcept;

    ara::core::Future<void> GetInitialMachineStateTransitionResult() noexcept;
#if (EXM_AR_VERSION_R2111)
    ara::core::Result<ara::exec::ExecutionErrorEvent> GetExecutionError(const ara::exec::FunctionGroup &functionGroup) noexcept;
#elif (EXM_AR_VERSION_R2011)
    ara::core::Result<ara::exec::ExecutionErrorEvent> GetExecutionError(const ara::exec::FunctionGroup &functionGroup) const;
#endif
    bool scImplError = false;

private:
    NotificatorAllocator& allocator;
    bosch::vrte::exm::IStateClient& vrteStateClient;
};

} // namespace exec
} // namespace ara

#endif // STATECLIENTIMPL_LIBRBSTATECLIENT_H
