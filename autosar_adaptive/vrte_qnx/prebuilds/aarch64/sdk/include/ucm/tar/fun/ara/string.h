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

/// @file         ucm/tar/fun/ara/string.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_fun_types_aracom

#ifndef SAFE_TAR__UCM_TAR_FUN_ARA__STRING_H_
#define SAFE_TAR__UCM_TAR_FUN_ARA__STRING_H_

#include <ara/core/string.h>
#include "ucm/tar/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace fun {

#ifdef UCMS_SAFE_TAR_PMR_ALLOCATOR
using string = ::ara::core::internal::basic_string<
    char, std::char_traits<char>,
    mem::PoolAllocator<char, mem::MemoryPoolUcmsSafeTar>>;
#else
using string = ::ara::core::String;
#endif

template <class... T>
string to_string(T&&... val)
{
    return string{ara::core::to_string(std::forward<T>(val)...)};
}

}  // namespace fun
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR_FUN_ARA__STRING_H_
