//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        T_MFE.hpp
//!  \brief       test for ManifestFrontEnd class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author      Arnaud Riess

#ifndef T_MFE_HPP_
#define T_MFE_HPP_

#include "utils/AppInstId.hpp"

namespace exm
{
namespace testing
{

enum class Config
{
    DoNothing = 0,
    EmptyInstall,
    BasicInstall,
    MachineFG,
    AppInstall_Default_AppInfo,
    AppInstall_SetOneShot,
    AppInstall_SetNotReporting,
    AppInstall,
    AppInstall_OverrideInstance,
    AppInstall_DuplicateInstanceName,
    AppInstall_SetAppRoleEarlyProcess,
    AppInstall_SetAppRoleECUCFG,
    AppInstall_SetAppRolePHM,
    AppInstall_SetAppRoleSM,
    AppInstall_SetAppRoleIntegration,
    AppInstall_SetMultipleAppRole,
    AppInstall5_SetAppRoleSM,
    AppInstall_06_GetAppRoleSM_05,
    AppInstall_01_SetTimeout,
    AppInstall_02_SetTimeoutMAX,
    AppInstall_03_SetTimeoutDefault,
    AppInstall_04_SetTimeoutZero,
    AppInstall_04_SetTimeoutEqual,
    AppInstall_SimpleDependencies,
    AppInstall_MFEdependenciesBoundary,
    AppInstall_GetFullListOfProcesses,
    Instance_ValidExecutable,
    Instance_EmptyExeName,
    Instance_InvalidPathCwd,
    Instance_ValidPath,
    Instance_EmptyPath,
    Instance_WdSubfolder_01,
    Instance_WdSubfolder_02,
    Instance_WdNoSlash,
    Instance_WdFalseSlash,
    Instance_WdSmallBuffer,
    Instance_NoArg,
    Instance_ArgEmpty,
    Instance_SingleArg,
    Instance_ArgStrMaX,
    Instance_ArgStrMaX_Plus1,
    Instance_ArgStrMaX_Minus1,
    Instance_NoEnv,
    Instance_EnvStrMaX,
    Instance_EnvStrMaX_Plus1,
    Instance_EnvStrMaX_Minus1,
    Instance_InstanceAttr_cpumask,
    Instance_CPUMASK_ONE,
    Instance_CPUMASK_ZERO,
    Instance_SchedParam_RR_MIN,
    Instance_SchedParam_RR_MAX,
    Instance_SchedParam_RR_MAX_MINUS1,
    Instance_SchedParam_RR_MAX_PLUS1,
    Instance_SchedParam_FIFO_MIN,
    Instance_SchedParam_FIFO_MAX,
    Instance_SchedParam_FIFO_MAX_MINUS1,
    Instance_SchedParam_FIFO_MAX_PLUS1,
    Instance_SchedParam_OTHER_MIN,
    Instance_SchedParam_OTHER_MAX,
    Instance_SchedParam_OTHER_MAX_MINUS1,
    Instance_SchedParam_OTHER_MAX_PLUS1,
    Instance_InstanceAttr_schedparam,
    Instance_FolderAsExecutableName,
    Instance_NoFoldersInPath,
};

}
} /* all namespaces */

extern exm::testing::Config MfeConfig;

#endif
