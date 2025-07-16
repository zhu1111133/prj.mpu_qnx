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

/// @file        ManifestFrontEndPlatform.cpp
/// @brief       ManifestFrontEnd class implementation
/// @copyright   2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation.
/// @author

#include "mfe/ManifestFrontEnd.hpp"
#include "cfgldr/ConfigGetter.hpp"
#include <libgen.h>
#include <unistd.h>
#include "utils/Array.hpp"
#include "utils/ProcessStaticAttributes.hpp"
#include "ara/core/string.h"
#include "log/ILog.hpp"

namespace exm
{
namespace mfe
{

/// @brief Installing Instance
/// @param[in]  ins_ref   Reference to Instance object
/// @return
/// @retval  0  success
/// @retval -1 failed

StdReturnType ManifestFrontEnd::install_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId =
            static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
                                                        // # The enum is used as a type safe integer. We evaluated
                                                        // different options, such as storing the integer in a class. However we
                                                        // would need the class to be fully constexpr compatible, as we need the
                                                        // associated constants such as INVALID and co. to be compile time
                                                        // evaluated, as otherwise we have a race between the global constructors at
                                                        // runtime. However making the class fully constexpr compatible makes gcc
                                                        // consider the class to be an aggregate type. There however is an arcane
                                                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                                                        // structs from functions in legacy C. gcc however marks modern C++
                                                        // aggregates the exact same way and thus if you have that flag set, it
                                                        // accidentally fires. Therefore the best solution for now is to simply keep
                                                        // the enum.
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_init(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::AppLog(Severity::INFO, appId, "Installed");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not install");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

StdReturnType ManifestFrontEnd::InitMachineFG()
{
    return fgData.InitMachineFGData();
}

StdReturnType ManifestFrontEnd::uninstall_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId =
            static_cast<AppInstId>(ins_ref.get_dbid()); // PRQA S 3013
                                                        // # The enum is used as a type safe integer. We evaluated
                                                        // different options, such as storing the integer in a class. However we
                                                        // would need the class to be fully constexpr compatible, as we need the
                                                        // associated constants such as INVALID and co. to be compile time
                                                        // evaluated, as otherwise we have a race between the global constructors at
                                                        // runtime. However making the class fully constexpr compatible makes gcc
                                                        // consider the class to be an aggregate type. There however is an arcane
                                                        // flag in gcc called -Waggregate-return which was meant to forbid returning
                                                        // structs from functions in legacy C. gcc however marks modern C++
                                                        // aggregates the exact same way and thus if you have that flag set, it
                                                        // accidentally fires. Therefore the best solution for now is to simply keep
                                                        // the enum.
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_remove(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::Log(Severity::INFO, "Uninstalled Process");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not uninstall");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

StdReturnType ManifestFrontEnd::clear_instance(ldr::Instance& ins_ref)
{
    const AppInstId appId = static_cast<AppInstId>(ins_ref.get_dbid());
    StdReturnType ret = StdReturnType::OK;
    StdReturnType rv = db.instance_clear(ins_ref.get_dbid(), &fgData);
    (void)fgData;

    if (StdReturnType::OK == rv)
    {
        log::Log(Severity::INFO, "Clear Process");
    }
    else
    {
        log::AppLog(Severity::INFO, appId, "Could not clear");
        ret = StdReturnType::GENERAL_ERROR;
    }

    return ret;
}

AppInstId ManifestFrontEnd::GetAppIDByName(const char* name)
{
    InstanceGetter& getter = inst_getter();
    AppInstId id = static_cast<AppInstId>(getter.id_by_name(name));
    if (AppInstId::INVALID == id)
    {
        return AppInstId::INVALID;
    }

    return id;
}

ldr::InstanceIf* ManifestFrontEnd::GetAppInstanceByName(const char* name)
{
    InstanceGetter& getter = inst_getter();
    ldr::id_t const id = getter.id_by_name(name);
    if (ldr::INVALID_ID == id)
    {
        return nullptr;
    }

    InstancePriv* const priv = getter.obj_by_id(id);

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as id is already checked and obj_by_id cannot return nullptr>
    #    pragma CTC SKIP
    #endif

    if (nullptr == priv) // Not covered: We already preemptively checked for invalid instances.
    {
        return nullptr; // Not covered: We already preemptively checked for invalid instances.
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetAppInstanceByName successfully executed");
    return &priv->getInstance();
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ManifestFrontEnd::GetListOfAppInstanceIDs(
        const FuncGroupId& funcGroupId,
        const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize,
        uint32_t appInstIdListMaxSize)
{
    return fgData.GetListOfAppInstanceIDs(funcGroupId, funcGroupStateId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ManifestFrontEnd::GetListOfAllAppInstanceIDs(
        const FuncGroupId& funcGroupId, AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize)
{
    return fgData.GetListOfAllAppInstanceIDs(funcGroupId, appInstIdList, appInstIdListSize, appInstIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetListOfFuncGroupIdsByAppId(const AppInstId& id, FuncGroupIds& funcGroupIds)
{
    // Right now, only registration at one FG is allowed.
    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(id));
    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    TRY(funcGroupIds.try_push_back(ins->staticData.GetRegisteredFuncGroup()));
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetListOfFuncGroupIds(
        FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize)
{
    return fgData.GetListOfFuncGroupIds(f_pFuncGroupIdList, f_pFuncGroupIdListSize, f_funcGroupIdListMaxSize);
}

StdReturnType ManifestFrontEnd::GetFuncGroup(FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName)
{
    return fgData.GetFuncGroup(funcGroupId, funcGroupName);
}

FuncGroupId ManifestFrontEnd::GetFuncGroupId(const char* const functionGroup)
{
    return fgData.GetFuncGroupId(functionGroup);
}

StdReturnType
ManifestFrontEnd::GetFuncGroupState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState)
{
    return fgData.GetFuncGroupState(funcGroupId, funcGroupStateId, funcGroupState);
}

FuncGroupStateId
ManifestFrontEnd::GetFuncGroupStateId(FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH])
{
    return fgData.GetFuncGroupStateId(funcGroupId, funcGroupState);
}

/* RULECHECKER_comment(1, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
StdReturnType ManifestFrontEnd::GetListOfFuncGroupStateIds(
        FuncGroupId f_funcGroupId,
        FuncGroupStateId* f_pFuncGroupStateIdList,
        uint32_t* f_pFuncGroupStateIdListSize,
        uint32_t f_funcGroupStateIdListMaxSize)
{
    return fgData.GetListOfStateIds(f_funcGroupId, f_pFuncGroupStateIdList, f_pFuncGroupStateIdListSize, f_funcGroupStateIdListMaxSize);
}

StdReturnType ManifestFrontEnd::UnlinkApplicationsFromState(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId)
{
    AppInstId appInstIdList[MAX_APPLICATIONS_PER_FG_STATE];
    uint32_t appInstIdListSize;

    TRY_MSG(GetListOfAppInstanceIDs(funcGroupId, funcGroupStateId, appInstIdList, &appInstIdListSize, MAX_APPLICATIONS_PER_FG_STATE),
            "GetListOfAppInstanceIDs : Failed to get list of application instances.");

    for (uint32_t i = 0U; i < appInstIdListSize; ++i)
    {
        AppInstId appId = appInstIdList[i];
        ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
        ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);

        // improve return value handling.
        // coverity[cert_exp34_c_violation:FALSE] nullptr is already checked.
        static_cast<void>(instance->RemoveFromFunctionGroupState(funcGroupId, funcGroupStateId));
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible(
            "ManifestFrontEnd::UnlinkApplicationsFromState - FuncGroupStateId = %d", static_cast<Integer>(funcGroupStateId)));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return StdReturnType::OK;
}

/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ManifestFrontEnd::GetAppDependencies(const AppInstId appId, DependenciesWithAppId& dependencies)
{
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;
    cfgldr::DependenciesWithShortName depByShortName;
    utils::Dependency<AppInstId> AplDependency(AppInstId::INVALID, utils::DependencyType::RUNNING);

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppDependencies : Failed to get Process name");

    if (nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppDependencies : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetNonEmptyStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppDependencies: Failed to set the Process short name");
    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName),
            "GetAppDependencies: Failed to get the startup configuration name");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    // first try to fetch dependencies from ecucfg
    if (StdReturnType::OK == configGetter.GetAppDependencies(processShortName, depByShortName, processCurrentStartupConfigName))
    {
        InstanceGetter& getter = inst_getter();

        for (auto dep : depByShortName)
        {
            ldr::id_t const id = getter.id_by_name(dep.app.AsStr());
            if (ldr::INVALID_ID == id)
            {
                log::Log(Severity::ERROR, "GetAppDependencies : Received AppId is invalid");
                return StdReturnType::GENERAL_ERROR;
            }
            AplDependency.app = app_inst_id::FromId(id);
            AplDependency.type = dep.type;
            TRY(dependencies.try_push_back(AplDependency));
        }
        depByShortName.clear();
        log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetAppDependencies successfully executed");
        return StdReturnType::OK;
    }
    log::Log(exm::Severity::ERROR, "GetProcessStaticAttributes : ConfigGetter::GetAppDependencies failed");
    return StdReturnType::GENERAL_ERROR;
}

/* RULECHECKER_comment(4, 1, check_max_instructions, "Not so difficult to read the codes now. We will reduce number of instructions
 * after refactoring.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ManifestFrontEnd::GetAppResolvers(const AppInstId appId, ResolversWithAppId& resolvers)
{
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    // coverity[autosar_cpp14_a18_5_8_violation:FALSE] #55566: This rule does not force memory allocation to the heap.
    cfgldr::ResolversWithShortName ResByShortName;
    utils::Dependency<AppInstId> AplResolver(AppInstId::INVALID, utils::DependencyType::RUNNING);
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppResolvers : Failed to get Process name");

    if (nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppResolvers : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetNonEmptyStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppResolvers: Failed to set the Process short name");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif

    FuncGroupId fg;
    FuncGroupStateId fgstate;

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as appId is already checked and GetProcessRegisteredFuncGroup cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(GetProcessRegisteredFuncGroup(appId, fg), "GetAppResolvers: Failed to get funcgroup id from app");
    
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as appId is already checked and GetProcessState cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif
            
    TRY_MSG(GetProcessState(appId, fgstate), "GetAppResolvers: Failed to get funcgroup id from app");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    cfgldr::IConfigLoaderDriver::AutosarArPath fgName;
    cfgldr::IConfigLoaderDriver::AutosarArPath fgstateName;

    bool staticRead = false;

    if (!((GetFuncGroup(fg, fgName) == StdReturnType::OK) && (GetFuncGroupState(fg, fgstate, fgstateName) == StdReturnType::OK)))
    {
        staticRead = true;
    }

    // first try to fetch Resolvers from ecucfg
    if ((StdReturnType::OK == configGetter.GetAppResolvers(processShortName, ResByShortName, fgName, fgstateName)) && !staticRead)
    {
        InstanceGetter& getter = inst_getter();
        for (auto res : ResByShortName)
        {
            ldr::id_t const id = getter.id_by_name(res.app.AsStr());
            if (ldr::INVALID_ID == id)
            {
                log::Log(Severity::ERROR, "GetAppResolvers : Recieved AppId is invalid");
                return StdReturnType::INVALID_ARGUMENTS;
            }

            AplResolver.app = app_inst_id::FromId(id);
            AplResolver.type = res.type;
            TRY(resolvers.try_push_back(AplResolver));
        }
        ResByShortName.clear();
        log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetAppResolvers successfully executed");
        return StdReturnType::OK;
    }
    log::Log(exm::Severity::ERROR, "GetProcessStaticAttributes : ConfigGetter::GetAppResolvers failed");
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType ManifestFrontEnd::GetAppInfo(const AppInstId appId, utils::ApplicationInfo& appInfo)
{
    char* processName = nullptr;
    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetAppInfo : Failed to get Process name");

    if (nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetAppInfo : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetNonEmptyStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetAppInfo: Failed to set the Process short name");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName),
            "GetAppInfo: Failed to get the startup configuration name");

    if (StdReturnType::OK == configGetter.GetAppInfo(processShortName, appInfo, processCurrentStartupConfigName))
    {
        log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetAppInfo successfully executed");
        return StdReturnType::OK;
    }
    log::Log(exm::Severity::ERROR, "GetProcessStaticAttributes : ConfigGetter::GetAppInfo failed");
    return StdReturnType::GENERAL_ERROR;
}

uint16_t ManifestFrontEnd::GetWindowSize()
{
    return resGrpData.GetWindowSize();
}

uint32_t ManifestFrontEnd::GetNumberOfResourceGroups()
{
    return resGrpData.GetNumberOfResourceGroups();
}

StdReturnType ManifestFrontEnd::GetResourceGroup(uint32_t index_value, utils::ResourceGroup& rgroup)
{
    return resGrpData.GetResourceGroup(index_value, rgroup);
}

FuncGroupId ManifestFrontEnd::FuncGroup_GetOrCreate(const char* FG_name)
{
    return fgData.FuncGroup_GetOrCreate(FG_name);
}

StdReturnType ManifestFrontEnd::FuncGroup_Remove(const char* FG_name)
{
    return fgData.FuncGroup_Remove(FG_name);
}

StdReturnType ManifestFrontEnd::FuncGroupState_Remove(const char* FGState_name, FuncGroupId foundId)
{
    return fgData.FuncGroupState_Remove(FGState_name, foundId);
}

ResourceGroupId ManifestFrontEnd::ResourceGroup_GetOrCreate(const char* ResGrp_name)
{
    return resGrpData.ResourceGroup_GetOrCreate(ResGrp_name);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetBudget(ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_)
{
    return resGrpData.ResourceGroup_SetBudget(rgid, min_guarantee_, max_budget_);
}

StdReturnType ManifestFrontEnd::ResourceGroup_SetWindowSize(uint16_t windowSize)
{
    return resGrpData.ResourceGroup_SetWindowSize(windowSize);
}

FuncGroupStateId ManifestFrontEnd::FuncGroupState_GetOrCreate(const char* FGState_name, FuncGroupId foundId)
{
    return fgData.FuncGroupState_GetOrCreate(FGState_name, foundId);
}

StdReturnType ManifestFrontEnd::GetListOfAppByRole(utils::AppRole role, AppInstIds& appInstIds)
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        InstancePriv* const ins = db.instance_getter.obj_by_id(i);
        if ((nullptr != ins)
            && (ins->staticData.approle.Contains(
                    role))) // Not covered: We only iterate over inbounds indices, so it can't be out of bounds.
        {
            TRY_MSG(appInstIds.try_push_back(app_inst_id::FromId(i)), "GetListOfAppByRole() - Failed pushing application id");
        }
    }
    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetListOfAppByRole successfully executed");
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetFullListOfApps(AppInstIds& appInstIds)
{
    for (ldr::id_t i = 0; i < static_cast<int32_t>(mfe::MAX_INSTANCES); i++)
    {
        InstancePriv* const ins = db.instance_getter.obj_by_id(i);
        if ((nullptr != ins)
            && (ldr::InstanceState::INSTALLED == ins->staticData.state_machine.get_state())) // Not covered: We only iterate over inbounds
                                                                                             // indices, so it can't be out of bounds.
        {
            TRY_MSG(appInstIds.try_push_back(app_inst_id::FromId(i)), "GetFullListOfApps() - Failed pushing application id");
        }
    }
    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetFullListOfApps successfully executed");
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessName(AppInstId appId, char** processName)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    if (nullptr == processName)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    /*Extracting executable name from path - basename() */
    *processName = ins->staticData.get_instance_name();

/* check if the path is NULL */

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as get_instance_name never returns nullptr>
    #    pragma CTC SKIP
    #endif

    if (nullptr == *processName)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    /* check if the path is empty */
    if (0U == strnlen(*processName, 1U))
    {
        return StdReturnType::GENERAL_ERROR;
    }

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessRegisteredFuncGroup(AppInstId appId, FuncGroupId& funcGroupId)
{
    // NOTE(Sarmis) this appId checking and casting to instance
    // should be isolated in a GetSafeInstance function
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    funcGroupId = ins->staticData.GetRegisteredFuncGroup();

    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetProcessRegisteredFuncGroup successfully executed");
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetProcessState(AppInstId appId, FuncGroupStateId& funcGroupStateId)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    funcGroupStateId = ins->staticData.GetStateId();

    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetProcessState successfully executed");
    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetExecutableName(AppInstId appId, utils::exeString& executableName)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] This variable is not assigned a value that is never subsequently used.
    const char* exename = nullptr;
    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));
    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    /*Extracting executable name from path */
    const char* const path = ins->staticData.get_path();
/* check if the path is NULL */

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as get_path never returns nullptr>
    #    pragma CTC SKIP
    #endif

    if (nullptr == path) // Not covered: get_path() never returns nullptr.
    {
        return StdReturnType::GENERAL_ERROR; // Not covered: get_path() never returns nullptr.
    }

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    // The way basename is specified in POSIX requires additional memory in
    // order for it to properly return the basename. The caller however is not
    // supposed to free the memory, which means that implementations of basename
    // either can work with a limited thread local buffer or have to resort to
    // modifying the input, which all implementations have to do once the thread
    // local buffer's limited is exceeded. We therefore switch to a different
    // implementation that does not require allocating any memory at all. The
    // only case where borrowing from the input is not sufficient is when the
    // path ends in a slash. However if it ends in a slash we know that the path
    // points to a folder, which we are not interested in. We just error out in
    // that case. We make use of a preexisting check for an empty executable
    // name. If there is a slash at the end, we end up with an empty
    // executable name and thus error out.
    // Use lastSlash as an array reference to enable indexing without MISRA warnings
    const char* slashFind = strrchr(path, static_cast<int>('/'));
    if (nullptr == slashFind)
    {
        exename = path;
    }
    else
    {
        auto& refSlash = exm::utils::PtrToArrayRef(slashFind);
        exename = (&refSlash[1]);
    }
    if (strnlen(exename, 1U) == 0U)
    {
        return StdReturnType::GENERAL_ERROR;
    }
    // improve return value handling.
    static_cast<void>(executableName.TrySetNonEmptyStr(exename));
    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetExecutableName successfully executed");
    return StdReturnType::OK;
}

/* RULECHECKER_comment(3, 1, check_max_parameters, "It doesn't make sense to combine a parameter into struct types.", true) */
/* RULECHECKER_comment(2, 1, check_max_cyclomatic_complexity, "Not so difficult to read the codes now. We will reduce cyclomatic complexity
 * after refactoring.", true) */
StdReturnType ManifestFrontEnd::GetProcessStaticAttributes(
        const AppInstId appId, utils::ProcessStaticAttributes& attr, prd::ListEnvVariablesAndArguments& listEnvAndArg)
{
    char* processName = nullptr;

    cfgldr::IConfigLoaderDriver::ShortName processShortName;
    cfgldr::IConfigLoaderDriver::ShortName processCurrentStartupConfigName;

    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    TRY_MSG(GetProcessName(appId, &processName), "GetProcessStaticAttributes : Failed to get Process name");

    if (nullptr == processName)
    {
        log::Log(exm::Severity::ERROR, "GetProcessStaticAttributes : process name is null");
        return StdReturnType::GENERAL_ERROR;
    }

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetNonEmptyStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif

    TRY_MSG(processShortName.TrySetNonEmptyStr(processName), "GetProcessStaticAttributes: Failed to set the Process short name");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    TRY_MSG(GetAppCurrentStartupConfigurationName(appId, processCurrentStartupConfigName),
            "GetOricessStatucAttributes: Failed to get the startup configuration name");

    if (StdReturnType::OK == configGetter.GetStaticAttr(processShortName, attr, processCurrentStartupConfigName, listEnvAndArg))
    {
        log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::GetProcessStaticAttributes successfully executed");
        return StdReturnType::OK;
    }
    else
    {
        log::Log(exm::Severity::ERROR, "ManifestFrontEnd::GetProcessStaticAttributes : ConfigGetter::GetStaticAttr failed");
        return StdReturnType::GENERAL_ERROR;
    }
}

StdReturnType ManifestFrontEnd::SetAppCurrentState(const AppInstId appId, FuncGroupStateId fgstate)
{
    if (appId < AppInstId::FIRST_VALID_ID)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    InstancePriv* const ins = db.instance_getter.obj_by_id(static_cast<ldr::id_t>(appId));

    if (nullptr == ins)
    {
        return StdReturnType::GENERAL_ERROR;
    }

    // improve return value handling.
    static_cast<void>(ins->staticData.SetCurrentState(fgstate));

    return StdReturnType::OK;
}

StdReturnType
ManifestFrontEnd::SetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName configurationName)
{
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if (!instanceif)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    // improve return value handling.
    static_cast<void>(instance->SetCurrentStartupConfiguration(configurationName));

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::SetAppCurrentStartupConfigurationNameFromStateId(const AppInstId appId, const FuncGroupStateId stateId)
{
    cfgldr::IConfigLoaderDriver::ShortName configurationName;
    TRY_MSG(GetStartupConfigurationNameFromState(appId, stateId, configurationName),
            "SetAppCurrentStartupConfigurationNameFromStateId - cannot get startup config from appid");

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("Startup configuration adjusted to state: %s", configurationName.AsStr()));

    log::Log(Severity::INFO, log_message.AsStr());
    return SetAppCurrentStartupConfigurationName(appId, configurationName);
}

StdReturnType
ManifestFrontEnd::GetAppCurrentStartupConfigurationName(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName)
{
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if (!instanceif)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    const char* state = instance->get_current_startupconfigname();

// clang-format off
    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ANNOTATION <UT can not cover true state as TrySetStr is an external functionality and cannot be forced to fail. Uncovered route is reviewed that it matches design>
    #    pragma CTC SKIP
    #endif
    
    TRY_MSG(configurationName.TrySetStr(state), "GetAppCurrentStartupConfigurationName - could not set string");

    #if defined(__CTC__) && defined(__CODE_COVERAGE_ANNOTATION__)
    /* RULECHECKER_comment(1:0,2:0, check_pragma_usage, "External tooling requires pragma", true_no_defect) */
    #    pragma CTC ENDSKIP
    #endif
    // clang-format on

    return StdReturnType::OK;
}

StdReturnType ManifestFrontEnd::GetStartupConfigurationNameFromState(
        const AppInstId appId, const FuncGroupStateId stateId, cfgldr::IConfigLoaderDriver::ShortName& configurationName)
{
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if (!instanceif)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    return instance->GetStartupConfigurationNameFromState(stateId, configurationName);
}

ldr::InstanceIf* ManifestFrontEnd::GetAppInstanceById(const ldr::id_t id)
{
    if (ldr::INVALID_ID == id)
    {
        return nullptr;
    }

    InstanceGetter& getter = inst_getter();
    InstancePriv* const priv = getter.obj_by_id(id);

    if (nullptr == priv)
    {
        return nullptr;
    }

    exm::log::MessageString log_message;
    static_cast<void>(log_message.TryPrintIntoAsFarAsPossible("ManifestFrontEnd::GetAppInstanceById id = %d", static_cast<Integer>(id)));
    log::Log(Severity::CT_DEBUG, log_message.AsStr());

    return &priv->getInstance();
}

StdReturnType ManifestFrontEnd::CheckDependencyError(FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application)
{
    return fgData.CheckDependencyError(funcGroupId, state, application);
}

StdReturnType ManifestFrontEnd::GetNumberOfRestartAttempts(const AppInstId appId, uint32_t& numberOfRestartAttempts)
{
    ldr::InstanceIf* instanceif = GetAppInstanceById(static_cast<ldr::id_t>(appId));
    if (!instanceif)
    {
        return StdReturnType::INVALID_ARGUMENTS;
    }

    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceif);
    numberOfRestartAttempts = instance->GetNumberOfRestartAttempts();
    return StdReturnType::OK;
}

bool ManifestFrontEnd::IsAssignedMoreThanOneFg(AppInstId f_appId)
{
    log::Log(Severity::CT_DEBUG, "ManifestFrontEnd::IsAssignedMoreThanOneFg successfully executed");
    ldr::InstanceIf* instanceIf = GetAppInstanceById(static_cast<ldr::id_t>(f_appId));
    if (nullptr == instanceIf)
    {
        return false;
    }
    ldr::Instance* instance = static_cast<ldr::Instance*>(instanceIf);
    return instance->IsAssignedMoreThanOneFg();
}

StdReturnType ManifestFrontEnd::GetEmProcessConfig(cfgldr::EmProcessConfig& emProcessConfig)
{
    return configGetter.GetEmProcessConfig(emProcessConfig);
}

} /* namespace mfe */
} /* namespace exm */
