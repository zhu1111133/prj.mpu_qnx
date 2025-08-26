//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/unordered_map.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_PLATFORM__UCM_LIB_FUN_ARA__UNORDERED_MAP_H_
#define UCMS_PLATFORM__UCM_LIB_FUN_ARA__UNORDERED_MAP_H_

#include <unordered_map>

#include "ucm/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_PMR_CONTAINERS
template<
    class Key,
    class T,
    class Hash = std::hash<Key>,
    class KeyEqual = std::equal_to<Key>,
    class Allocator = std::allocator<std::pair<const Key, T>>
>
using unordered_map = std::unordered_map<Key, T, Hash, KeyEqual,
        mem::PoolAllocator<std::pair<const Key, T>, mem::MemoryPoolName>>;

template<
    class Key,
    class T,
    class Hash = std::hash<Key>,
    class KeyEqual = std::equal_to<Key>,
    class Allocator = std::allocator<std::pair<const Key, T>>
>
using unordered_multimap = std::unordered_multimap<Key, T, Hash, KeyEqual,
        mem::PoolAllocator<std::pair<const Key, T>, mem::MemoryPoolName>>;
#else
template<
    class Key,
    class T,
    class Hash = std::hash<Key>,
    class KeyEqual = std::equal_to<Key>,
    class Allocator = std::allocator<std::pair<const Key, T>>
>
using unordered_map = std::unordered_map<Key, T, Hash, KeyEqual, Allocator>;

template<
    class Key,
    class T,
    class Hash = std::hash<Key>,
    class KeyEqual = std::equal_to<Key>,
    class Allocator = std::allocator<std::pair<const Key, T>>
>
using unordered_multimap =
        std::unordered_map<Key, T, Hash, KeyEqual, Allocator>;
#endif

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_PLATFORM__UCM_LIB_FUN_ARA__UNORDERED_MAP_H_
