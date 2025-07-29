// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks      mock

#ifndef UCM_AAP_LIBRARY_LIB_TYPES_H_
#define UCM_AAP_LIBRARY_LIB_TYPES_H_

#include <sys/types.h>

#include <chrono>
#include <limits>
#include <cstdint>
#include <cstddef>
#include <type_traits>

#include "ucm/mock/sequence.h"
#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/utl/clock_monotonic.h"

namespace bosch {
namespace vrte {
namespace ucm {

using id_type = std::conditional<
    std::numeric_limits<lib::ara::ARATypes::TransferIdType>::is_integer,
    lib::ara::ARATypes::TransferIdType, std::uint32_t>::type;

using asize_type = std::int64_t;
using ssize_type = std::make_signed_t<asize_type>;
using usize_type = std::make_unsigned_t<asize_type>;

// the maximum size of the data block for transfers and operations
// the value is aligned with the HADL annotation for TransferData minus 4K to take into account COM Payload
constexpr usize_type iob_size_max = 2097152U;
// the maximum size of a file UCM will accept

// the maximum size of the data block for operations
constexpr usize_type ops_buf_size{131072U};

constexpr usize_type iof_size_max =
    static_cast<usize_type>(std::numeric_limits<off_t>::max());
// the maximum file size if blocks UCM will accept
constexpr usize_type ioc_size_max = iof_size_max / iob_size_max;

constexpr id_type id_type_max       = std::numeric_limits<id_type>::max();
constexpr asize_type asize_type_max = std::numeric_limits<asize_type>::max();
constexpr asize_type asize_type_min = std::numeric_limits<asize_type>::min();
constexpr ssize_type ssize_type_max = std::numeric_limits<ssize_type>::max();
constexpr ssize_type ssize_type_min = std::numeric_limits<ssize_type>::min();
constexpr usize_type usize_type_max = std::numeric_limits<usize_type>::max();
constexpr usize_type usize_type_min = std::numeric_limits<usize_type>::min();

using ara_data_type     = lib::ara::ARATypes::ByteVectorType;
using ara_error_type    = lib::ara::ARATypes::ApplicationErrorsType;
using ara_cluster_state = lib::ara::ARATypes::SwClusterStateType;
using ara_package_state = lib::ara::ARATypes::SwPackageStateType;

using timestamp_clock = lib::utl::ClockMonotonic;
using timestamp_type  = struct timespec;

inline void runtime_types_check() {}

inline const char* ara_error_string(ara_error_type)
{
    return ucm::mock::Sequence::pop<char const*>();
}

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_TYPES_H_
