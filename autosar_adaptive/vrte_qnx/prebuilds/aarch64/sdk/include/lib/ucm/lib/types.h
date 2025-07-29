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

/// @file         ucm/lib/types.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_TYPES_H_
#define UCM_AAP_LIBRARY_LIB_TYPES_H_

#include <sys/types.h>

#include <chrono>
#include <limits>
#include <cstdint>
#include <cstddef>
#include <type_traits>

#include "ucm/lib/ara/ara_types.h"
#include "ucm/lib/utl/clock_monotonic.h"

namespace bosch {
namespace vrte {
namespace ucm {

using id_type = std::uint32_t;

using asize_type = std::int64_t;
using ssize_type = std::make_signed_t<asize_type>;
using usize_type = std::make_unsigned_t<asize_type>;

// the maximum size of the data block for transfers
// the value is aligned with the HADL annotation for TransferData minus 4K to take into account COM Payload
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
constexpr usize_type iob_size_max{2097152U};

// the maximum size of the data block for operations
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
constexpr usize_type ops_buf_size{131072U};

// the maximum size of a file UCM will accept
// coverity[autosar_cpp14_m3_4_1_violation:FALSE]#49231: Because of the global ,used throughout the project
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
constexpr usize_type iof_size_max{
    static_cast<usize_type>(std::numeric_limits<off_t>::max())};

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE]  #56899 : The identifier name is not reused
constexpr id_type id_type_max{std::numeric_limits<id_type>::max()};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
constexpr ssize_type ssize_type_max{std::numeric_limits<ssize_type>::max()};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
constexpr usize_type usize_type_max{std::numeric_limits<usize_type>::max()};

using ara_data_type     = lib::ara::ARATypes::ByteVectorType;
using ara_error_type    = lib::ara::ARATypes::ApplicationErrorsType;
using ara_cluster_state = lib::ara::ARATypes::SwClusterStateType;
using ara_package_state = lib::ara::ARATypes::SwPackageStateType;

using timestamp_clock = lib::utl::ClockMonotonic;
using timestamp_type  = struct timespec;

void runtime_types_check();

const char* ara_error_string(ara_error_type error);

}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_TYPES_H_
