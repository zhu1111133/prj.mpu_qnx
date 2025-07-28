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
/// @file      MFE_CFGLDR_CT.cpp
/// @brief     Component test for the IFuncGroupData.hpp, IFunctionDependencies.hpp
///            and ILoaderRegistrar.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Denisa Tichindelean
//=====================================================================================

// clang-format off
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "cfgldr/FlatBufferParser.hpp" // this is a mock
#include "cfgldr/ConfigGetter.hpp" // this is a mock
#include "Mock_ExmFlatCfg.hpp"
#include "Mock_IMutex.hpp"
#include "Mock_IConfigLoaderDriver.hpp"
#include "Mock_IProcessDataBaseProvider.hpp"
#include "Mock_IAppInstanceFuncGroupRegistration.hpp"

#include "utils/StdReturnType.hpp"
#define private public
#define protected public
#include "mfe/ManifestFrontEnd.hpp"
#include "mfe/DependencyVerifier.hpp"
#include "cfgldr/ConfigLoader.hpp"
#include "config/Loader.hpp"
#undef private
// clang-format on

using ::testing::_;
using ::testing::DoAll;
using ::testing::Expectation;
using ::testing::Ref;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace exm
{
namespace cfgldr
{
std::unique_ptr<ConfigGetter> g_mockConfigGetter{nullptr};
std::unique_ptr<exm::cfgldr::FlatBufferParser> g_mockFlatBufferParser{nullptr};
} // namespace cfgldr

namespace testing
{

class MFE_CFGLDR_CT : public ::testing::Test
{
public:
    MFE_CFGLDR_CT() {}

    ~MFE_CFGLDR_CT() {}

    void SetUp() override
    {
        // FlatBufferParser mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockFlatBufferParser = std::make_unique<exm::cfgldr::FlatBufferParser>();
        // ConfigGetter mock pointer for redirecting real method calls to mocks
        exm::cfgldr::g_mockConfigGetter = std::make_unique<exm::cfgldr::ConfigGetter>(mockConfigLoaderDriver);

        // ManifestFrontEnd Ctor -> FlatCfgUtils Ctor -> FlatBufferParser unique_ptr instance is created in real code
        // (but will contain the "mocked" type, since the FlatBufferParser mock class has the same name, namespace,
        // include guard, etc. as the real one -> its methods are overloaded and the real calls are redirected to the mocks
        // using the g_mockFlatBufferParser unique_ptr) -> FlatCfgUtils::LoadConfiguration
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));

        // FlatCfgUtils::LoadConfiguration -> FlatCfgUtils::getGlobalEnvVars
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
        EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

        // real MFE unique_ptr instance
        manifestFrontEnd = std::make_unique<exm::mfe::ManifestFrontEnd>(mockMutex);

        // ConfigLoader Ctor
        EXPECT_CALL(mockConfigLoaderDriver, UnLoadConfiguration()).Times(1);
        EXPECT_CALL(mockConfigLoaderDriver, LoadConfiguration()).Times(1);
        EXPECT_CALL(mockProvider, Init()).Times(1);

        // real ConfigLoader unique_ptr instance
        configLoader = std::make_unique<cfgldr::ConfigLoader>(*manifestFrontEnd, mockConfigLoaderDriver, mockProvider);
    }

    void TearDown() override
    {
        exm::cfgldr::g_mockFlatBufferParser = nullptr;
        exm::cfgldr::g_mockConfigGetter = nullptr;
        manifestFrontEnd = nullptr;
        configLoader = nullptr;
    }

    // mocks
    Mock_IConfigLoaderDriver mockConfigLoaderDriver;
    Mock_IProcessDataBaseProvider mockProvider;
    Mock_IMutex mockMutex;

    // real classes for the components under test
    std::unique_ptr<exm::mfe::ManifestFrontEnd> manifestFrontEnd;
    std::unique_ptr<cfgldr::ConfigLoader> configLoader;
};

TEST_F(MFE_CFGLDR_CT, FuncGroupData_Interface_Methods)
{
    // helpful variables
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;

    arPathAu.TrySetNonEmptyStr("NAME1");
    ASSERT_EQ(arPathFGs.Push_back(arPathAu), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu), true);

    // _______from the first call for ConfigLoader::Configure_______
    // in order to test FuncGroup_GetOrCreate, FuncGroupState_GetOrCreate and FuncGroupState_Remove methods

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);
    EXPECT_CALL(mockProvider, WriteProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    Expectation appendFuncGroupStateWithId = EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates
    // Expect this call to happen only afer AppendFuncGroupStateWithId, so that we can be sure that 
    // getModeDeclarationsOfModeGroup is called from ConfigLoader::RemoveSurplusStates
    Expectation secondGetModeDeclarationsOfModeGroup = EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
                                                               .After(appendFuncGroupStateWithId)
                                                               .WillOnce(Return(StdReturnType::OK));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_)).Times(1).WillOnce(Return(StdReturnType::OK));

    // first call for ConfigLoader::Configure
    ASSERT_EQ(StdReturnType::OK, configLoader->Configure());

    // _______from the second call for ConfigLoader::Configure_______
    // in order to test FuncGroup_Remove method

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);
    EXPECT_CALL(mockProvider, WriteProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_)).Times(1).WillOnce(DoAll(Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_)).Times(1).WillOnce(Return(StdReturnType::OK));

    // second call for ConfigLoader::Configure
    ASSERT_EQ(StdReturnType::OK, configLoader->Configure());
}

TEST_F(MFE_CFGLDR_CT, GetFullListOfApps_GetAppInstanceByName)
{
    // Register a dummy app instance and a dummy FuncGroup
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    exm::ldr::InstanceIf* instance_ = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance_->init("'dummyAppInst'", "/dummy/path");
    reg.registerInstance(instance_);

    // helpful variables
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    shortName.TrySetNonEmptyStr("'dummyAppInst'");
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    ASSERT_EQ(shortNames.Push_back(shortName), true);

    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    arPathAu.TrySetNonEmptyStr("'dummyAppInst'");
    ASSERT_EQ(arPathFGs.Push_back(arPathAu), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu), true);

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);
    EXPECT_CALL(mockProvider, WriteProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // first call from ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    // second call from ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(shortNames), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _)).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _)).WillOnce(Return(StdReturnType::OK));

    // call for ConfigLoader::Configure
    ASSERT_EQ(StdReturnType::OK, configLoader->Configure());
}

TEST_F(MFE_CFGLDR_CT, reloadregisterInstance_failed)
{
    // Register a dummy app instance and a dummy FuncGroup
    exm::ldr::InstanceIf* instance;
    exm::ldr::ILoaderRegistrar& reg = *manifestFrontEnd;
    instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    reg.registerInstance(instance);

    // helpful variables
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    shortName.TrySetNonEmptyStr("'dummyAppInst'");
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    ASSERT_EQ(shortNames.Push_back(shortName), true);
    exm::cfgldr::ProcessConfig configObj;

    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    arPathAu.TrySetNonEmptyStr("'dummyAppInst'");
    ASSERT_EQ(arPathFGs.Push_back(arPathAu), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu), true);

    // ConfigLoader::Configure
    EXPECT_CALL(mockConfigLoaderDriver, isOperational()).Times(1).WillOnce(Return(true));
    EXPECT_CALL(mockProvider, CleanProcessDataBase()).Times(1);

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // first call from ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    // second call from ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(2)
            .WillRepeatedly(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(shortNames), Return(StdReturnType::OK)));

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _)).WillOnce(DoAll(SetArgReferee<1>(configObj), Return(StdReturnType::OK)));
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
            .WillOnce(DoAll(SetArgReferee<1>(shortNames), Return(StdReturnType::OK)));
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigTerminationBehavior(_, _, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<2>(configObj), Return(StdReturnType::OK)));

    // call for ConfigLoader::Configure; expected to be not ok since the test case is created 
    // for a reloadregisterInstance error
    ASSERT_NE(StdReturnType::OK, configLoader->Configure());
}

TEST_F(MFE_CFGLDR_CT, GetFlatcfgUtils_GetProcessDataBaseProvider)
{
    std::unique_ptr<exm::config::Loader> ldr;

    // mocks related to ManifestFrontEnd Ctor
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, reloadConfigurationMock()).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, isOperationalMock()).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(*exm::cfgldr::g_mockFlatBufferParser, getMachineNodeMock()).WillOnce(Return(nullptr));

    // The constructor of Loader would call GetFlatcfgUtils and GetProcessDataBaseProvider methods
    // Since there is no error on its creation, it means that the methods were successfully executed
    ASSERT_NO_THROW(ldr = std::make_unique<exm::config::Loader>(*manifestFrontEnd));
}

TEST_F(MFE_CFGLDR_CT, GetFuncGroupId_GetFuncGroupStateId_AddFuncGroupState_unregisterInstance)
{
    // Register a dummy app instance
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    exm::ldr::InstanceIf* instance = reg.getNewInstance("dummyAppInst", "/dummy/path");
    instance->init("dummyAppInst", "/dummy/path");
    reg.registerInstance(instance);

    // helpful variables
    FuncGroupId funcGroupId;
    FuncGroupStateId funcGroupStateId;
    funcGroupId = manifestFrontEnd->FuncGroup_GetOrCreate("dummyAppInst");
    funcGroupStateId = manifestFrontEnd->FuncGroupState_GetOrCreate("Startup", funcGroupId);
    instance->AddToFunctionGroupState(funcGroupId, funcGroupStateId); // needed in order to test unregisterInstance method

    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    shortName.TrySetNonEmptyStr("dummyAppInst");
    ASSERT_EQ(shortNames.Push_back(shortName), true);

    exm::cfgldr::IConfigLoaderDriver::FGDependency dep;
    exm::cfgldr::IConfigLoaderDriver::FGDependencies deps;
    dep.functionGroupState.TrySetNonEmptyStr("Startup");
    dep.functionGroup.TrySetNonEmptyStr("dummyAppInst");
    ASSERT_EQ(deps.Push_back(dep), true);

    // ________GetFuncGroupId, GetFuncGroupStateId & AddFuncGroupState________

    // from ConfigLoader::AddFuncGroupStatesToLoader
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigModeDependencies(_, _, _))
            .WillOnce(DoAll(SetArgReferee<2>(deps), Return(StdReturnType::OK)));

    // call ConfigLoader::AddFuncGroupStatesToLoader which calls AddFuncGroupState, GetFuncGroupId and
    // GetFuncGroupStateId - the methods needed to be tested
    ASSERT_NO_THROW(configLoader->AddFuncGroupStatesToLoader(instance, shortName, shortNames));

    // ________unregisterInstance________

    // from ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_)).Times(1).WillOnce(Return(StdReturnType::OK));

    // call ConfigLoader::ConfigureProcesses which calls unregisterInstance - the
    // method needed to be tested
    ASSERT_EQ(StdReturnType::OK, configLoader->ConfigureProcesses());
}

TEST_F(MFE_CFGLDR_CT, GetFuncGroupState_GetListOfFuncGroupStateIds_UnlinkApplicationsFromState)
{
    // helpful variables for mocks
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathModeGroup;
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathModeDecl;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;

    arPathModeGroup.TrySetNonEmptyStr("'/DummyFunctionGroups/DummyDefaultFG'");
    ASSERT_EQ(arPathFGs.Push_back(arPathModeGroup), true);

    arPathModeDecl.TrySetNonEmptyStr("'/DummyFunctionGroups/DummyDefaultFG/DummyOn'");
    ASSERT_EQ(arPathFGSs.Push_back(arPathModeDecl), true);

    // ConfigLoader::ConfigureFuncGroups
    EXPECT_CALL(mockConfigLoaderDriver, getModeGroupARPaths(_))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>(arPathFGs), Return(StdReturnType::OK)));

    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<1>(arPathFGSs), Return(StdReturnType::OK)));

    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::ConfigureFuncGroup ->
    // ConfigLoader::ConfigureFuncGroupState
    EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationArPath(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    Expectation appendFuncGroupStateWithId = EXPECT_CALL(mockProvider, AppendFuncGroupStateWithId(_, _)).Times(1).WillOnce(Return(true));

    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates
    // Expect this call to happen only afer AppendFuncGroupStateWithId, so that we can be sure that
    // getModeDeclarationsOfModeGroup is called from ConfigLoader::RemoveSurplusStates
    Expectation GetModeDeclarationsOfModeGroup = EXPECT_CALL(mockConfigLoaderDriver, getModeDeclarationsOfModeGroup(_, _))
                                                         .After(appendFuncGroupStateWithId)
                                                         .WillOnce(Return(StdReturnType::OK));

    // ________________________methods to be tested________________________
    // ConfigLoader::ConfigureFuncGroups -> ManifestFrontEnd::GetListOfFuncGroupIds
    // ConfigLoader::ConfigureFuncGroups -> ManifestFrontEnd::GetFuncGroup
    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::GetListOfFuncGroupStateIds
    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::GetFuncGroupState
    // ConfigLoader::ConfigureFuncGroups -> ConfigLoader::RemoveSurplusStates -> ManifestFrontEnd::UnlinkApplicationsFromState
    ASSERT_EQ(StdReturnType::OK, configLoader->ConfigureFuncGroups());
}

TEST_F(MFE_CFGLDR_CT, GetAppInstanceById_reloadregisterInstance)
{
    // Register two dummy app instances and two dummy FuncGroups
    exm::ldr::ILoaderRegistrar& reg(*manifestFrontEnd);
    FuncGroupId fgid = reg.FuncGroup_GetOrCreate("/DummyFunctionGroups/DummyMachineFG");
    FuncGroupStateId fgsid = reg.FuncGroupState_GetOrCreate("/DummyFunctionGroups/DummyMachineFG/DummyStartup", fgid);
    (void)fgsid;
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");
    instance->AddToFunctionGroupState(FuncGroupId::FIRST_VALID_ID, FuncGroupStateId::FIRST_VALID_ID);

    Mock_IAppInstanceFuncGroupRegistration mockAppRegistration;
    ldr::Instance* pInstance = static_cast<ldr::Instance*>(instance);
    manifestFrontEnd->install_instance(*pInstance);
    ldr::id_t ins_id = 0;
    manifestFrontEnd->db.instanceObj[ins_id].staticData.state_machine.set_state(exm::ldr::InstanceState::INSTALLING);
    manifestFrontEnd->db.instance_init(ins_id, &mockAppRegistration);
           
    exm::ldr::ILoaderRegistrar& reg2(*manifestFrontEnd);
    fgid = reg2.FuncGroup_GetOrCreate("/DummyFunctionGroups/DummyDefaultFG");
    fgsid = reg2.FuncGroupState_GetOrCreate("/DummyFunctionGroups/DummyDefaultFG/DummyOn", fgid);
    (void)fgsid;
    instance = reg2.getNewInstance("'dummyAppInst2'", "/dummy/path2");
    instance->init("'dummyAppInst2'", "/dummy/path2");
    instance->AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::FIRST_VALID_ID);

    pInstance = static_cast<ldr::Instance*>(instance);
    manifestFrontEnd->install_instance(*pInstance);
    ins_id = 1;
    manifestFrontEnd->db.instanceObj[ins_id].staticData.state_machine.set_state(exm::ldr::InstanceState::INSTALLING);
    manifestFrontEnd->db.instance_init(ins_id, &mockAppRegistration);

    // helpful variables for mocks
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> processNames;
    shortName.Clear();
    shortName.TrySetNonEmptyStr("'dummyAppInst'");
    ASSERT_EQ(processNames.Push_back(shortName), true);
    shortName.Clear();
    shortName.TrySetNonEmptyStr("'dummyAppInst2'");
    ASSERT_EQ(processNames.Push_back(shortName), true);

    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> startupCfgNames;
    shortName.Clear();
    shortName.TrySetNonEmptyStr("startupConfigName");
    ASSERT_EQ(startupCfgNames.Push_back(shortName), true);

    exm::cfgldr::ProcessConfig processConfig;
    processConfig.exeArPath.TrySetNonEmptyStr("/dummyAppexeArPath");

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses
    EXPECT_CALL(mockConfigLoaderDriver, getProcessShortnames(_)).
            Times(1).
            WillOnce(DoAll(SetArgReferee<0>(processNames), Return(StdReturnType::OK)));  

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _))
        .Times(2)
        .WillRepeatedly(DoAll(SetArgReferee<1>(processConfig), Return(StdReturnType::OK)));  

    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
        .Times(4)
        .WillRepeatedly(DoAll(SetArgReferee<1>(processNames), Return(StdReturnType::OK)));

    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigTerminationBehavior(_, _, _))
            .Times(2).WillRepeatedly(DoAll(Return(StdReturnType::OK)));    

    EXPECT_CALL(mockConfigLoaderDriver, getProcessArPath(_, _))
        .Times(2).WillRepeatedly(Return(StdReturnType::OK));

    EXPECT_CALL(mockProvider, AppendProcessWithId(_, _)).Times(2).WillRepeatedly(Return(false)); 

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->ConfigLoader::ConfigureProcessStartup
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigModeDependencies(_, _, _))
        .Times(8).WillRepeatedly(Return(StdReturnType::OK)); 

    EXPECT_CALL(mockConfigLoaderDriver, getNumberOfRestartAttempts(_, _))
        .Times(2).WillRepeatedly(Return(StdReturnType::OK));    

    // ConfigLoader::Configure -> ConfigLoader::ConfigureProcesses ->ConfigLoader::ConfigureProcessStartup
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigExecutionDependencies(_, _, _))
        .Times(2).WillRepeatedly(Return(StdReturnType::OK));

    // ________________________methods to be tested________________________
    // ConfigLoader::ConfigureProcesses -> ManifestFrontEnd::GetAppInstanceById 
    // ConfigLoader::ConfigureProcesses -> ConfigLoader::CreateProcess -> ManifestFrontEnd::reloadregisterInstance 
    ASSERT_EQ(StdReturnType::OK, configLoader->ConfigureProcesses());
} 

TEST_F(MFE_CFGLDR_CT, getNewInstance) 
{
    // helpful variables
    bool needsToBeConfigured;

    exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    processName.TrySetNonEmptyStr("'dummyAppInst'");

    exm::cfgldr::IConfigLoaderDriver::ShortName startupCfgName;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> startupCfgNames;
    startupCfgName.TrySetNonEmptyStr("startupConfigName");
    ASSERT_EQ(startupCfgNames.Push_back(startupCfgName), true);

    exm::cfgldr::ProcessConfig processConfig;
    processConfig.exeArPath.TrySetNonEmptyStr("/dummyAppexeArPath");

    // ConfigLoader::CreateProcess
    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigShortnamesOfProcess(_, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(startupCfgNames), Return(StdReturnType::OK)));

    EXPECT_CALL(mockConfigLoaderDriver, getProcessConfig(_, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(processConfig), Return(StdReturnType::OK)));   

    EXPECT_CALL(mockConfigLoaderDriver, getStartupConfigTerminationBehavior(_, _, _))
        .Times(1).WillOnce(Return(StdReturnType::OK)); 

    EXPECT_CALL(mockConfigLoaderDriver, getProcessArPath(_, _))
        .Times(1).WillOnce(Return(StdReturnType::OK));   

    EXPECT_CALL(mockProvider, AppendProcessWithId(_, _)).Times(1).WillOnce(Return(false));               
   

    // ________________________method to be tested________________________
    // ConfigLoader::CreateProcess -> ManifestFrontEnd::getNewInstance
    EXPECT_EQ(StdReturnType::OK, configLoader->CreateProcess(processName, needsToBeConfigured));
}

TEST_F(MFE_CFGLDR_CT, ResourceGroup_SetWindowSize)
{
    std::uint16_t windowSize{42U};

    // ManifestFrontEnd::ResourceGroup_SetWindowSize is not currently called by any other EXM/external component
    // Call it directly here so that a minimal test for the method is performed
    // (log checking will also be used to verify that the method call was successful)
    ASSERT_EQ(manifestFrontEnd->ResourceGroup_SetWindowSize(windowSize), StdReturnType::OK);
    ASSERT_EQ(manifestFrontEnd->GetWindowSize(), windowSize);
}

TEST_F(MFE_CFGLDR_CT, getFdGuard)
{
    // ManifestFrontEnd::getFdGuard is not currently called by any other EXM/external component
    // Call it directly here so that a minimal test for the method is performed
    ASSERT_THAT(manifestFrontEnd->getFdGuard(), Ref(mockMutex));
}

TEST_F(MFE_CFGLDR_CT, GetAppInstanceById)
{
    // Create the ILoaderRegistrar reference object
    exm::ldr::ILoaderRegistrar& reg = *manifestFrontEnd;
 
    // Register a dummy app instance
    exm::ldr::InstanceIf* instance = reg.getNewInstance("'dummyAppInst'", "/dummy/path");
    instance->init("'dummyAppInst'", "/dummy/path");

    // Register another dummy app instance as a dependency to the previous one
    exm::ldr::InstanceIf* dependency = reg.getNewInstance("'dummyDependency'", "/dummy/path");
    dependency->init("'dummyDependency'", "/dummy/path");

    // Add the dependency between the previously-created instances
    instance->add_dependency(dependency, exm::ldr::Dependency::Type::RUNNING);

    // Install both previously created dummy app instances
    ASSERT_EQ(manifestFrontEnd->install_instance(*static_cast<exm::ldr::Instance*>(instance)), StdReturnType::OK);
    ASSERT_EQ(manifestFrontEnd->install_instance(*static_cast<exm::ldr::Instance*>(dependency)), StdReturnType::OK);

    // Create a real DependencyVerifier object
    exm::mfe::DependencyVerifier verifier(*manifestFrontEnd);

    // DependencyVerifier::Verify -> ManifestFrontEnd::GetAppInstanceById
    // DependencyVerifier::Verify -> DependencyVerifier::DependencyTraversal -> ManifestFrontEnd::GetAppInstanceById
    ASSERT_EQ(verifier.Verify(), StdReturnType::OK);
}

} // namespace testing
} // namespace exm