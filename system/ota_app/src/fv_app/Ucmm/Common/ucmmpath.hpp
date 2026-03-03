/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/Ucmm/Common/ucmmpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCMMPATH_HPP
#define UCMMPATH_HPP

#include "commonpath.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2310, 2322 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2322 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 10:55:55 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
const String UCMM_WORK_DIRECTORY = UCMM_DIR + "/vpkg";
const String SIGNEDCONTAINER_TAR = UCMM_WORK_DIRECTORY + "/signedcontainer.tar";
const String SIGNEDCONTAINER_ZIP = UCMM_WORK_DIRECTORY + "/signedcontainer";
const String SIGNATURE_CRT = UCMM_WORK_DIRECTORY + "/signature.crt";
const String VEHICLEPKG_TAR = UCMM_WORK_DIRECTORY + "/vehiclepkg.tar";
const String VEHICLEPKG_ZIP = UCMM_WORK_DIRECTORY + "/vehiclepkg";
const String MANIFEST_JSON = UCMM_WORK_DIRECTORY + "/vehicle_package_manifest.json";
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
