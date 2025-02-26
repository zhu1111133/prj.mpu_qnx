#ifndef _MOCK_MANIFEST_FRONT_END_HPP
#define _MOCK_MANIFEST_FRONT_END_HPP

#include "gmock/gmock.h"
#include "utils/StdReturnType.hpp"
#include "utils/IMutex.hpp"
#include "fga/IFuncGroupStaticDataAccessor.hpp"
#include "fga/IFuncGroupUniqueIdTranslator.hpp"
#include "apl/IAppInstPropertiesAccessor.hpp"
#include "../../../deliverables/src/manifest_front_end/inc/mfe/IFuncGroupData.hpp"
#include "../../../deliverables/src/manifest_front_end/inc/mfe/IResourceGroupData.hpp"
#include "../../../deliverables/src/prd_base/inc/prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "../../../deliverables/src/prd_base/inc/prd_base/IResourceGroupStaticDataAccessor.hpp"
#include "../../../deliverables/src/ldr/inc/ldr/ILoaderRegistrar.hpp"
#include "../../../deliverables/src/execution_manager_base/inc/em_base/IEarlyAppAccessor.hpp"
#include "../../../deliverables/src/function_group_accessor/inc/fga/IShutdownAccessor.hpp"
#include "../../../deliverables/src/log/inc/log/ILogStaticDataAccessor.hpp"
#include "../../../deliverables/src/config_loader/inc/cfgldr/IFunctionDependencies.hpp"

namespace exm
{
namespace mfe
{
namespace mock
{
namespace internal
{
class Mock_ManifestFrontEnd :
    public fga::IFuncGroupStaticDataAccessor,
    public fga::IFuncGroupUniqueIdTranslator,
    public apl::IAppInstPropertiesAccessor,
    public IFuncGroupData,
    public IResourceGroupData,
    public prd::IExecInstanceStaticDataAccessor,
    public prd::IResourceGroupStaticDataAccessor,
    public ldr::ILoaderRegistrar,
    public em::IEarlyAppAccessor,
    public fga::IShutdownAccessor,
    public log::ILogStaticDataAccessor,
    public cfgldr::IFunctionDependencies
{
public:
    Mock_ManifestFrontEnd(exm::utils::IMutex& fdLock_) :  fdLock(fdLock_) {}
    ~Mock_ManifestFrontEnd() = default;

    MOCK_METHOD(StdReturnType, GetEmProcessConfig, (cfgldr::EmProcessConfig& ));
    MOCK_METHOD(AppInstId, GetAppIDByName, (const char* ));
    MOCK_METHOD(ldr::InstanceIf*, GetAppInstanceByName, (const char* ));
    MOCK_METHOD(StdReturnType, GetListOfAppInstanceIDs, (const FuncGroupId& funcGroupId, const FuncGroupStateId& funcGroupStateId,
        AppInstId* const appInstIdList, uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize));
    MOCK_METHOD(StdReturnType, GetListOfAllAppInstanceIDs, (const FuncGroupId& funcGroupId, AppInstId* const appInstIdList,
        uint32_t* appInstIdListSize, uint32_t appInstIdListMaxSize));
    MOCK_METHOD(StdReturnType, GetListOfFuncGroupIdsByAppId, (const AppInstId& id, FuncGroupIds& funcGroupIds));
    MOCK_METHOD(
            StdReturnType,
            GetListOfFuncGroupIds,
            (FuncGroupId* const f_pFuncGroupIdList, uint32_t* f_pFuncGroupIdListSize, const uint32_t f_funcGroupIdListMaxSize));
    MOCK_METHOD(StdReturnType, GetFuncGroup, (FuncGroupId funcGroupId, fga::FuncGroupArPath& funcGroupName));
    MOCK_METHOD(FuncGroupId, GetFuncGroupId, (const char* const functionGroup));
    MOCK_METHOD(
            StdReturnType,
            GetFuncGroupState,
            (FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupState));
    MOCK_METHOD(
            FuncGroupStateId,
            GetFuncGroupStateId,
            (FuncGroupId funcGroupId, const char funcGroupState[utils::MAXSIZE_FUNC_GROUP_OR_STATE_ARPATH]));
    MOCK_METHOD(StdReturnType, GetAppDependencies, (const AppInstId appId, DependenciesWithAppId& dependencies));
    MOCK_METHOD(StdReturnType, GetAppResolvers, (const AppInstId appId, ResolversWithAppId& resolvers));
    MOCK_METHOD(StdReturnType, GetAppInfo, (const AppInstId appId, utils::ApplicationInfo& appInfo));
    MOCK_METHOD(StdReturnType, GetProcessName, (AppInstId appId, char** processName));
    MOCK_METHOD(StdReturnType, GetProcessState, (AppInstId appId, FuncGroupStateId& funcGroupStateId));
    MOCK_METHOD(StdReturnType, GetProcessRegisteredFuncGroup, (AppInstId appId, FuncGroupId& funcGroupId));
    MOCK_METHOD(StdReturnType, GetExecutableName, (AppInstId appId, utils::exeString& executableName));
    MOCK_METHOD(StdReturnType, GetProcessStaticAttributes, (AppInstId appId, utils::ProcessStaticAttributes& attr, prd::ListEnvVariablesAndArguments& listEnvAndArg));
    MOCK_METHOD(StdReturnType, GetListOfAppByRole, (utils::AppRole role, AppInstIds& appInstIds));
    MOCK_METHOD(StdReturnType, GetFullListOfApps, (AppInstIds& appInstIds));
    MOCK_METHOD(uint16_t, GetWindowSize, ());
    MOCK_METHOD(uint32_t, GetNumberOfResourceGroups, ());
    MOCK_METHOD(StdReturnType, GetResourceGroup, (uint32_t index_value, utils::ResourceGroup& rgroup));
    MOCK_METHOD(FuncGroupId, FuncGroup_GetOrCreate, (const char* FG_name));
    MOCK_METHOD(StdReturnType, FuncGroup_Remove, (const char* FG_name));
    MOCK_METHOD(ResourceGroupId, ResourceGroup_GetOrCreate,(const char* ResGrp_name));
    MOCK_METHOD(StdReturnType, ResourceGroup_SetBudget, (ResourceGroupId rgid, uint8_t min_guarantee_, uint8_t max_budget_));
    MOCK_METHOD(StdReturnType, ResourceGroup_SetWindowSize, (uint16_t windowSize));
    MOCK_METHOD(FuncGroupStateId, FuncGroupState_GetOrCreate, (const char* FGState_name, FuncGroupId foundId));
    MOCK_METHOD(StdReturnType, FuncGroupState_Remove, (const char* FGState_name, FuncGroupId foundId));
    MOCK_METHOD(StdReturnType, UnlinkApplicationsFromState, (FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId));
    MOCK_METHOD(StdReturnType, GetListOfFuncGroupStateIds, (FuncGroupId f_funcGroupId, FuncGroupStateId* f_pFuncGroupStateIdList,
        uint32_t* f_pFuncGroupStateIdListSize, uint32_t f_funcGroupStateIdListMaxSize));
    MOCK_METHOD(ldr::InstanceIf*, getNewInstance, ());
    MOCK_METHOD(ldr::InstanceIf*, getNewInstance, (const char* name_, const char* path_));
    MOCK_METHOD(int32_t, registerInstance, (ldr::InstanceIf* instance));
    MOCK_METHOD(int32_t, unregisterInstance, (ldr::InstanceIf* instance));
    MOCK_METHOD(int32_t, reloadregisterInstance, (ldr::InstanceIf* instance, const char* name_, const char* path_));
    MOCK_METHOD(utils::IMutex&, getFdGuard,());
    MOCK_METHOD(ldr::InstanceIf*, GetAppInstanceById, (const ldr::id_t id));
    MOCK_METHOD(StdReturnType, SetAppCurrentState, (const AppInstId appId, FuncGroupStateId fgstate));
    MOCK_METHOD(StdReturnType, SetAppCurrentStartupConfigurationNameFromStateId, (const AppInstId appId,
        const FuncGroupStateId stateId));
    MOCK_METHOD(StdReturnType, GetAppCurrentStartupConfigurationName, (const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD(StdReturnType, GetStartupConfigurationNameFromState, (const AppInstId appId, const FuncGroupStateId stateId,
        cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD(StdReturnType, CheckDependencyError, (FuncGroupId funcGroupId, FuncGroupStateId state, AppInstId application));
    MOCK_METHOD(StdReturnType, GetNumberOfRestartAttempts, (const AppInstId appId, uint32_t& numberOfRestartAttempts));
    MOCK_METHOD(bool, IsAssignedMoreThanOneFg, (AppInstId f_appId));
    MOCK_METHOD(int32_t, AddFuncGroupState, (ldr::InstanceIf* f_pInstIf, FuncGroupId f_funcGroupId, FuncGroupStateId f_funcGroupStateId));
    MOCK_METHOD(cfgldr::FlatCfgUtils&, GetFlatcfgUtils, ());
    MOCK_METHOD(pdbp::ProcessDataBaseProvider&, GetProcessDataBaseProvider, ());
    MOCK_METHOD(StdReturnType, InitMachineFG, ());
    MOCK_METHOD(void, preCleanup, ());

private:
    utils::IMutex& fdLock;
};

}
}
} // namespace mfe
} // namespace exm
#endif