//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file      StateClientImpl.cpp
/// @brief     Internal implementation for the r2011 StatClient
/// @copyright Robert Bosch GmbH 2020
/// @author    Avnish Kasbi

#include "ara_exec_state_client/StateClientImpl.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "mfe/FuncGroupDefinition.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/FuncGroupId.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "cfgldr/ProcessConfig.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "log/Logger.hpp"
#include "utils/Expectations.hpp"
#include "utils/Types.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"

namespace ara
{
namespace exec
{

    StateClientImpl::StateClientImpl(NotificatorAllocator& allocator_, bosch::vrte::exm::IStateClient& vrteStateClient_)
        : allocator(allocator_), vrteStateClient(vrteStateClient_) { }

    ara::core::Future<void> StateClientImpl::SetState(FunctionGroupState const& state) noexcept
    {
        // Allocate a notificator for MachineState and bind ownership to itself
        auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
        if (allocNotificator.assertion() == exm::StdReturnType::OK)
        {
            auto notificator = allocNotificator.get();
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            auto& promise = notificator->promise;
            ara::core::Future<void> future = notificator->promise.get_future();

            // Initiate the request and check for errors
#if (EXM_AR_VERSION_R1911) || (EXM_AR_VERSION_R2011)
            const auto rv = vrteStateClient.SetState(state.token.short_name_fg.c_str(), state.token.short_name_state.c_str(), *notificator);
#elif (EXM_AR_VERSION_R2111)
            const auto rv = vrteStateClient.SetState(state.short_name_fg.c_str(), state.short_name_state.c_str(), *notificator);
#endif
            (void)notificator->buffer[0U];

            auto errc = ara::exec::ExecErrc::kFailed;
            if (StateClientResultToExecErrc(rv, errc))
            {
                scImplError = true;
                promise.SetError(errc);
                notificator->deallocate();
            }

            return future;
        }
        // If the allocation was not succesful, create a local promise and set it to an error
        else
        {
            scImplError = true;
            ara::core::Promise<void> promise;
            promise.SetError(ara::exec::ExecErrc::kGeneralError);

            return (promise.get_future());
        }
    }

    ara::core::Future<void> StateClientImpl::GetInitialMachineStateTransitionResult() noexcept
    {
        // Allocate a notificator for MachineState and bind ownership to itself
        auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
        if (allocNotificator.assertion() == exm::StdReturnType::OK)
        {
            auto notificator = allocNotificator.get();
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            auto& promise = notificator->promise;
            ara::core::Future<void> future = notificator->promise.get_future();

            // Initiate the request and check for errors
            uint32_t timeout = exm::fgclt::config::defaultGetStateTimeoutMs;
            const auto rv = vrteStateClient.GetState(exm::FuncGroup::MachineFG, &notificator->buffer[0U], sizeof(notificator->buffer), *notificator, timeout);
            (void)notificator->buffer[0U];

            auto errc = ara::exec::ExecErrc::kFailed;
            if (GetInitialMachineStateResultToExecErrc(rv, errc))
            {
                promise.SetError(errc);
                notificator->deallocate();
            }

            return future;
        }
        // If the allocation was not succesful, create a local promise and set it to an error
        else
        {
            ara::core::Promise<void> promise;
            promise.SetError(ara::exec::ExecErrc::kGeneralError);

            return (promise.get_future());
        }
    }
    
#if (EXM_AR_VERSION_R2011) || (EXM_AR_VERSION_R2111)

#if (EXM_AR_VERSION_R2011)
    core::Result<ara::exec::ExecutionErrorEvent> StateClientImpl::GetExecutionError(const ara::exec::FunctionGroup &functionGroup) const
#elif (EXM_AR_VERSION_R2111)
    core::Result<ara::exec::ExecutionErrorEvent> StateClientImpl::GetExecutionError(const ara::exec::FunctionGroup &functionGroup) noexcept
#endif
    {          
        // Allocate a notificator for MachineState and bind ownership to itself
        auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
        if (allocNotificator.assertion() == exm::StdReturnType::OK)
        {
            auto notificator = allocNotificator.get();
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            ara::core::Future<void> future = notificator->promise.get_future();

            // Initiate the request and check for errors
#if (EXM_AR_VERSION_R2011)
            const auto rv = vrteStateClient.GetExecutionError(functionGroup.token.short_name.c_str(), &notificator->buffer[0U], sizeof(notificator->buffer), *notificator);
#elif (EXM_AR_VERSION_R2111)
            const auto rv = vrteStateClient.GetExecutionError(functionGroup.short_name.c_str(), &notificator->buffer[0U], sizeof(notificator->buffer), *notificator);
#endif
            if(rv != bosch::vrte::exm::StateClientResult::OK)
            {
                return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
            }

            // wait for buffer to get updated
            //  improve return value handling.
            static_cast<void>(sleep(1));
            exm::Integer errc = atoi(notificator->buffer);
            
            if(errc > 0)
            {
#if (EXM_AR_VERSION_R2011)                
                ara::exec::ExecutionErrorEvent ErrEvent(errc, functionGroup.token);
#elif (EXM_AR_VERSION_R2111)          
                ara::exec::ExecutionErrorEvent ErrEvent(errc, functionGroup.short_name);
#endif
                return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromValue(std::move(ErrEvent));

            }
            
            //Function group failure not reported
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
        }
        else
        {   
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
        }
    }
#endif

} // namespace exec
} // namespace ara

