//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      ManifestFrontEnd_Alt_UT.hpp
/// @brief     Helper file for the ManifestFrontEnd unit testing
/// @author    Arnaud Riess
//====================================================================================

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
} // namespace exm

extern exm::testing::Config MfeConfig;

#endif
