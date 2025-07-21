//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/fun/ara/string.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__STRING_H_
#define UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__STRING_H_

#include <ara/core/string.h>

#include "ucm/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_PMR_CONTAINERS
using string = ::ara::core::internal::basic_string<
    char, std::char_traits<char>,
    mem::PoolAllocator<char, mem::MemoryPoolName>>;
#else
using string = ::ara::core::String;
#endif

template <class... T>
string to_string(T&&... val)
{
    return string{ara::core::to_string(std::forward<T>(val)...).c_str()};
}

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_FUN_ARA__STRING_H_
