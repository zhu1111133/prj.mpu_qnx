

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

/// @file         src/lib/fsm/finitestatemachine.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks

#include "finitestatemachine.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace fsm
{
constexpr FiniteStateMachine::state_tuple states_table[FiniteStateMachine::input_size][FiniteStateMachine::state_size] =
    {

};

/* PRQA S 4212 EOF #RB_DEVIATION_PJ-W3_qacpp_4212 */
FiniteStateMachine::state_tuple FiniteStateMachine::input(const FiniteStateMachine::Input&)  // noexcept
{
    return bosch::bsw::swupdate::fsm::FiniteStateMachine::state_tuple();
}

bool FiniteStateMachine::input_exec(const FiniteStateMachine::Input&)  // noexcept
{
    return false;
}

void FiniteStateMachine::callback(const FiniteStateMachine::Input&, const FiniteStateMachine::State&, FiniteStateMachine::callback_tuple&&)  // noexcept
{
}

/* PRQA S 1724 EOF # RB_DEVIATION_PJ-W3_rcma_1724 */
FiniteStateMachine::state_tuple FiniteStateMachine::switch_state(const FiniteStateMachine::Input& _signal)  // noexcept
{
    // coco begin validated: private method never called by any public API, states_table is empty, all branches unreachable
    const std::size_t x = static_cast<std::size_t>(_signal);
    const std::size_t y = static_cast<std::size_t>(state);

    const state_tuple& next = states_table[x][y];
    const State& next_state = std::get<0>(next);
    const Output& next_output = std::get<1>(next);
    if (next_state == State::kInvalid or next_output == Output::kFailure) {
        return std::make_tuple(State::kInvalid, Output::kFailure);
    }

    const auto& check = std::get<0>(callback_array[x][y]);
    if (check) {
        if (not check()) {
            return std::make_tuple(State::kInvalid, Output::kFailure);
        }
    }

    state = next_state;

    return next;
    // coco end
}
}  // namespace fsm
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch
