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

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/state_machine/ucm/lib/fsm/state_machine.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Maurizio Lanza
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_
#define UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_

#include <utility>
#include <functional>
#include <mutex>

#include "ucm/lib/fun/array.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {

#ifndef UCMS_GMOCK_TESTING
template <typename ST, typename IT, typename OT, std::size_t I_SZ,
          std::size_t O_SZ,
          std::enable_if_t<std::is_enum<ST>::value && std::is_enum<IT>::value &&
                               std::is_enum<OT>::value,
                           bool> = true>
class StateMachine : virtual protected ucm::mock::Sequence
{
public:
    using Output_t     = std::pair<ST, OT>;
    using StateTable_t = fun::array<fun::array<Output_t, O_SZ>, I_SZ>;
    using Callback_t   = std::function<bool(ST, ST, IT)>;

    explicit StateMachine(const StateTable_t&& table, ST initial_state,
                          ST state_failure_val  = static_cast<ST>(0U),
                          OT output_failure_val = static_cast<OT>(0U)) noexcept
        : table_{std::move(table)}
        , curr_state_{initial_state}
        , invalid_out_{state_failure_val, output_failure_val}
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
    ST current_state() const noexcept { return pop<ST>(); }
    void force_state(ST) noexcept {}
    Output_t
    change_state(IT in, const Callback_t& on_entry = {},
                 const Callback_t& on_exit = {}, bool dry_run = false) noexcept
    {
        (void)in;
        (void)dry_run;

        if (on_exit) {
            (void)on_exit(ST{}, ST{}, in);
        }
        if (on_exit_) {
            (void)on_exit_(ST{}, ST{}, in);
        }
        if (on_entry) {
            (void)on_entry(ST{}, ST{}, in);
        }
        if (on_entry_) {
            (void)on_entry_(ST{}, ST{}, in);
        }
        return pop<Output_t>();
    }
    bool valid() const noexcept { return pop<bool>(); }

protected:
    const StateTable_t table_;
    Callback_t on_entry_{};
    Callback_t on_exit_{};

    mutable std::mutex mutex_{};

    ST curr_state_;

    const ST default_state{};
    const Output_t invalid_out_;
};

#else
template <typename ST, typename IT, typename OT, std::size_t I_SZ,
          std::size_t O_SZ,
          std::enable_if_t<std::is_enum<ST>::value && std::is_enum<IT>::value &&
                               std::is_enum<OT>::value,
                           bool> = true>
class StateMachine
{
public:
    using Output_t     = std::pair<ST, OT>;
    using StateTable_t = fun::array<fun::array<Output_t, O_SZ>, I_SZ>;
    using Callback_t   = std::function<bool(ST, ST, IT)>;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
    class StateMachine_Mock
    {
    public:
        MOCK_METHOD((Output_t), change_state, (), (noexcept));
        MOCK_METHOD(bool, valid, (), (const, noexcept));
        MOCK_METHOD(ST, current_state, (), (const, noexcept));

        StateMachine_Mock()
        {
            using ::testing::Return;
            using ::testing::ReturnRef;
            ON_CALL(*this, change_state()).WillByDefault(Return(Output_t{}));
            ON_CALL(*this, valid()).WillByDefault(Return(false));
            ON_CALL(*this, current_state()).WillByDefault(Return(ST{}));
        }
    };
#pragma GCC diagnostic pop

    using StateMachine_NiceMock = ::testing::NiceMock<StateMachine_Mock>;
    using StateMachine_MockPtr  = std::unique_ptr<StateMachine_NiceMock>;
    static StateMachine_MockPtr StateMachine_mock;

    static void make_mock()
    {
        if (not StateMachine_mock) {
            StateMachine_mock = std::make_unique<StateMachine_NiceMock>();
        }
    }

    static StateMachine_Mock& mock() { return *StateMachine_mock; }

    explicit StateMachine(const StateTable_t&& table, ST initial_state,
                          ST state_failure_val  = static_cast<ST>(0U),
                          OT output_failure_val = static_cast<OT>(0U)) noexcept
        : curr_state_mock_{initial_state}
        , next_state_mock_{initial_state}
        , old_state_mock_{initial_state}
        , table_{std::move(table)}
        , invalid_out_{state_failure_val, output_failure_val}
    {
        make_mock();
    }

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
    ST current_state() const noexcept { return mock().current_state(); }

    void force_state(ST) noexcept {}

    Output_t
    change_state(IT in, const Callback_t& on_entry = {},
                 const Callback_t& on_exit = {}, bool dry_run = false) noexcept
    {
        (void)dry_run;

        if (on_exit) {
            (void)on_exit(curr_state_mock_, next_state_mock_, in);
        }
        if (on_exit_) {
            (void)on_exit_(curr_state_mock_, next_state_mock_, in);
        }
        old_state_mock_  = curr_state_mock_;
        curr_state_mock_ = next_state_mock_;

        if (on_entry) {
            (void)on_entry(old_state_mock_, curr_state_mock_, in);
        }
        if (on_entry_) {
            (void)on_entry_(old_state_mock_, curr_state_mock_, in);
        }
        return mock().change_state();
    }
    bool valid() const noexcept { return mock().valid(); }

public:
    ST curr_state_mock_;
    ST next_state_mock_;
    ST old_state_mock_;

protected:
    const StateTable_t table_;
    Callback_t on_entry_{};
    Callback_t on_exit_{};

    mutable std::mutex mutex_{};

    const ST default_state{};
    const Output_t invalid_out_;
};

#endif

}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FSM__STATE_MACHINE_H_
