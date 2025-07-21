//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/ipc/ipc_error/ucm/ipc/ipc_error.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR__H_

#include <cstddef>
#include <cstdint>

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

/// @brief ErrorCode used as return value
enum class IPC_ErrorCode : uint8_t
{
    // Errors from pipc_sa
    // General errors
    kOk = 0,
    kGeneralError,
    kInvalidInput,
    kBusy,
    kPermissionDenied,
    kBadFileDescriptor,
    kOutOfMemory,
    kQueueEmpty,
    kQueueFull,
    // PIMP errors
    kQueueStateCorrupt,
    kQueuePayloadCorrupt,
    // Errors from UCMS_IPC
    kUcmsIpcTimeout,
    kUcmsIpcMessageTooLarge,
    kUcmsIpcNotInitialized,
    kUcmsIpcMessageLocked,
    kUcmsIpcReturnError,
    // Errors from flatcfg
    kCfgGeneral,
    kCfgGetSwClusterList,
    kCfgLoad,
    kCfgGetIpcSettings
};

static inline char const* error_message(IPC_ErrorCode) noexcept
{
    return "";
}

static inline char const* to_string(IPC_ErrorCode err) noexcept
{
    return error_message(err);
}

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__IPC_ERROR__H_
