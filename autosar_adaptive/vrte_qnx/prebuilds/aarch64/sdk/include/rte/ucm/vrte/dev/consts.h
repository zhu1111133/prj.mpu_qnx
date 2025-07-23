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

/// @file         ucm/vrte/dev/consts.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Srinivas Pasupula
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_DEV_CONSTS_H_
#define UCM_AAP_LIBRARY_LIB_DEV_CONSTS_H_

#include "ucm/lib/fun/string_view.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace dev {
// RULECHECKER_comment(4, 1, check_static_object_dynamic_initialization, "AZB-59050 - The static object is initialized, there is not a foreseeable risk", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This variable is a constant so it is defined in the global context.
constexpr static const char* NAME_SOCKET{"UCMS_IPC_PROC_DP_SOCKET"};

// RULECHECKER_comment(4, 1, check_static_object_dynamic_initialization, "AZB-59050 - The static object is initialized, there is not a foreseeable risk", false);
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This variable is a constant so it is defined in the global context.
constexpr static const char* NAME_SHMEM{"UCMS_IPC_PROC_DP_SHMEM"};

// coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The value assigned to this variable is used.
// coverity[autosar_cpp14_a2_10_4_violation:FALSE] #56899: The identifier name is not reused
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This variable is a constant so it is defined in the global context.
// coverity[autosar_cpp14_a4_7_1_violation:FALSE] #68644: Because the implementation is designed not to lose data
constexpr static std::size_t MESSAGE_DATA_SZ{128UL * 1024UL};

}  // namespace dev
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_LIB_DEV_CONSTS_H_
