//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/ipc_processing/lib/fun/ara/result.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_fun_types_aracom

#ifndef UCMS_IPC__UCM_IPC_LIB_FUN_ARA__RESULT_H_
#define UCMS_IPC__UCM_IPC_LIB_FUN_ARA__RESULT_H_

#include <ara/core/result.h>

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace fun {

template <typename T, typename E>
using Result = ::ara::core::Result<T, E>;

}  // namespace fun
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCMS_IPC__UCM_IPC_LIB_FUN_ARA__RESULT_H_
