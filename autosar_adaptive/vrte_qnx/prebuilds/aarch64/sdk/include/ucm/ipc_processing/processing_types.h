//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/ipc_processing/processing_types.h
/// @brief
/// @copyright    ETAS GmbH 2025
/// @author       Arthur Pichlkoster
/// @version
/// @remarks

#ifndef UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_TYPES__H_
#define UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_TYPES__H_

#include <cstddef>
#include <cstdint>
#include "lib/fun/string_view.h"

/// @addtogroup bosch_vrte_ucm_ipc
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace ipc_processing {

using TransferId = uint32_t;
using BlockSize  = uint32_t;

/// @brief Processing action
enum class Action : uint32_t
{
    kStartDataProcessing,
    kTransferDataProcessing,
    kExitDataProcessing,
    kFailure
};

/// @brief Data format
enum class DataFormat
{
    kDelta,
    kCompressed,
    kEncrypted
};

/// @brief Transfer type
enum class TransferType : uint32_t
{
    kDirect,
    kStreaming
};

/// @brief Converts Action enum to string
/// @param action The action to convert
/// @return The string representation of the action
lib::fun::string_view to_string(Action action);

/// @brief Converts DataFormat enum to string
/// @param format The data format to convert
/// @return The string representation of the data format
lib::fun::string_view to_string(DataFormat format);

/// @brief Converts TransferType enum to string
/// @param type The transfer type to convert
/// @return The string representation of the transfer type
lib::fun::string_view to_string(TransferType type);

}  // namespace ipc_processing
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_IPC__UCM_IPC_PROCESSING__PROCESSING_TYPES__H_
