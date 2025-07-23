// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
//  This file is property of ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         VRTE_UT/stdmocks/ucm/lib/fsm/dbs/entry/ucm/lib/fsm/dbs/entry.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM_DBS__ENTRY_H_
#define UCMS_PLATFORM__UCM_LIB_FSM_DBS__ENTRY_H_

#include <cstddef>
#include <cstdint>
#include <climits>
#include <cstring>

#include "ucm/mock/sequence.h"
#include "ucm/lib/fsm/dbs/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {
namespace dbs {

template <typename TState>
class Entry final : virtual protected ucm::mock::Sequence
{
public:
    constexpr static uint32_t xstatesnum() noexcept
    {
        return sstate_maxnum<TState>;
    }

    struct Record
    {
        Header header_;
        TState xstate_[xstatesnum()];
    } __attribute__((packed));

public:
    explicit Entry() noexcept = default;

    Entry(Entry&&)      = delete;
    Entry(const Entry&) = delete;

    Entry& operator=(Entry&&)      = delete;
    Entry& operator=(const Entry&) = delete;

    ~Entry() = default;

    Record& get_record() & noexcept { return pop<Record&>(); }
    Header& get_header() & noexcept { return pop<Header&>(); }

    const Record& get_record() const& noexcept { return pop<const Record&>(); }
    const Header& get_header() const& noexcept { return pop<const Header&>(); }

    uint32_t record_size() const noexcept { return sizeof(Record); }

    uint32_t record_items() const noexcept { return xstatesnum(); }
};

}  // namespace dbs
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_FSM_DBS__ENTRY_H_
