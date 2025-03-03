//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright DENSO Corporation 2024
 *  \author    Yuki Yasui
 */

#ifndef _MOCK_ManifestFrontEnd_For_em_base_UT_HPP_INCLUDED
#define _MOCK_ManifestFrontEnd_For_em_base_UT_HPP_INCLUDED

#include "mfe/ManifestFrontEnd.hpp"
#include "utils/Mutex.hpp"

#include "mocks/Mock_IMutex.hpp"
#include "gmock/gmock.h"
#include <stdint.h>

namespace exm
{
namespace mfe
{

class Mock_ManifestFrontEnd : public ::exm::mfe::ManifestFrontEnd
{
public:
    Mock_ManifestFrontEnd() : mfe::ManifestFrontEnd(mlock) {}

    MOCK_METHOD3(
            GetFuncGroupState,
            StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState));
    MOCK_METHOD2(
            GetAppCurrentStartupConfigurationName,
            StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD3(
            GetStartupConfigurationNameFromState,
            StdReturnType(
                    const AppInstId appId,
                    const FuncGroupStateId stateId,
                    cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD2(
            SetAppCurrentStartupConfigurationName,
            StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName configurationName));
    MOCK_METHOD2(
            SetAppCurrentStartupConfigurationNameFromStateId,
            StdReturnType(const AppInstId appId, const FuncGroupStateId stateId));

    MOCK_METHOD1(GetAppInstanceByName, ldr::InstanceIf*(const char* name));
    MOCK_METHOD1(FuncGroup_GetOrCreate, FuncGroupId(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_GetOrCreate, FuncGroupStateId(const char* FGState_name, FuncGroupId ReferencedFG_name));
    MOCK_METHOD0(getNewInstance, ldr::InstanceIf*());
    MOCK_METHOD2(getNewInstance, ldr::InstanceIf*(const char* name_, const char* path_));
    MOCK_METHOD1(registerInstance, int32_t(ldr::InstanceIf* inst));
    MOCK_METHOD1(GetFuncGroupId, FuncGroupId(const char* const functionGroup));
    MOCK_METHOD2(GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));

    MOCK_METHOD2(GetExecutableName, StdReturnType(AppInstId appid, utils::exeString& exename));
    MOCK_METHOD0(InitMachineFG, StdReturnType());
    MOCK_METHOD2(GetExecInstancePath, StdReturnType(AppInstId appid, utils::exeString& path));
    MOCK_METHOD3(GetCurrentWorkingDir, StdReturnType(AppInstId appid, utils::wdString& cwd, size_t arrsize));
    MOCK_METHOD4(GetExecInstanceArgv, StdReturnType(AppInstId appId, const char**& argvBuffer, uint32_t arrsize, uint32_t& cntElements));
    MOCK_METHOD4(GetExecInstanceEnvp, StdReturnType(AppInstId appId, const char**& envVars, uint32_t arrsize, uint32_t& cntElements));
    MOCK_METHOD2(GetExecInstanceAttr, StdReturnType(AppInstId appid, utils::ExecInstanceAttr& info));
    MOCK_METHOD6(
            GetProcessStaticAttributes,
            StdReturnType(
                    AppInstId appId,
                    size_t appCwdsize,
                    uint8_t max_arguments,
                    uint8_t max_envvars,
                    utils::ProcessStaticAttributes& attr,
                    prd::ListEnvVariablesAndArguments& listEnvAndArg));
    MOCK_METHOD1(GetAppInstanceById, ldr::InstanceIf*(const ldr::id_t id));
    MOCK_METHOD1(GetEmProcessConfig, StdReturnType(cfgldr::EmProcessConfig& emProcessConfig));
    MOCK_METHOD1(ResourceGroup_GetOrCreate, ResourceGroupId(const char* ResGrp_name));

    MOCK_METHOD1(install_instance, StdReturnType(ldr::Instance& ins_ref));
    MOCK_METHOD1(uninstall_instance, StdReturnType(ldr::Instance& ins_ref));
    MOCK_METHOD1(clear_instance, StdReturnType(ldr::Instance& ins_ref));
    MOCK_METHOD1(GetAppIDByName, AppInstId(const char* name));
    MOCK_METHOD5(
            GetListOfAppInstanceIDs,
            StdReturnType(
                    const FuncGroupId& funcGroupId,
                    const FuncGroupStateId& funcGroupStateId,
                    AppInstId* const appInstIdList,
                    uint32_t* appInstIdListSize,
                    uint32_t appInstIdListMaxSize));
    MOCK_METHOD2(GetListOfFuncGroupIdsByAppId, StdReturnType(const AppInstId& id, FuncGroupIds& funcGroupIds));
    MOCK_METHOD3(
            GetListOfFuncGroupIds,
            StdReturnType(
                    FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize));
    MOCK_METHOD2(GetFuncGroup, StdReturnType(FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName));
    MOCK_METHOD2(GetAppDependencies, StdReturnType(const AppInstId appId, DependenciesWithAppId& dependencies));
    MOCK_METHOD2(GetAppResolvers, StdReturnType(const AppInstId appId, ResolversWithAppId& resolvers));
    MOCK_METHOD2(GetAppInfo, StdReturnType(const AppInstId appId, utils::ApplicationInfo& appInfo));
    MOCK_METHOD2(GetProcessName, StdReturnType(AppInstId appId, char** processName));
    MOCK_METHOD2(GetProcessState, StdReturnType(AppInstId appId, FuncGroupStateId& funcGroupStateId));
    MOCK_METHOD2(GetProcessRegisteredFuncGroup, StdReturnType(AppInstId appId, FuncGroupId& funcGroupId));
    MOCK_METHOD2(GetListOfAppByRole, StdReturnType(utils::AppRole role, AppInstIds& appInstIds));
    MOCK_METHOD1(GetFullListOfApps, StdReturnType(AppInstIds& appInstIds));
    MOCK_METHOD0(GetWindowSize, uint16_t());
    MOCK_METHOD0(GetNumberOfResourceGroups, uint32_t());
    MOCK_METHOD2(GetResourceGroup, StdReturnType(uint32_t index_value, utils::ResourceGroup& rgroup));
    MOCK_METHOD1(FuncGroup_Remove, StdReturnType(const char* FG_name));
    MOCK_METHOD3(ResourceGroup_SetBudget, StdReturnType(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_));
    MOCK_METHOD1(ResourceGroup_SetWindowSize, StdReturnType(uint16_t windowSize));
    MOCK_METHOD2(FuncGroupState_Remove, StdReturnType(const char* FGState_name, FuncGroupId foundId));
    MOCK_METHOD2(UnlinkApplicationsFromState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId));
    MOCK_METHOD4(
            GetListOfFuncGroupStateIds,
            StdReturnType(
                    FuncGroupId f_funcGroupId,
                    FuncGroupStateId* f_pFuncGroupStateIdList,
                    uint32_t* f_pFuncGroupStateIdListSize,
                    uint32_t f_funcGroupStateIdListMaxSize));
    MOCK_METHOD1(unregisterInstance, int32_t(ldr::InstanceIf* instance));
    MOCK_METHOD3(reloadregisterInstance, int32_t(ldr::InstanceIf* instance, const char* name_, const char* path_));
    MOCK_METHOD0(getFdGuard, utils::IMutex&());
    MOCK_METHOD2(SetAppCurrentState, StdReturnType(const AppInstId appId, FuncGroupStateId fgstate));
    MOCK_METHOD2(GetNumberOfRestartAttempts, StdReturnType(const AppInstId appId, uint32_t& numberOfRestartAttempts));
    MOCK_METHOD3(CheckDependencyError, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application));
    MOCK_METHOD3(AddFuncGroupState, int32_t(ldr::InstanceIf* f_pInstIf, FuncGroupId f_funcGroupId, FuncGroupStateId f_funcGroupStateId));
    MOCK_METHOD1(IsAssignedMoreThanOneFg, bool(AppInstId f_appId));

    utils::Mutex mlock;
};
static std::unique_ptr<exm::mfe::Mock_ManifestFrontEnd> s_mockManifestFrontEnd_p{};

// StdReturnType exm::mfe::ManifestFrontEnd::GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig)
// {
//     return s_mockManifestFrontEnd_p->GetEmProcessConfig(emProcessConfig);
// }
} // namespace mfe
} // namespace exm
#endif