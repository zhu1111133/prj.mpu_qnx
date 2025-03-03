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

/// @file      StateClientImpl.cpp
/// @brief     Internal implementation for the StatClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi

#include "ara_exec_state_client/StateClientImpl.hpp"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"
#include "cfgldr/IConfigLoaderDriver.hpp"
#include "cfgldr/ProcessConfig.hpp"
#include "fgclt/FuncGroupClientConfig.hpp"
#include "log/Logger.hpp"
#include "mfe/FuncGroupDefinition.hpp"
#include "mfe/ManifestFrontEnd.hpp"
#include "utils/Expectations.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "utils/MachineFGData.hpp"
#include "utils/Types.hpp"
#include "utils/PrimaryConfig.hpp"

namespace ara
{
namespace exec
{

StateClientImpl::StateClientImpl(NotificatorAllocator& allocator_, bosch::vrte::exm::IStateClient& vrteStateClient_)
        : exm::utils::IThread(),
          allocator(allocator_),
          vrteStateClient(vrteStateClient_),
          readThread(),
          isInitialized(false),
          cancelLoop(false)
{
}

ara::core::Future<void> StateClientImpl::SetState(FunctionGroupState const& state) noexcept
{
    // Allocate a notificator for MachineState and bind ownership to itself
    auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
    ara::core::Future<void> future{};
    if (allocNotificator.assertion() == exm::StdReturnType::OK)
    {
        try
        {
            auto notificator = allocNotificator.get();
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            auto& promise = notificator->promise;
            future = notificator->promise.get_future();

            // Initiate the request and check for errors
            exm::utils::PmrString fgName{
                    state.GetFunctionGroupNamePath(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};
            exm::utils::PmrString fgStateName{
                    state.GetFunctionGroupStateNamePath(), ara::exec::ExecStateClientMemoryPool::get().get_memory_resource()};

            const auto rv = vrteStateClient.SetState(fgName.c_str(), fgStateName.c_str(), *notificator);
            (void)notificator->buffer[0U];

            auto errc = ara::exec::ExecErrc::kFailed;
            if (StateClientResultToExecErrc(rv, errc))
            {
                promise.SetError(errc);
                notificator->deallocate();
            }
        }
        catch (std::exception& ex)
        {
            std::cerr << "std::exception caught: " << ex.what() << std::endl;
            // improve exception handling
        }
        return future;
    }
    // If the allocation was not succesful, create a local promise and set it to an error
    else
    {
        try
        {
            ara::core::Promise<void> promise;
            promise.SetError(ara::exec::ExecErrc::kGeneralError);
            future = promise.get_future();
        }
        catch (std::bad_weak_ptr& e)
        {
            std::cerr << "std::bad_weak_ptr caught: " << e.what() << std::endl;
            // improve exception handling
        }
        catch (std::invalid_argument& e)
        {
            std::cerr << "std::invalid_argument caught: " << e.what() << std::endl;
            // improve exception handling
        }
        catch (std::future_error& e)
        {
            std::cerr << "std::future_error caught: " << e.what() << std::endl;
            // improve exception handling
        }
        return future;
    }
}

ara::core::Future<void> StateClientImpl::GetInitialMachineStateTransitionResult() noexcept
{
    // Allocate a notificator for MachineState and bind ownership to itself
    auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
    ara::core::Future<void> future{};
    if (allocNotificator.assertion() == exm::StdReturnType::OK)
    {
        try
        {
            auto notificator = allocNotificator.get();
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            auto& promise = notificator->promise;
            future = notificator->promise.get_future();
            pipc_sa::shmem::MappedPtr<const exm::MachineFgData> machineFgDataMap{
                    pipc_sa::utils::StringView(exm::utils::MACHINE_FG_DATA_NAME)};

            if (machineFgDataMap.open() == pipc_sa::ReturnCode::kOk)
            {
                // Initiate the request and check for errors
                uint32_t timeout = exm::fgclt::config::defaultGetStateTimeoutMs;

                const auto rv = vrteStateClient.GetState(
                        machineFgDataMap->MachineFG,
                        &notificator->buffer[0U],
                        static_cast<uint32_t>(sizeof(notificator->buffer)),
                        *notificator,
                        timeout);
                (void)notificator->buffer[0U];

                auto errc = ara::exec::ExecErrc::kFailed;
                if (GetInitialMachineStateResultToExecErrc(rv, errc))
                {
                    promise.SetError(errc);
                    notificator->deallocate();
                }
            }
            else
            {
                std::cerr << "StateClientImpl::GetInitialMachineStateTransitionResult() - Not able to open the MachineFGData " << std::endl;
            }
        }
        catch (std::exception& ex)
        {
            std::cerr << "std::exception caught: " << ex.what() << std::endl;
        }
        // improve exception handling
        return future;
    }
    // If the allocation was not succesful, create a local promise and set it to an error
    else
    {
        try
        {
            ara::core::Promise<void> promise;
            promise.SetError(ara::exec::ExecErrc::kGeneralError);
            future = promise.get_future();
        }
        catch (std::bad_weak_ptr& e)
        {
            std::cerr << "std::bad_weak_ptr caught: " << e.what() << std::endl;
        }
        catch (std::future_error& e)
        {
            std::cerr << "std::future_error caught: " << e.what() << std::endl;
        }

        return future;
    }
}

core::Result<ara::exec::ExecutionErrorEvent> StateClientImpl::GetExecutionError(const ara::exec::FunctionGroup& functionGroup) noexcept
{
    // Allocate a notificator for MachineState and bind ownership to itself
    auto allocNotificator = allocator.allocate<ara::exec::StateClientNotificator>();
    if (allocNotificator.assertion() == exm::StdReturnType::OK)
    {
        ara::core::Future<void> future{};
        auto notificator = allocNotificator.get();
        try
        {
            notificator->retrieveOwnership(std::move(allocNotificator));

            // Get the promise/future pair for the request
            future = notificator->promise.get_future();
        }
        catch (std::bad_weak_ptr& e)
        {
            std::cerr << "std::bad_weak_ptr caught: " << e.what() << std::endl;
        }
        catch (std::future_error& e)
        {
            std::cerr << "std::future_error caught: " << e.what() << std::endl;
        }

        // Initiate the request and check for errors
        const auto rv = vrteStateClient.GetExecutionError(
                functionGroup.GetFunctionGroupNamePath().data(),
                &notificator->buffer[0U],
                static_cast<uint32_t>(sizeof(notificator->buffer)),
                *notificator);

        if (rv == bosch::vrte::exm::StateClientResult::CHANNEL_ERROR)
        {
            notificator->deallocate();
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kCommunicationError);
        }
        else if (rv != bosch::vrte::exm::StateClientResult::OK)
        {
            notificator->deallocate();
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
        }

        // wait for buffer to get updated
        //  improve return value handling.
        static constexpr std::chrono::milliseconds WAIT_FOR_TIMEOUT = std::chrono::milliseconds(1000U);
        auto status = future.wait_for(WAIT_FOR_TIMEOUT);

// clang-format off
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ANNOTATION <It is not possible to impose future.wait() to return error. Uncovered route is reviewed to match the method design.>
        #    pragma CTC SKIP
        #endif
	    if(status != ara::core::future_status::kReady)
        {
           std::cerr  << "StateClientImpl::GetExecutionError Task timeout" << std::endl;
	    }
        #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
        /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
        #    pragma CTC ENDSKIP
        #endif
        // clang-format on

        exm::Integer errc = atoi(notificator->buffer);

        if (errc > 0)
        {
            auto fg = FunctionGroup::Create(functionGroup.GetFunctionGroupNamePath());
            ara::exec::ExecutionErrorEvent errEvent = {static_cast<ara::exec::ExecutionError>(errc), std::move(fg).Value()};
            return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromValue(std::move(errEvent));
        }

        // Function group failure not reported
        return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
    }
    else
    {
        return ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed);
    }
}

void StateClientImpl::routine()
{
    while (cancelLoop.load() == false)
    {
        if (isInitialized.load() == true)
        {
            // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
            CallbackStateClient::getSharedCallback()->WaitForMessage();
            if (isInitialized.load() == false) // check if the status has changed during the time the thread was asleep
            {
                break;
            }

            // verify if an overflow occured on the socket
            if (CallbackStateClient::getSharedCallback()->QueuedExecErrorEvent() == true)
            {
                cancelLoop.store(true);
            }

            while (CallbackStateClient::getSharedCallback()->AnyExecErrorEventChanged())
            {
                // retrieve an update from the socket
                ara::core::Result<ara::exec::fgStopped> pipcExecErrEv =
                        CallbackStateClient::getSharedCallback()->GetNextChangedExecErrorEvent().Value();

// clang-format off
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ANNOTATION <UT cannot cover true state as pipc_sa::pimp::Socket::tryReceive is an external functionality and cannot be forced to fail.Uncovered route is reviewed that it matches design>
                #    pragma CTC SKIP
                #endif
                if (pipcExecErrEv == ara::core::Result<ara::exec::fgStopped>::FromError(ara::exec::ExecErrc::kFailed).Error())
                {
                    break;
                }
                #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
                /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
                #    pragma CTC ENDSKIP
                #endif
                // clang-format on

                else
                {
                    auto fg = FunctionGroup::Create(pipcExecErrEv.Value().short_name);
                    ara::exec::ExecutionErrorEvent value{pipcExecErrEv.Value().error, std::move(fg).Value()};
                    CallbackStateClient::getSharedCallback()->SetParameters(value);
                }
            }
        }
        else
        {
            // Intentionally left empty, wait for the socket to be initialized
        }
    }
}

exm::StdReturnType StateClientImpl::createThread() noexcept
{
    cancelLoop.store(false);
    exm::StdReturnType result = exm::StdReturnType::GENERAL_ERROR;
    result = readThread.create(*this, "StCltReadPipc");

    if (result != exm::StdReturnType::OK)
    {
        return result;
    }

    if (ara::exec::CallbackStateClient::getSharedCallback()->InitSocket()
        == ara::core::Result<void>::FromError(ara::exec::ExecErrc::kCommunicationError).Error())
    {
        return exm::StdReturnType::FATAL_ERROR;
    }

    isInitialized.store(true);

    return exm::StdReturnType::OK;
}

void StateClientImpl::stopThread() noexcept
{
    cancelLoop.store(true);
    isInitialized.store(false);
    CallbackStateClient::getSharedCallback()->StopThread();
    static_cast<void>(readThread.join());
}

} // namespace exec
} // namespace ara
