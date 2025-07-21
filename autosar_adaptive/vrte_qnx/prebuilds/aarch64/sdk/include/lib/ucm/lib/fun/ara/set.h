//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/set.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_PLATFORM__UCM_LIB_FUN_ARA__SET_H_
#define UCMS_PLATFORM__UCM_LIB_FUN_ARA__SET_H_

#include <set>
#include "ucm/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_PMR_CONTAINERS
template <class Key, class Compare = std::less<Key>,
          class Allocator = std::allocator<Key>>
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This is a type alias used at global scope
using set =
    std::set<Key, Compare, mem::PoolAllocator<Key, mem::MemoryPoolName>>;
#else
template <class Key, class Compare = std::less<Key>,
          class Allocator = std::allocator<Key>>
// coverity[autosar_cpp14_m3_4_1_violation:FALSE] #49231: This is a type alias used at global scope
using set = std::set<Key, Compare, Allocator>;
#endif

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN_ARA__SET_H_
