//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/promise.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Srinivas Pasupula
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__PROMISE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__PROMISE_H_

#include <ara/core/promise.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

template <typename T>
using promise = ::ara::core::Promise<T>;

template <typename T>
fun::promise<T> create_promise()
{
#ifdef UCMS_PMR_CONTAINERS
    return fun::promise<T>(std::allocator_arg,
                           mem::PoolAllocator<T, mem::MemoryPoolName>{});
#else
    return fun::promise<T>();
#endif
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__PROMISE_H_
