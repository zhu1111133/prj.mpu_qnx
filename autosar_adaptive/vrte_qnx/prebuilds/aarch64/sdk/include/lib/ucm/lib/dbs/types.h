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

/// @file         ucm/lib/dbs/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_dbs

#ifndef UCMS_PLATFORM__UCM_LIB_DBS__TYPES_H_
#define UCMS_PLATFORM__UCM_LIB_DBS__TYPES_H_

#include <limits>
#include <climits>
#include <cstdint>
#include <cstddef>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/fun/cpputils.h"

/// @addtogroup bosch_vrte_ucm_lib_dbs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace dbs {

/// @brief Type definition for the version clock counter.
/// @note Ensures type consistency throughout implementation.
using vcounter_type = std::uint64_t;

/// @brief Check if the given offset and size addition would overflow.
template <typename T, typename U>
inline bool vcounter_add_p(T offset, U size) noexcept
{
    return fun::add_overflow_p<vcounter_type>(offset, size);
}

/// @brief Check if the given offset and size subtraction would overflow.
template <typename T, typename U>
inline bool vcounter_sub_p(T offset, U size) noexcept
{
    return fun::sub_overflow_p<vcounter_type>(offset, size);
}

/// @brief Check if the given offset and size multiplication would overflow.
template <typename T, typename U>
inline bool vcounter_mul_p(T offset, U size) noexcept
{
    return fun::mul_overflow_p<vcounter_type>(offset, size);
}

/// @brief Type definition for the version clock structure fields.
/// @note Ensures type consistency throughout implementation.
using vcmember_type = std::uint32_t;

/// @brief Check if the given offset and size addition would overflow.
template <typename T, typename U>
inline bool vcmember_add_p(T offset, U size) noexcept
{
    return fun::add_overflow_p<vcmember_type>(offset, size);
}

/// @brief Check if the given offset and size subtraction would overflow.
template <typename T, typename U>
inline bool vcmember_sub_p(T offset, U size) noexcept
{
    return fun::sub_overflow_p<vcmember_type>(offset, size);
}

/// @brief Check if the given offset and size multiplication would overflow.
template <typename T, typename U>
inline bool vcmember_mul_p(T offset, U size) noexcept
{
    return fun::mul_overflow_p<vcmember_type>(offset, size);
}

/// @brief Magic number for a VClock structure.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr vcmember_type vclock_magic{vcmember_type(0xC10C05A7)};

/// @brief Magic number for a Record structure.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr vcmember_type record_magic{vcmember_type(0xA42C08D5)};

/// @brief Maximum value for the VClock counter.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899 : The identifier name is not reused
constexpr vcounter_type vclock_maxcounter{
    std::numeric_limits<vcounter_type>::max() - 32U};

/*
/// @brief Flag for circular buffer mode.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr vcmember_type vcmode_circ{0x80000000U};
*/

/// @struct VClockHeader types.h ucm/lib/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Version Clock structure for a stripe in a snapshot.
///
// RULECHECKER_comment(1, 11, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct VClockHeader
{
    vcmember_type crc32_;    ///< CRC32 for the fields
    vcmember_type magic_;    ///< VClock magic number
    vcmember_type padding_;  ///< Data padding
    vcmember_type segbits_;  ///< Segment flags
    vcmember_type recsize_;  ///< Maximum size of a record
    vcmember_type recount_;  ///< Number of records in this DBS file.
    vcmember_type roffset_;  ///< Offset of the update record
    vcmember_type rlength_;  ///< Length of the update record
    vcmember_type circmax_;  ///< Maximum number of record for circular buffer
    vcmember_type circcur_;  ///< Current number of record for circular buffer
    vcounter_type counter_;  ///< version clock counter
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__.
} __attribute__((packed));

using vclock_t = struct VClockHeader;

/// @brief Fixed size of the vclock_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t vclock_size{4096U};

/// @brief Fixed size of the vclock_t metadata (sizeof(vclock_t).
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t vclock_msize{sizeof(vclock_t)};

/// @brief Maximum size of the vclock_t payload.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_m3_4_1_violation:FALSE]#49231: Because of the global ,used throughout the project
constexpr std::size_t vclock_dsize{vclock_size - vclock_msize};

/// @brief Metadata file offset of the vclock_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t vclock_mofft{0U};

/*
/// @brief Payload file offset of the vclock_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t vclock_dofft{vclock_msize};
*/

/// @struct RecordHeader types.h ucm/lib/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Record header structure
///
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct RecordHeader
{
    vcmember_type crc32_;    ///< CRC32 for the fields
    vcmember_type magic_;    ///< Record magic number
    vcmember_type seqnum_;   ///< Number in a sequence
    vcmember_type roffset_;  ///< Data size of the current record
    vcmember_type rlength_;  ///< Data size of the current record
    vcmember_type fragnum_;  ///< Fragment number in a sequence
    vcounter_type counter_;  ///< version clock
    // coverity[autosar_cpp14_a1_1_1_violation] #50057 - there is no alternative using __attribute__.
} __attribute__((packed));

using record_t = struct RecordHeader;

/// @brief Fixed size of the record_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t record_size{4096U};

/// @brief Fixed size of the record_t metadata (sizeof(record_t).
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t record_msize{sizeof(record_t)};

/// @brief Maximum size of the record_t payload.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t record_dsize{record_size - record_msize};

/// @brief Metadata file offset of the first record_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t record_mofft{vclock_size};

/*
/// @brief Payload file offset of the first record_t data block.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr std::size_t record_dofft{record_mofft + record_msize};
*/

/// @brief Increment the version clock.
void vclock_pp(vcounter_type vcounter, vcounter_type& hcounter,
               vcounter_type& rcounter) noexcept;

/// @brief Check the VClock data stored in the header.
bool vclock_check(const vclock_t& header) noexcept;

/// @brief Check the VClock data stored in the record.
bool vclock_check(const record_t& record) noexcept;

/// @brief Check the VClock data stored both in the record and in the header.
bool vclock_check(const vclock_t& hdr, const record_t& rec) noexcept;

/// @struct RecordInfo types.h ucm/lib/dbs/types.h
/// @ingroup bosch_vrte_ucm_lib_dbs
/// @brief Record information structure
///
// RULECHECKER_comment(1, 5, check_incomplete_data_member_construction, "AZB-57333 - the compiler must not generate a constructor to the struct", false);
struct RecordInfo
{
    unsigned snapshot_{};  ///< Snapshot for the record
    unsigned vsegment_{};  ///< VClock segment of the record
    unsigned sequence_{};  ///< Sequence number of the record
    unsigned datasize_{};  ///< Data size of the record
    unsigned dataofft_{};  ///< Offset of the data in the record
};

/// @brief Callback type for reading records
using rdcallback_t =
    std::function<bool(const RecordInfo&, const void*, size_t)>;

}  // namespace dbs
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_DBS__TYPES_H_
