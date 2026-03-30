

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

/// @file         src/lib/fsm/finitestatemachine.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#ifndef FINITESTATEMACHINE_HPP
#define FINITESTATEMACHINE_HPP

#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace fsm
{
class FiniteStateMachine final // PRQA S 2186 # Default constructor is user-declared (=default)
{
public:
    // Explicit default constructor
    FiniteStateMachine() noexcept = default;
    constexpr static const std::size_t input_size = 10;  /// Input size
    constexpr static const std::size_t state_size = 10;  /// Size of state
    constexpr static const std::size_t output_size = 2;  /// Output size
    enum class Input : UInt16                            /// Input command
    {
        kProcessSwPackage,  // ProcessSwPackage
        kCancel,            // Cancel
        kActivate,          // Activate
    };

    enum class State : UInt16  /// UCM states
    {
        kInvalid,  // Invalid state
        kIdle,     // Idle state
        kReady,    // Ready state
    };

    enum class Output : UInt16  /// Output result
    {
        kSuccess,  // job done -> success
        kFailure,  // job done -> failure
    };

    using state_tuple = std::tuple<State, Output>;                                     /// State tuple
    using action_callback_type = std::function<bool(void)>;                            /// Callback type
    using condition_callback_type = std::function<bool(void)>;                         /// Callback type
    using callback_tuple = std::tuple<condition_callback_type, action_callback_type>;  /// Callback tuple

    /* PRQA S 4212 EOF # RB_DEVIATION_PJ-W3_qacpp_4212 */
    state_tuple input(const Input&);                              // noexcept;
    bool input_exec(const Input&);                                // noexcept;
    void callback(const Input&, const State&, callback_tuple&&);  // noexcept;

private:
    state_tuple switch_state(const Input&);  // noexcept;

private:
    State state;                                            /// state variable
    callback_tuple callback_array[input_size][state_size];  /// callback array

    mutable std::mutex mutex{};  /// mutex object
};

}  // namespace fsm
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif  //FINITESTATEMACHINE_HPP
