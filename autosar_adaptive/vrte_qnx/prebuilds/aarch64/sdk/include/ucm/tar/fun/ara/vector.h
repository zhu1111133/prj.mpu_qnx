//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/fun/ara/vector.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun_types_aracom

#ifndef SAFE_TAR__UCM_TAR_FUN_ARA__VECTOR_H_
#define SAFE_TAR__UCM_TAR_FUN_ARA__VECTOR_H_

#include <ara/core/vector.h>
#include "ucm/tar/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

#ifdef UCMS_SAFE_TAR_PMR_ALLOCATOR
template <typename T>
// coverity[autosar_cpp14_m3_4_1_violation: FALSE] #49231: Alias declaration identified by its namespace without the risk to be used accidentally
using vector =
    ::ara::core::Vector<T, mem::PoolAllocator<T, mem::MemoryPoolUcmsSafeTar>>;
#else
template <typename T, typename Allocator = std::allocator<T>>
using vector = ::ara::core::Vector<T, Allocator>;
#endif

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_FUN_ARA__VECTOR_H_
