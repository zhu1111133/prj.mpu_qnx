//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc_processing/lib/fun/ara/sstream.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SSTREAM_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SSTREAM_H_

#include <sstream>

#include "ucm/ipc_processing/lib/fun/memory.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

#ifdef UCMS_IPC_PMR_ALLOCATOR
using stringstream =
    std::basic_stringstream<char, std::char_traits<char>,
                            mem::PoolAllocator<char, mem::MemoryPoolUcmsIpc>>;
#else
using stringstream =
    std::basic_stringstream<char, std::char_traits<char>, std::allocator<char>>;
#endif

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN_ARA__SSTREAM_H_
