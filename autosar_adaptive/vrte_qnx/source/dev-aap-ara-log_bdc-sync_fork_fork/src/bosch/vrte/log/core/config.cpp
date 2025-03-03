//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file     config.cpp
/// @brief    Definition of the bosch::vrte::log::kLogIPCBasePath
//==============================================================================

#include "core/config.h"
#include "ara/core/string.h"

namespace bosch {
namespace vrte {
namespace log {

// clang-format off
// RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is an extern variable whose value is updated at runtime.", true)
ara::core::String kLogIPCBasePath{DLT_USER_IPC_PATH};
// clang-format on

}  // namespace log
}  // namespace vrte
}  // namespace bosch
