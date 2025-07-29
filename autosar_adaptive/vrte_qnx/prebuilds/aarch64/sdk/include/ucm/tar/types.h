// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         ucm/tar/types.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR__TYPES_H_
#define SAFE_TAR__UCM_TAR__TYPES_H_

#include <sys/types.h>

#include <chrono>
#include <limits>
#include <cstdint>
#include <cstddef>
#include <type_traits>

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

using id_type = std::uint32_t;

using asize_type = std::int64_t;
using ssize_type = std::make_signed_t<asize_type>;
using usize_type = std::make_unsigned_t<asize_type>;

// the maximum size of the data block for transfers and operations
// the value is aligned with the HADL annotation for TransferData minus 4K to take into account COM Payload
// RULECHECKER_comment(1, 2, check_single_use_pod_variable, "AZB-49860 - The value is exported for outside usage.", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr usize_type iob_size_max{126976U};
// the maximum size of a file UCM will accept
// RULECHECKER_comment(1,2, check_single_use_pod_variable, "AZB-49860 - The value is exported for outside usage.", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr usize_type iof_size_max{
    static_cast<usize_type>(std::numeric_limits<off_t>::max())};

// RULECHECKER_comment(1, 2, check_single_use_pod_variable, "AZB-49860 - The value is exported for outside usage.", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr id_type id_type_max{std::numeric_limits<id_type>::max()};
// RULECHECKER_comment(1, 2, check_single_use_pod_variable, "AZB-49860 - The value is exported for outside usage.", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
constexpr ssize_type ssize_type_max{std::numeric_limits<ssize_type>::max()};
// RULECHECKER_comment(1, 3, check_single_use_pod_variable, "AZB-49860 - The value is exported for outside usage.", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] wi 56899 - The identifier name is not reused
constexpr usize_type usize_type_max{std::numeric_limits<usize_type>::max()};

using timestamp_clock = std::chrono::high_resolution_clock;
using timestamp_type  = timestamp_clock::time_point;
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR__TYPES_H_
