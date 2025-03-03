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

#ifndef PARAMPATH_HPP
#define PARAMPATH_HPP

#include "commonpath.hpp"

namespace bosch
{
namespace bsw
{
namespace param_paths
{
const String PARAM_INSTALL_PKG_DIR = "/data/parameter_pkg/";
const String PARAM_INSTALL_PKG_FILE = PARAM_INSTALL_PKG_DIR + "/parameter.zip";
const String PARAM_INSTALL_PKG_MANIFEST = PARAM_INSTALL_PKG_DIR + "/manifest.json";
const String PARAM_ASW_DIR = "/data/parameter/";
const String PARAM_ASW_VERSION = PARAM_ASW_DIR + "buildinfo.txt";
const String PARAM_ASW_LIST_FILES = PARAM_ASW_DIR + "list_of_files.json";

const String PARAM_BACKUP_DIR = "/cache/update/bsw/parameter/";
const String PARAM_BACKUP_PKG_FILE = PARAM_BACKUP_DIR + "/parameter.zip";
const String PARAM_BACKUP_PKG_MANIFEST = PARAM_BACKUP_DIR + "/manifest.json";

}  // namespace param_paths
}  // namespace bsw
}  // namespace bosch
#endif
