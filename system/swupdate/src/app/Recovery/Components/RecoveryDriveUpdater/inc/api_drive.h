/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2025 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Recovery_Linux/Components/RecoveryDriveUpdater/inc/api_drive.h
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCM_HORIZON_API_H_
#define UCM_HORIZON_API_H_

#include <cstdio>
extern "C" {
#include "ota_utils.h"
}
// following two files already have extern "C"
#include "hobot_ota_hl.h"
#include "hobot_ota_ll.h"

#include "componentParameterRef.hpp"

namespace bosch
{
namespace bsw
{
namespace recovery
{
namespace api
{
Bool updateHsmBak(ComponentParameterRef& paraRef);
}
}  // namespace recovery
}  // namespace bsw
}  // namespace bosch

#endif
