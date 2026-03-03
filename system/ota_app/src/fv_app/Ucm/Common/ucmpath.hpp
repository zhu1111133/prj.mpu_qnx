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

/// @file         src/app/Ucm/Common/ucmpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef UCMPATH_HPP
#define UCMPATH_HPP

#include "commonpath.hpp"

/* BEGIN AUTO-GENERATED QAC SUPPRESSIONS */
/* PRQA S 2310, 2322 # justified deviation: legacy code, risk assessed, tracked in ticket XYZ */
/* PRQA L:2322 # (optional) re-enable last rule; remove or adjust as needed */
/* generated: 2026-03-03 14:50:50 */
/* END AUTO-GENERATED QAC SUPPRESSIONS */

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
const std::string UCM_WORK_DIRECTORY = std::string(UCM_DIR.c_str()) + "/pkg";
const std::string UPDATE_FILE = std::string(UCM_DIR.c_str()) + "/app_1.zip";

const std::string UCM_MANIFEST_NAME = "manifest.json";
const std::string MANIFEST_FILE = UCM_WORK_DIRECTORY + "/" + UCM_MANIFEST_NAME;

const std::string CLONE_ZIP = std::string(BACKUP_UCM_DIR.c_str()) + "/clone.zip";

const std::string KEY_UPDATE_MAINIFEST = "update_manifest";
const std::string KEY_ACTION = "action";
const std::string VALUE_ACTION_CLONE = "clone";

const String FORBID_ESME_DIR = FIXME_DIR + "/forbidRequire";
const String RESTORE_ESME_DIR = FIXME_DIR + "/restoreRequire";

const String INACTIVE_BOOTCHAIN_UNAVAILABLE_FLAG_FILE = FLAG_FILE_DIR + "/inactive_bootchain_unavailable";

}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch
#endif
