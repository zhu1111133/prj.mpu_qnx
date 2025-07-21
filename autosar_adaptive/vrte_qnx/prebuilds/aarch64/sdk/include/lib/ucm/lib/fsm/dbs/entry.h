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

/// @file         ucm/lib/fsm/dbs/entry.h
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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fsm/dbs/types.h"

/// @addtogroup bosch_vrte_ucm_lib_fsm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {
namespace dbs {

template <typename TState>
class Entry final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_fsm_dbs__Entry, ctor);
#endif

public:
    constexpr static uint32_t xstatesnum() noexcept
    {
        return sstate_maxnum<TState>;
    }
    // RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
    struct Record
    {
        Header header_;
        TState xstate_[xstatesnum()];
        // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
    } __attribute__((packed));

public:
    explicit Entry() noexcept
    {
        static_assert(sizeof(Record) <= lib::dbs::record_dsize, "Record size");
        static_cast<void>(std::memset(&record_, 0, sizeof(record_)));
        record_.header_.maxsize_ = xstatesnum();
    }

    Entry(Entry&&)      = delete;
    Entry(const Entry&) = delete;

    Entry& operator=(Entry&&)      = delete;
    Entry& operator=(const Entry&) = delete;

    ~Entry() = default;

    Record& get_record() & noexcept { return record_; }
    Header& get_header() & noexcept { return record_.header_; }

    const Record& get_record() const& noexcept { return record_; }
    const Header& get_header() const& noexcept { return record_.header_; }

    uint32_t record_size() const noexcept
    {
        return static_cast<uint32_t>(sizeof(Record));
    }

    uint32_t record_items() const noexcept { return xstatesnum(); }

private:
    Record record_{};
};

}  // namespace dbs
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_FSM_DBS__ENTRY_H_
