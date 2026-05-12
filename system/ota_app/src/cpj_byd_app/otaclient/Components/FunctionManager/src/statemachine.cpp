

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

/// @file         src/app/otaclient/Components/FunctionManager/src/statemachine.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "statemachine.hpp"

namespace bosch
{
namespace bsw
{
namespace otaclient
{
constexpr const StateMachine::state_tuple states_table[StateMachine::input_size][StateMachine::state_size] =
    {
        // input => kComponentReady
        {
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kReady, StateMachine::Output::kSuccess)},    // current state: kInvalid
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kReady, StateMachine::Output::kSuccess)},    // current state: kSyncing
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kReady
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kVpkTransferring
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kswpTransferring
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kProcessing
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kActivating
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kVerifying
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kRolledback
            {std::tuple<StateMachine::State, StateMachine::Output>(StateMachine::State::kInvalid, StateMachine::Output::kFailure)},  // current state: kRollingback
        },

};

StateMachine::state_tuple StateMachine::input(const StateMachine::Input& _signal)
{
    const std::lock_guard<std::mutex> lock(stateMutex);
    return switch_state(_signal);
}
bool StateMachine::input_exec(const StateMachine::Input& _input)
{
    const std::lock_guard<std::mutex> lock(stateMutex);

    auto next = switch_state(_input);
    const State& next_state = std::get<0>(next);
    if (next_state == State::kInvalid) {
        return false;
    }

    const std::size_t x = static_cast<std::size_t>(_input);
    const std::size_t y = static_cast<std::size_t>(currentState);

    const auto& exec = std::get<1>(callback_array[x][y]);
    if (exec) {
        return exec();
    }

    return true;
}

void StateMachine::callback(const StateMachine::Input& _input, const StateMachine::State& _state, StateMachine::callback_tuple&& _callbacks)
{
    const std::size_t x = static_cast<std::size_t>(_input);
    const std::size_t y = static_cast<std::size_t>(_state);
    callback_array[x][y] = std::move(_callbacks);
}

StateMachine::state_tuple StateMachine::switch_state(const StateMachine::Input& _signal)
{
    const std::size_t x = static_cast<std::size_t>(_signal);
    const std::size_t y = static_cast<std::size_t>(currentState);

    const state_tuple& next = states_table[x][y];
    const State& next_state = std::get<0>(next);
    const Output& next_output = std::get<1>(next);
    // coco begin validated: in UT, next_output is never kFailure when next_state is valid; the MCDC case (next_state!=kInvalid && next_output==kFailure) was never evaluated.
    if (next_state == State::kInvalid or next_output == Output::kFailure) {
        return std::make_tuple(State::kInvalid, Output::kFailure);
    }
    // coco end

    const auto& check = std::get<0>(callback_array[x][y]);
    if (check) {
        if (not check()) {
            return std::make_tuple(State::kInvalid, Output::kFailure);
        }
    }

    currentState = next_state;

    return next;
}
StateMachine::StateMachine(const StateMachine::State& _state) noexcept
{
    currentState = _state;
}

}  // namespace otaclient
}  // namespace bsw
}  // namespace bosch
