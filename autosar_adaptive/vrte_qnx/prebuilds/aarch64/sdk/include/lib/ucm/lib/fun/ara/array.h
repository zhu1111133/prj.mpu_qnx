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

#ifndef UCMS_PLATFORM__UCM_LIB_FUN_ARA__ARRAY_H_
#define UCMS_PLATFORM__UCM_LIB_FUN_ARA__ARRAY_H_

#include <ara/core/array.h>


namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

template <typename T, std::size_t N>
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This is a type alias used at global scope
using array = ::ara::core::Array<T, N>;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN_ARA__ARRAY_H_
