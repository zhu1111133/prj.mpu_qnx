//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/upd/transaction_state/ucm/lib/upd/transaction_state.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_
#define UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_

#include "ucm/mock/sequence.h"

#include "ucm/lib/err/error.h"
#include "ucm/lib/fsm/types.h"
#include "ucm/lib/fsm/swpstate_cache.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class TransactionState final : virtual protected ucm::mock::Sequence
{
public:
    using Type                = fsm::SWPStateName;
    using Step                = fsm::SWPStateStep;
    using TransferCounterPair = utl::CounterPair<usize_type>;

    explicit TransactionState(id_type, uint64_t) noexcept {}

    TransactionState(TransactionState&&)      = default;
    TransactionState(const TransactionState&) = delete;

    TransactionState& operator=(TransactionState&&)      = delete;
    TransactionState& operator=(const TransactionState&) = delete;

    ~TransactionState() = default;

    void autodel() noexcept {}

    bool streaming() const noexcept { return pop<bool>(); }

    Type get_curr() const noexcept { return pop<Type>(); }
    Step get_curr_step() const noexcept{ return pop<Step>(); };

    Type get_prev() const noexcept { return pop<Type>(); }
    Step get_prev_step() const noexcept{ return pop<Step>(); };

    void set_both(Type, Type) noexcept {}
    void set_both_step(Step , Step ) noexcept{};

    void update(Type , Step ) noexcept{};
    void update(Type ) noexcept{};
    void update(Step ) noexcept{};

    lib::err::Error swp_scache_open() noexcept
    {
        return pop<lib::err::Error>();
    }

    const TransferCounterPair& transfer_counter() const noexcept
    {
        return pop<const TransferCounterPair&>();
    }

    lib::err::Error
    transfer_counter_update(const TransferCounterPair&,
                            bool force_update
                            __attribute__((unused)) = false) noexcept
    {
        return pop<lib::err::Error>();
    }

    static std::unique_ptr<TransactionState> create(id_type, uint64_t) noexcept
    {
        return pop<std::unique_ptr<TransactionState>>();
    }
};

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_UPD__TRANSACTION_STATE_H_
