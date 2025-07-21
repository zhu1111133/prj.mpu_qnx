// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/fsm/state_machine.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_

#include <utility>
#include <functional>
#include <mutex>

#include "ucm/lib/fun/array.h"
#include "ucm/lib/log/ref_logger.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

template <typename ST, typename IT, typename OT, std::size_t I_SZ,
          std::size_t O_SZ,
          std::enable_if_t<std::is_enum<ST>::value && std::is_enum<IT>::value &&
                               std::is_enum<OT>::value,
                           bool> = true>
class StateMachine
{
private:
    bool has_exit_point()
    {
        for (size_t i{0U}; i < O_SZ; i++) {
            bool found = false;
            for (size_t j{0U}; j < I_SZ; j++) {
                const auto& entry{table_[j][i]};
                if (entry.second != invalid_out_.second) {
                    found = true;
                    break;
                }
            }
            if (not found) {
                return false;
            }
        }
        return true;
    }

    bool has_entry_point()
    {
        fun::array<size_t, O_SZ> cnt{};
        for (const auto& row : table_) {
            for (const auto& col : row) {
                size_t idx{static_cast<size_t>(col.first)};
                if (col.second != invalid_out_.second) {
                    (void)fun::add_overflow(cnt[idx], 1, &cnt[idx]);
                }
            }
        }

        return not std::any_of(
            cnt.begin(), cnt.end(),
            [](size_t count) -> bool { return count == 0U; });
    }

    bool is_output_oor()
    {
        for (const auto& row : table_) {
            for (const auto& col : row) {
                size_t idx{static_cast<size_t>(col.first)};
                if (col.second != invalid_out_.second) {
                    if (idx >= O_SZ) {
                        return true;
                    }
                }
            }
        }

        return false;
    }
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The member function is used.
    // coverity[autosar_cpp14_a0_1_3_violation] This method is being used in this module
    bool verify()
    {
        //check if each table entry points to a valid index
        auto rv{is_output_oor()};
        if (rv) {
            log_error() << "Table entry value leads to out of range index";
            return false;
        }

        //check for the initial state in range
        if (static_cast<size_t>(curr_state_) >= O_SZ) {
            log_error() << "Current state leads to out of range index";
            return false;
        }

        //check if each state has at least one exit point
        rv = has_exit_point();
        if (not rv) {
            log_error() << "One or more states have no exit point";
            return rv;
        }

        //check if each state has at least one entry point
        rv = has_entry_point();
        if (not rv) {
            log_error() << "One or more states have no entry point";
            return rv;
        }

        return true;
    }

public:
    using Output_t     = std::pair<ST, OT>;
    using StateTable_t = fun::array<fun::array<Output_t, O_SZ>, I_SZ>;
    using Callback_t   = std::function<bool(ST, ST, IT)>;

    // RULECHECKER_comment(1, 1, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    explicit StateMachine(const StateTable_t&& table, ST initial_state,
                          ST state_failure_val  = static_cast<ST>(0U),
                          OT output_failure_val = static_cast<OT>(0U)) noexcept
        : table_{std::move(table)}
        , curr_state_{initial_state}
        , invalid_out_{state_failure_val, output_failure_val}
        , valid_(verify())
    {}

    StateMachine(StateMachine&&) noexcept            = delete;
    StateMachine& operator=(StateMachine&&) noexcept = delete;

    StateMachine(const StateMachine&) noexcept            = delete;
    StateMachine& operator=(const StateMachine&) noexcept = delete;

    ~StateMachine() noexcept = default;

    void set_global_on_entry_cb(Callback_t&& cb) noexcept
    {
        on_entry_ = std::move(cb);
    }

    void set_global_on_exit_cb(Callback_t&& cb) noexcept
    {
        on_exit_ = std::move(cb);
    }

    ST current_state() const noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        std::lock_guard<std::mutex> lock{mutex_};
        return curr_state_;
    }

    void force_state(ST state) noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        std::lock_guard<std::mutex> lock{mutex_};
        if (state != invalid_out_.first and state != curr_state_) {
            curr_state_ = state;
        }
    }

    // RULECHECKER_comment(1, 3, check_max_parameters, "AZB-62608 - The number of input parameters of the function does not lead to a foreseeable safety risk", false);
    Output_t
    change_state(IT in, const Callback_t& on_entry = {},
                 const Callback_t& on_exit = {}, bool dry_run = false) noexcept
    {
        // coverity[autosar_cpp14_m0_1_9_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        // coverity[autosar_cpp14_m0_1_3_violation:FALSE] #61941: The unique_lock locks the mutex (RAII)
        std::lock_guard<std::mutex> lock{mutex_};

        std::size_t y{static_cast<std::size_t>(in)};           //row
        std::size_t x{static_cast<std::size_t>(curr_state_)};  //col

        if (y >= I_SZ) {
            log_error() << "Input value out of range";
            return invalid_out_;
        }

        const Output_t& tab_entry{table_[y][x]};
        const ST& next_state{tab_entry.first};
        const OT& next_res{tab_entry.second};

        if (next_res == invalid_out_.second) {
            return invalid_out_;
        }

        //local callback exiting the current state
        if (on_exit) {
            if (not on_exit(curr_state_, next_state, in)) {
                return invalid_out_;
            }
        }

        //global callback exiting the current state
        if (on_exit_) {
            if (not on_exit_(curr_state_, next_state, in)) {
                return invalid_out_;
            }
        }

        auto old_state = curr_state_;
        if (not dry_run) {
            curr_state_ = next_state;
        }

        //global callback entering the new state
        if (on_entry_) {
            if (not on_entry_(curr_state_, old_state, in)) {
                curr_state_ = old_state;
                return invalid_out_;
            }
        }

        //local callback entering the new state
        if (on_entry) {
            if (not on_entry(curr_state_, old_state, in)) {
                curr_state_ = old_state;
                return invalid_out_;
            }
        }

        return tab_entry;
    }

    bool valid() const noexcept { return valid_; }

protected:
    const StateTable_t table_;
    Callback_t on_entry_{};
    Callback_t on_exit_{};

    mutable std::mutex mutex_{};

    ST curr_state_;

    const ST default_state{};
    const Output_t invalid_out_;

private:
    bool valid_{};
};

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  //UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_
