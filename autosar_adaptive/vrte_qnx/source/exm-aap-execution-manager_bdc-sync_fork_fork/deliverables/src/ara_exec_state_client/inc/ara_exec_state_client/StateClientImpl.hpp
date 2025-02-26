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

/// @file      StateClientImpl.hpp
/// @brief     Internal header for the ARA StateClient
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Avnish Kasbi

#ifndef STATECLIENTIMPL_LIBRBSTATECLIENTR_H
#define STATECLIENTIMPL_LIBRBSTATECLIENTR_H

#include "ara/exec/exec_error_domain.h"
#include "ara_exec_state_client/ErrorConversion.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "bosch/vrte/exm/StateClient.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/Allocator.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/Thread.hpp"
#include "ara/exec/execution_error_event.h"

namespace ara
{
namespace exec
{

/// @brief Class implementing interface between Execution Management and State Management.
/// @details It implements the SetState method which is called when State Management wants to change the state of the FunctionGroup.
/// If the SetState method returned with an error, GetExecutionError can provide a corresponding error code.
/// The GetInitialMachineStateTransitionResult method allows State Management to retrieve the result of
/// the state transition to the Startup Machine State of the MachineFG. This transition is self initiated by the Execution Management
/// Creates the reading thread "StCltReadPipc"
class StateClientImpl : public exm::utils::IThread
{
public:
    /// @brief Alias for a specialized instantiation of the LinearObjAllocator template class.
    using NotificatorAllocator = ::exm::utils::LinearObjAllocator<
            ::bosch::vrte::exm::IStateClientNotificator,
            ::exm::utils::MAX_FUNC_GROUP_PARALLEL_REQUEST,
            sizeof(ara::exec::StateClientNotificator)>;

    /// @brief Parameterized constructor
    /// @param allocator_ Reference to a NotificatorAllocator object for managing memory
    /// @param vrteStateClient_ Reference to a bosch::vrte::exm::IStateClient object for state-related operations
    StateClientImpl(NotificatorAllocator& allocator_, bosch::vrte::exm::IStateClient& vrteStateClient_);

    /// @brief Method to request state transition for a single Function Group.
    /// @details This method will request Execution Management to perform state transition and return immediately.
    /// Returned ara::core::Future can be used to determine result of requested transition.
    /// @param[in] state representing meta-model definition of a state inside a specific Function Group. Execution Management will perform
    /// state transition from the current state to the state identified by this parameter.
    /// @returns void if requested transition is successful, otherwise it returns ExecErrorDomain error.
    /// @error ara::exec::ExecErrc::kCancelled if transition to the requested Function Group state was cancelled by a newer request
    /// @error ara::exec::ExecErrc::kFailed if transition to the requested Function Group state failed
    /// @error ara::exec::ExecErrc::kInvalidArguments if arguments passed doesn't appear to be valid (e.g. after a software update, given
    /// functionGroup doesn't exist anymore)
    /// @error ara::exec::ExecErrc::kCommunicationError if StateClient can't communicate with Execution Management (e.g. IPC link is down)
    /// @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
    /// @threadsafety{Thread-safe}
    ///
    ara::core::Future<void> SetState(FunctionGroupState const& state) noexcept;

    /// @brief Method to retrieve result of Machine State initial transition to Startup state.
    /// @details This method allows State Management to retrieve result of a transition specified by SWS_EM_01023 and SWS_EM_02241.
    /// Please note that this transition happens once per machine life cycle, thus result delivered by this method shall not change (unless
    /// machine is started again).
    /// @traceid{SWS_EM_02241}@tracestatus{implemented}
    /// @uptrace{RS_EM_00101}
    /// @param  None.
    /// @returns void if requested transition is successful, otherwise it returns ExecErrorDomain error.
    /// @error ara::exec::ExecErrc::kCancelled if transition to the requested Function Group state was cancelled by a newer request
    /// @error ara::exec::ExecErrc::kFailed if transition to the requested Function Group state failed
    /// @error ara::exec::ExecErrc::kCommunicationError if StateClient can't communicate with Execution Management (e.g. IPC link is down)
    /// @error ara::exec::ExecErrc::kGeneralError if any other error occurs.
    /// @threadsafety{Thread-safe}
    ///
    ara::core::Future<void> GetInitialMachineStateTransitionResult() noexcept;

    /// @brief Returns the execution error which changed the given Function Group to an Undefined Function Group State.
    ///
    /// @details This function will return with error and will not return an ExecutionErrorEvent object, if the given
    /// Function Group is in a defined Function Group state again.
    ///
    /// @param[in] functionGroup   Function Group of interest.
    ///
    /// @returns The execution error which changed the given Function Group to an Undefined Function Group State.
    /// @error ara::exec::ExecErrc::kFailed    Given Function Group is not in an Undefined Function Group State.
    /// @error ara::exec::ExecErrc::kCommunicationError     if StateClient can’t communicate with Execution Management (e.g. IPC link is
    /// down)
    ///
    ara::core::Result<ara::exec::ExecutionErrorEvent> GetExecutionError(const ara::exec::FunctionGroup& functionGroup) noexcept;

    /// @brief Function creating the thread that is reading the pipc
    exm::StdReturnType createThread() noexcept;

    /// @brief Function stopping the thread that is reading the pipc
    void stopThread() noexcept;

private:
    NotificatorAllocator& allocator;                 ///< reference to a NotificatorAllocator object
    bosch::vrte::exm::IStateClient& vrteStateClient; ///< reference to a StateClient object

    /// @brief Call executed in the read thread.
    void routine() override;

    exm::utils::Thread readThread;   ///< Read thread designed to receive the ExecutionErrorEvent parameters via pipc from FuncGroup
    std::atomic<bool> isInitialized; ///< If this is true, the semi-infinite read loop begins.
    std::atomic<bool> cancelLoop;    ///< If this is true, the semi-infinite read loop ends.
};

} // namespace exec
} // namespace ara

#endif // STATECLIENTIMPL_LIBRBSTATECLIENT_H
