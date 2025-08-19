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
//
/// @file     log_manager.cpp
/// @brief    log_manager
//=============================================================================

#include "core/log_manager.h"

namespace bosch {
namespace vrte {
namespace log {

LogManager& GetLogManager() {
    static LogManager instance;
    return instance;
}

}  // namespace log
}  // namespace vrte
}  // namespace bosch
