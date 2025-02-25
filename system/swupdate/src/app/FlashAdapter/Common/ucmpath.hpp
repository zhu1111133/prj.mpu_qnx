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

/// @file         src/app/FlashAdapter/Common/ucmpath.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       HHI2SGH
/// @version
/// @remarks

#ifndef SRC_FLASH_ADAPTER_COMMON_FLAUCM_PATH_HPP__
#define SRC_FLASH_ADAPTER_COMMON_FLAUCM_PATH_HPP__

#include "commonpath.hpp"

namespace bosch
{
namespace bsw
{
namespace ota_paths
{
const String FLA_WORK_DIRECTORY = FLA_DIR + "/pkg";
const String FLA_MANIFEST_NAME = "manifest.json";
const String FLA_REVERT_WORK_DIRECTORY = FLA_DIR + "/revert_pkg";
const String PARAMETER_REVERT_WORK_DIRECTORY = FLA_DIR + "/parameter_pkg";
const String BACKUP_PARAMETER_DIR = BASE_DIR + "/flaparambackup";
const String FLA_NORMAL_UPDATE_FILE = FLA_WORK_DIRECTORY + "/app_3";
const String FLA_REVERT_UPDATE_FILE = BACKUP_FLA_DIR + "/app_3";
const String PARAMETER_REVERT_UPDATE_FILE = BACKUP_PARAMETER_DIR + "/app_3";

}  // namespace ota_paths
}  // namespace bsw
}  // namespace bosch

#endif  // SRC_FLASH_ADAPTER_COMMON_FLAUCM_PATH_HPP__
