//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024-2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/ipc_error_priv.h
/// @brief
/// @copyright    ETAS GmbH 2024-2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR_PRIV__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR_PRIV__H_

#include "ucm/ipc_processing/ipc_error.h"
#include "pipc_sa/ReturnCode.hpp"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief Converts a pipc_sa::ReturnCode to an internal ErrorCode
/// @param err ReturnCode
/// @return ErrorCode
IPC_ErrorCode from_pipc_error(pipc_sa::ReturnCode err) noexcept;

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR_PRIV__H_
