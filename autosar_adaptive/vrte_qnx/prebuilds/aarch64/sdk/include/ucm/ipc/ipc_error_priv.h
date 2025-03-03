//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/ipc_error_priv.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_ERROR_PRIV__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_ERROR_PRIV__H_

#include "ucm/ipc/ipc_error.h"
#include "ucm/ipc/pipc.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

/// @brief Converts a pipc_sa::ReturnCode to an internal ErrorCode
/// @param err ReturnCode
/// @return ErrorCode
IPC_ErrorCode from_pipc_error(pipc_sa::ReturnCode err) noexcept;

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_ERROR_PRIV__H_
