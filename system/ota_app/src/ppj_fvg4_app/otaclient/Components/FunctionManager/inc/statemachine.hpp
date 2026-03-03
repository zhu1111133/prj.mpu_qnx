

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/otaclient/Components/FunctionManager/src/statemachine.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef STATEMACHINE_HPP
#define STATEMACHINE_HPP
#include "typesdefine.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2322, 3143 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:3143 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace otaclient
{
class StateMachine final
{
public:
    constexpr static const std::size_t input_size = 1;   /// Input size
    constexpr static const std::size_t state_size = 10;  /// Size of state
    constexpr static const std::size_t output_size = 2;  /// Output size

    enum class Input : UInt16  /// Input command
    {
        kComponentReady,  // Ready
    };

    enum class State : UInt16  /// OTA states
    {
        kInvalid,          // Invalid state
        kSyncing,          // Syncing state
        kReady,            // Ready state
        kVpkTransferring,  // Vehicle Package Transferring state
        kswpTransferring,  // Software Package Transferring state
        kProcessing,       // Processing state
        kActivating,       // Activating state
        kVerifying,        // Verifying state
        kCleaningup,       // Cleaningup state
        kError,            // Error state
    };

    enum class Output : UInt16  /// Output result
    {
        kSuccess,  // job done -> success
        kFailure,  // job done -> failure
    };

    using state_tuple = std::tuple<State, Output>;                                 /// State tuple
    using check_callback_type = std::function<bool(void)>;                         /// Callback type
    using action_callback_type = std::function<bool(void)>;                        /// Callback type
    using callback_tuple = std::tuple<check_callback_type, action_callback_type>;  /// Callback tuple

    using Ptr = std::unique_ptr<StateMachine>;
    /// Explicit parameterized constructor
    explicit StateMachine(const State&) noexcept;

    /// Copy Semantics
    StateMachine(const StateMachine&) = delete;
    /// Move Semantics
    StateMachine(StateMachine&& that) noexcept = delete;
    /// Copy Semantics
    StateMachine& operator=(const StateMachine& that) = delete;
    /// Move Semantics
    StateMachine& operator=(StateMachine&&) = delete;

    /// Virtual destructor
    ~StateMachine() = default;

    state_tuple input(const Input&);

    bool input_exec(const Input&);

    void callback(const Input&, const State&, callback_tuple&&);

    State getCurrentState() const noexcept { return currentState; }

private:
    state_tuple switch_state(const Input&);

private:
    State currentState{State::kInvalid};                      /// state variable
    callback_tuple callback_array[input_size][state_size]{};  /// callback array
    mutable std::mutex stateMutex{};                          /// mutex object
};

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch

#endif  //STATEMACHINE_HPP
