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

/// @file      StateClientR2111.cpp
/// @brief     The stateClient_r2111 implementation
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish kasbi

#include "ara/core/promise.h"
#include "ara/exec/state_client.h"

#include "bosch/vrte/exm/StateClient.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "ara_exec_state_client/ErrorConversion.hpp"
#include "ara_exec_state_client/StateClientImpl.hpp"
#include "utils/Allocator.hpp"
#include "bosch/vrte/exm/Thread.hpp"
#include "log/Logger.hpp"
#include "ara/exec/exec_error_domain.h"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "utils/Thread.hpp"

namespace ara
{
namespace exec
{

/// @brief Allocator object for notificators
/* RULECHECKER_comment(5, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
::exm::utils::LinearObjAllocator<
        ::bosch::vrte::exm::IStateClientNotificator,
        ::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST,
        sizeof(ara::exec::StateClientNotificator)>
        NotificatorAllocator;
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
static StateClientImpl::NotificatorAllocator Allocator;
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
bosch::vrte::exm::StateClient vrteStateClientThread;
/* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
StateClientImpl stateClientThread(Allocator, vrteStateClientThread);

// ---------------------------------------------
// ara::exec::StateClient related definitions
// ---------------------------------------------
StateClient::StateClient(std::function<void(const ara::exec::ExecutionErrorEvent&)> undefinedStateCallback) noexcept
        : ara::exec::IStateClient(), _undefinedStateCallback(undefinedStateCallback)
{
    /* RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This implementation is safe because it does not depend on the order in which constructors and initializers are called.", true); */
    static CallbackStateClient callbackptr;

    CallbackStateClient::setSharedCallback(&callbackptr);
    CallbackStateClient::getSharedCallback()->SendAdressOfCallback(_undefinedStateCallback);
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    if (stateClientThread.createThread() != exm::StdReturnType::OK)
    {
        exm::log::Log(exm::Severity::ERROR, "StateClient::StateClient Failed to create the thread reading the PiPC");
    }
}

StateClient::~StateClient() noexcept
{
    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    stateClientThread.stopThread();
}

core::Future<void> StateClient::SetState(const FunctionGroupState& state) const noexcept
{
    core::Future<void> future{};

    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    bosch::vrte::exm::Thread setStateThread("setStateThreadAttrRef", "setStateThread", [&]() {
        bosch::vrte::exm::StateClient vrteStateClient;
        StateClientImpl stateClient(Allocator, vrteStateClient);
        future = stateClient.SetState(state);
    });

    setStateThread.join();

    return future;
}

core::Future<void> StateClient::GetInitialMachineStateTransitionResult() const noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return stateClient.GetInitialMachineStateTransitionResult();
}

ara::core::Result<ara::exec::ExecutionErrorEvent> StateClient::GetExecutionError(const ara::exec::FunctionGroup& functionGroup) noexcept
{
    bosch::vrte::exm::StateClient vrteStateClient;
    StateClientImpl stateClient(Allocator, vrteStateClient);

    // coverity[autosar_cpp14_a15_5_2_violation] std::abort() is called in pipc_sa functions. It will be fix by COM team #59996.
    return stateClient.GetExecutionError(functionGroup);
}

} // namespace exec
} // namespace ara
