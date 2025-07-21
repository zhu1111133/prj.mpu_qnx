//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/fsm/dbs/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fsm

#ifndef UCMS_PLATFORM__UCM_LIB_FSM_DBS__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_FSM_DBS__TYPES_H_

#include <cstddef>
#include <cstdint>
#include <climits>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/dbs/types.h"

/// @addtogroup bosch_vrte_ucm_lib_fsm
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fsm {
namespace dbs {

/// @struct Header dbs/types.h ucm/lib/fsm/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief A POD structure representing a DBS record header
///
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct Header
{
    uint32_t counter_;  ///< How many times the record has been updated
    uint32_t maxsize_;  ///< Maximum number of units in DBS record
    uint32_t cursize_;  ///< Current number of units in DBS record
    uint32_t pointer_;  ///< Pointer of the last updated unit
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
} __attribute__((packed));

/// @struct XState dbs/types.h ucm/lib/fsm/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief A POD structure representing current UCMS state in a DBS record
///
// RULECHECKER_comment(1, 7, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct XState
{
    uint64_t tvsec_;    ///< Timestamp struct timespec::tv_sec
    uint64_t tnano_;    ///< Timestamp struct timespec::tv_nsec
    uint32_t state_;    ///< 32bits encoded state
    uint32_t counter_;  /// Sequence number
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
} __attribute__((packed));

/// @struct TState dbs/types.h ucm/lib/fsm/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief A POD structure representing current Transaction state in a record
///
// RULECHECKER_comment(1, 15, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct TState
{
    uint64_t tvsec_;    ///< Timestamp struct timespec::tv_sec
    uint64_t tnano_;    ///< Timestamp struct timespec::tv_nsec
    uint32_t state_;    ///< 32bits encoded state
    uint32_t counter_;  /// Sequence number
    uint64_t created_on_;
    uint64_t updated_on_;
    uint64_t transfer_m_items_;   ///< items number
    uint64_t transfer_m_bytes_;   ///< bytes number
    uint64_t transfer_m_blocks_;  ///< blocks number
    uint64_t transfer_c_items_;   ///< items number
    uint64_t transfer_c_bytes_;   ///< bytes number
    uint64_t transfer_c_blocks_;  ///< blocks number
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
} __attribute__((packed));

/// @brief Size of the meta data for a DBS record
constexpr uint32_t metasize{(
        // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: There will be no data loss for uint32 conversion, as this is a structure size
        static_cast<uint32_t>(lib::dbs::record_msize)
        + static_cast<uint32_t>(sizeof(Header)))};

/// @brief Size of the payload for a DBS record
constexpr uint32_t datasize{
    // coverity[autosar_cpp14_a4_7_1_violation:FALSE]#68644: There will be no data loss for uint32 conversion, as per design.
    static_cast<uint32_t>(lib::dbs::record_size - metasize)};

template<typename T>
// coverity[autosar_cpp14_a2_10_4_violation:FALSE]  #56899 : The identifier name is not reused
constexpr uint32_t sstate_maxnum{
    datasize / static_cast<std::uint32_t>(sizeof(T))};

// Maximum number of XStates for the UCM State record.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr uint32_t xstate_size{sstate_maxnum<XState>};

// Maximum number of TStates for the Transaction State record.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr uint32_t tstate_size{sstate_maxnum<TState>};

/// @struct XRecord dbs/types.h ucm/lib/fsm/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief A POD structure representing the UCMS state in DBS.
///
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct XRecord
{
    Header header_;
    XState xstate_[xstate_size];
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
} __attribute__((packed));

/// @struct TRecord types.h ucm/lib/fsm/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_fsm
/// @brief A POD structure representing the Transaction state in DBS.
///
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct TRecord
{
    Header header_;
    TState tstate_[tstate_size];
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative for __attribute__
} __attribute__((packed));

}  // namespace dbs
}  // namespace fsm
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_FSM_DBS__TYPES_H_
