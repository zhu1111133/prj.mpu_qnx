/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucm/Components/DriveUpdater/inc/api_drive.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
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

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 5188 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:5188 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ucm
{
namespace api
{
Bool updateHsmBak(ComponentParameterRef& paraRef);
}
}  // namespace ucm
}  // namespace bsw
}  // namespace bosch

#endif
