//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/vector.h
/// @brief
/// @copyright    ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_PLATFORM__UCM_LIB_FUN_ARA__VECTOR_H_
#define UCMS_PLATFORM__UCM_LIB_FUN_ARA__VECTOR_H_

#include <ara/core/vector.h>

#include "ucm/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_PMR_CONTAINERS
template <typename T>
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This is a type alias used at global scope
using vector =
    ::ara::core::Vector<T, mem::PoolAllocator<T, mem::MemoryPoolName>>;
#else
template <typename T, typename Allocator = std::allocator<T>>
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This is a type alias used at global scope
using vector = ::ara::core::Vector<T, Allocator>;
#endif

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN_ARA__VECTOR_H_
