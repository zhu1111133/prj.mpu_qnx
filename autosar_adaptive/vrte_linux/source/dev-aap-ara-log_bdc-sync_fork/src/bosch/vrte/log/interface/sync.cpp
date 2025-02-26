//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file sync.cpp
/// @brief This file contains the sync implementation. When calling this,
/// all remaining messages inside RingBuffer will be flushed, incomming
/// messages will be locked and be waken up orderly according to order of
/// incomming. Before enqueueing is waken, Sync will be returned first.
//==============================================================================

#include "ara/log/sync.h"

#include <iostream>

#include "core/log_manager.h"

namespace ara {
namespace log {

void Sync() {
    auto& lm = bosch::vrte::log::GetLogManager();
    if (lm.IsConsoleUsed()) {
        lm.EnqueueSyncMessage();
    }
}

}  // namespace log
}  // namespace ara
