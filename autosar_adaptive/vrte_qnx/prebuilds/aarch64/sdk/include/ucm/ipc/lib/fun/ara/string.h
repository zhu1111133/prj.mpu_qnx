//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc/lib/fun/ara/string.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_H_

// RULECHECKER_comment(1, 4, check_pragma_usage, "suppressed warning as error from imported files", false);
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#include <ara/core/string.h>
#pragma GCC diagnostic pop

#include "ucm/ipc/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {
namespace lib {
namespace fun {

#ifdef UCMS_IPC_PMR_ALLOCATOR
using string = ::ara::core::internal::basic_string<
    char, std::char_traits<char>,
    mem::PoolAllocator<char, mem::MemoryPoolUcmsIpc>>;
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
}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN_ARA__STRING_H_
