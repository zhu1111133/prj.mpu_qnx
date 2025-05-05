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

/// @file         src/app/Recovery_Linux/Common/recoverypath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2025
/// @author       IGE1SZH
/// @version
/// @remarks

#ifndef RECOVERYPATH_HPP
#define RECOVERYPATH_HPP

#include "typesdefine.hpp"
#include "commonpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
//const String BASE_DIR = "/ota/";
const String RECOVERY_DIR = BASE_DIR + "/recovery";

const String RECOVERY_WORK_DIR = RECOVERY_DIR + "/tmp";  // app_1 app_2 etc
const String SW_PKG_DIR = RECOVERY_WORK_DIR + "/pkg";    // extracted app_1 to this folder
const String VIHICLE_PACKAGE_NAME = "vehiclepkg";
const String RSA_PATH = BASE_DIR + "/update.rsa";
const String SIGNATURE_PATH = BASE_DIR + "/sig";

const String UPDATE_MANIFEST_NAME = "manifest.json";
const String RECOVERY_MANIFEST_NAME = "manifest.json";
const String PARAMETER_MANIFEST_NAME = "manifest.json";
const String SW_MANIFEST_FILE = SW_PKG_DIR + "/" + RECOVERY_MANIFEST_NAME;

}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif