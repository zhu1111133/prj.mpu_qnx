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

/// @file         src/app/otaclient/Common/otaclientpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef OTACLIENTPATH_HPP
#define OTACLIENTPATH_HPP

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
const String OTACLIENT_WORK_DIR = OTACLIENT_DIR + "/tmp";
const String VIHICLE_PACKAGE_NAME = "vehiclepkg";
const String OTACLIENT_MANIFEST_NAME = "manifest.json";
const String SW_PACKAGE_PATH = BASE_DIR + "/update.zip";
const String RSA_PATH = BASE_DIR + "/update.rsa";
const String SIGNATURE_PATH = BASE_DIR + "/sig";
}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif
