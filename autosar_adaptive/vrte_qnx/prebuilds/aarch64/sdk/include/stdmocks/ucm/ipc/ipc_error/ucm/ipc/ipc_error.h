//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc/ipc_error.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCM_AAP_IPC__UCM_IPC__IPC_ERROR__H_
#define UCM_AAP_IPC__UCM_IPC__IPC_ERROR__H_

#include <cstddef>
#include <cstdint>

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc {

enum class IPC_ErrorCode : uint8_t
{
    kOk,
    kGeneralError,
    kTimeout,
    kMessageTooLarge,
    kQueueEmpty,
    kQueueFull,
    kQueueStateCorrupt,
    kQueuePayloadCorrupt
};


static inline char const* error_message(IPC_ErrorCode ) noexcept {
    return "";
}

static inline IPC_ErrorCode from_pipc_error(pipc_sa::ReturnCode err) noexcept {
    IPC_ErrorCode res;
    if (err == pipc_sa::ReturnCode::kOk) {
        res = IPC_ErrorCode::kOk;
    }
    else if (err == pipc_sa::ReturnCode::kGeneralError) {
        res = IPC_ErrorCode::kGeneralError;
    }
    else if (err == pipc_sa::ReturnCode::kQueueEmpty) {
        res = IPC_ErrorCode::kQueueEmpty;
    }
    else if (err == pipc_sa::ReturnCode::kQueueFull) {
        res = IPC_ErrorCode::kQueueFull;
    }
    else if (err == pipc_sa::ReturnCode::kQueueStateCorrupt) {
        res = IPC_ErrorCode::kQueueStateCorrupt;
    }
    else if (err == pipc_sa::ReturnCode::kQueuePayloadCorrupt) {
        res = IPC_ErrorCode::kQueuePayloadCorrupt;
    }
    else {
        res = IPC_ErrorCode::kGeneralError;
    }
    
    return res;
}

}  // namespace ipc
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_IPC__UCM_IPC__IPC_ERROR__H_
